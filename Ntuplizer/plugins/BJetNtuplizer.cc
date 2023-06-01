#include "../interface/BJetNtuplizer.h"
#include "DataFormats/PatCandidates/interface/MET.h"
#include "CommonTools/Utils/interface/StringCutObjectSelector.h"
#include <TFormula.h>
#include "FWCore/Framework/interface/ConsumesCollector.h"
#include <typeinfo>
#include "TrackingTools/TransientTrack/interface/TransientTrack.h"            
#include "TrackingTools/TransientTrack/interface/TransientTrackBuilder.h"
#include "TrackingTools/Records/interface/TransientTrackRecord.h"
#include "../interface/helper.h"

//===================================================================================================================        
BJetNtuplizer::BJetNtuplizer( 	edm::EDGetTokenT<pat::MuonCollection> muonToken, 
        edm::EDGetTokenT<reco::VertexCollection> verticeToken, 
        edm::EDGetTokenT<reco::BeamSpot> bsToken, 
        edm::EDGetTokenT<pat::JetCollection>       jettoken    ,
        edm::EDGetTokenT<reco::GenJetCollection>       genjettoken    ,
        edm::EDGetTokenT<pat::PackedCandidateCollection> packedpfcandidatesToken, 
        edm::EDGetTokenT<pat::PackedCandidateCollection> losttrackToken, 
        edm::EDGetTokenT<edm::TriggerResults> triggertoken, 
        edm::EDGetTokenT<pat::TriggerObjectStandAloneCollection> triggerobject, 
        edm::EDGetTokenT<reco::GenParticleCollection> genptoken, 
        edm::EDGetTokenT<pat::PackedGenParticleCollection> packedgentoken, 
        edm::EDGetTokenT<std::vector<reco::GenJet>> genttoken, 
        std::map< std::string, bool >& runFlags, 
        std::map< std::string, double >& runValues, 
        std::map< std::string, std::string >& runStrings, 
        NtupleBranches* nBranches)
    : CandidateNtuplizer(nBranches)
    , muonToken_(muonToken)
    , verticeToken_(verticeToken)
    , bsToken_(bsToken)
    , jetInputToken_     ( jettoken     )
    , genJetInputToken_     ( genjettoken     )
    , packedpfcandidatesToken_(packedpfcandidatesToken)
    , losttrackToken_(losttrackToken)
    , HLTtriggersToken_(triggertoken)
    , triggerObjects_(triggerobject)
    , genParticlesToken_(genptoken)
    , packedgentoken_(packedgentoken)
    , genTauToken_(genttoken)
    , verbosity(runValues["verbosity"])
{
    std::cout << "QCD ntuplizer running!" << std::endl; 
}

//===================================================================================================================
BJetNtuplizer::~BJetNtuplizer( void )
{
	
}

bool BJetNtuplizer::isGenMatch(const TLorentzVector& candVector, const TLorentzVector& genVector, double threshold) 
{
    return ((candVector.DeltaR(genVector) < threshold) );  // && (candVector.Pt()/genVector.Pt() < fGenMatchPtRmax) && (candVector.Pt()/genVector.Pt() > fGenMatchPtRmin)
}

//===================================================================================================================
bool BJetNtuplizer::fillBranches( edm::Event const & event, const edm::EventSetup& iSetup )
{
  event.getByToken(jetInputToken_, jets_);
  event.getByToken(packedpfcandidatesToken_, packedpfcandidates_);


  event.getByToken(genJetInputToken_, genjets_); 

  event.getByToken(verticeToken_, vertices_);

  event.getByToken(genParticlesToken_, genParticles_);

  event.getByToken(packedgentoken_, packedGenParticles_);
  int JetMatchCount = 0;
  edm::ESHandle<TransientTrackBuilder> builder; 
  iSetup.get<TransientTrackRecord>().get("TransientTrackBuilder", builder);

  edm::ESHandle<MagneticField> fieldHandle;
  const MagneticField *fMagneticField; 
  iSetup.get<IdealMagneticFieldRecord>().get(fieldHandle);    // TODO: put this at top 
  fMagneticField = fieldHandle.product();

  AnalyticalImpactPointExtrapolator extrapolator(fMagneticField); 

  for (unsigned int i=0; i<jets_->size(); i++) 
  {
    std::cout << "!!! Number of Jet: " << i << std::endl;
    const auto jet = jets_->at(i); 

    TLorentzVector recojet;
    recojet.SetPtEtaPhiM(jet.pt(), jet.eta(), jet.phi(), jet.mass());
    bool a = false;
    //const reco::GenJet *matchedJet = nullptr; 
    int DoubleMatchCheck = 0;
    int const_of_genjet = -999; 
    
    for (unsigned int k=0; k<genjets_->size(); k++) 
      {
        auto genjetparams = genjets_->at(k);
        TLorentzVector genjet;
        genjet.SetPtEtaPhiM(genjetparams.pt(), genjetparams.eta(), genjetparams.phi(), genjetparams.mass());

        if (isGenMatch(genjet, recojet, fGenMatchDrThres))
          {
            a = true;
            //matchedJet = &(genjets_->at(k)); 
            const_of_genjet = genjets_->size();
            std::cout << "!!! constituents of genjet:" << const_of_genjet << std::endl;
            DoubleMatchCheck++;
            JetMatchCount++;
          }
      }
    nBranches_->JetDoubleMatch.push_back(DoubleMatchCheck);
    nBranches_->JetMatchCounter.push_back(JetMatchCount);
    nBranches_->Const_Per_Genjet.push_back(const_of_genjet);
    // continue here, if none of the gen jets matched
    if (a == false)
      {
        continue;
      }
    
    //std::cout << "Number of constituents, daughters: " << jet.nConstituents() << ", " << jet.numberOfDaughters() << std::endl; 
    assert(jet.nConstituents() == static_cast<int>(jet.numberOfDaughters())); 
    nBranches_->JetPt.push_back(jet.pt());
    nBranches_->JetEta.push_back(jet.eta());
    nBranches_->JetPhi.push_back(jet.phi());
    nBranches_->nJet.push_back(i);
    nBranches_->nConstPerJet.push_back(jet.nConstituents());
    int MatchCount = 0;

    auto VX_Jet = jet.vx();
    auto VY_Jet = jet.vy();
    auto VZ_Jet = jet.vz();
    auto constituents = jet.getJetConstituents(); 

    reco::Vertex JetVtx(jet.vertex(), reco::Vertex::Error());
    KinematicVertexFactory vtxFactory; 
        RefCountedKinematicVertex muKinVtx = vtxFactory.vertex(VertexState(RecoVertex::convertPos(JetVtx.position()), RecoVertex::convertError(JetVtx.error())), JetVtx.chi2(), JetVtx.ndof()); 
    

    for (auto item: constituents) 
    {
      // Loop over the gen particles and find the matching one 
      TLorentzVector jetConstituent; 
      jetConstituent.SetPtEtaPhiM(item->pt(), item->eta(), item->phi(), item->mass()); 
      int nMatch = 0; 
      //if (abs(item->pdgId()) != 211) continue; 
      if(!static_cast<const pat::PackedCandidate*>(&*item)->hasTrackDetails()) continue; 
      nBranches_->DeltaRJetConst.push_back(jetConstituent.DeltaR(recojet));
      for (unsigned int j=0; j<packedGenParticles_->size(); j++) 
      {
        //std::cout << "Gen particle: " << j << std::endl; 
        auto genparticle = packedGenParticles_->at(j); 
        if (genparticle.status() == 1) // if it is a final state particle 
        {
          TLorentzVector genFinalState; 
          genFinalState.SetPtEtaPhiM(genparticle.pt(), genparticle.eta(), genparticle.phi(), genparticle.mass()); 
          // check if it is genmatched to the jet consituent
          if (isGenMatch(genFinalState, jetConstituent, fGenMatchDrThres))
          {
            
            reco::TransientTrack  const_track = (*builder).build(item->bestTrack());
            auto VX_Const = item->vx();
            auto VY_Const = item->vy(); 
            auto VZ_Const = item->vz();
            nBranches_->Pt.push_back(item->pt());
            nBranches_->Eta.push_back(item->eta());
            nBranches_->Phi.push_back(item->phi());
            nBranches_->Charge.push_back(item->charge());
            nBranches_->PvAssoQuality.push_back(static_cast<const pat::PackedCandidate*>(item.get())->pvAssociationQuality()); 
            nBranches_->DZ.push_back(abs(VZ_Const-VZ_Jet));
            nBranches_->DeltaRXY.push_back(sqrt(pow(VX_Jet - VX_Const, 2) + pow(VY_Jet - VY_Const, 2)));
            nBranches_->PID.push_back(genparticle.pdgId());
            nBranches_->recoPID.push_back(item->pdgId());
            nBranches_->nMatches.push_back(nMatch++);
            nBranches_->COJ.push_back(i);
            nBranches_->Mass.push_back(item->mass());
            
            MatchCount++;

            float neardz = 9999.;
            reco::Vertex docaVertex;  //docaVertex can point to a reco::Vertex. Adress is the nullptr adress.
            for( reco::VertexCollection::const_iterator vtx = vertices_->begin(); vtx != vertices_->end(); ++vtx)
            {
              float localDz = TMath::Abs(vtx->position().z() - VZ_Const);
              
              if (localDz < neardz)
              {
                neardz = localDz;
                docaVertex = *vtx; //stores the value(!) of vtr at the adress of the pointer docaVertex
              }
            }
            nBranches_->NearDZ.push_back(neardz);

            IPvariables IPvars = helper::computeDoca(const_track, muKinVtx, docaVertex, extrapolator);
            nBranches_->Doca.push_back(IPvars.doca());
            nBranches_->Docae.push_back(IPvars.docaError());
            nBranches_->Doca2d.push_back(IPvars.doca2D());
            nBranches_->Doca2de.push_back(IPvars.doca2DError());
            


          }
        }
      }
      

      std::cout << "The size of the pt vector is : "<< nBranches_->Pt.size() << std::endl;

    }

    std::cout << "Delta match: " << (const_of_genjet - MatchCount) << std::endl; 

    nBranches_->MatchCounter.push_back(MatchCount);

  }


  return true;

}

