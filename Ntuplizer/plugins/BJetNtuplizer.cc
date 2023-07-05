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

double BJetNtuplizer::isGenMatch(const TLorentzVector& genVector, const TLorentzVector& candVector, double threshold) 
{
  float DR = candVector.DeltaR(genVector);
  if (((DR < threshold) ) && (candVector.Pt()/genVector.Pt() > 0.85) && (candVector.Pt()/genVector.Pt() < 1.15))
  {
    return (DR);
  }

  else 
  {
    return(9999999.);
  }
    // && (candVector.Pt()/genVector.Pt() < fGenMatchPtRmax) && (candVector.Pt()/genVector.Pt() > fGenMatchPtRmin)
    //return ((dR < fGenMatchDrThres) && (pf.pt()/genParticleP4.Pt() < fGenMatchPtRmax) && (pf.pt()/genParticleP4.Pt() > fGenMatchPtRmin)); 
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
  float DRJ = 99999. ;
  for (unsigned int i=0; i<jets_->size(); i++) 
  {
    //std::cout << "!!! Number of Jet: " << i << std::endl; 
    const auto jet = jets_->at(i); 

    TLorentzVector recojet;
    recojet.SetPtEtaPhiM(jet.pt(), jet.eta(), jet.phi(), jet.mass());
    bool a = false;
    //const reco::GenJet *matchedJet = nullptr; 
    int DoubleMatchCheck = 0;
    int const_of_genjet = -999;
    int pion_counter = 0;
    int kaon_counter = 0;
    int proton_counter = 0;
    float JetThres = 0.1;
    
    for (unsigned int k=0; k<genjets_->size(); k++) 
      {
        auto genjetparams = genjets_->at(k);
        TLorentzVector genjet;
        genjet.SetPtEtaPhiM(genjetparams.pt(), genjetparams.eta(), genjetparams.phi(), genjetparams.mass());

        if ((recojet.DeltaR(genjet) < JetThres) && (recojet.Pt()/genjet.Pt() > 0.85) && (recojet.Pt()/genjet.Pt() < 1.15))
          {
            DRJ = recojet.DeltaR(genjet);
            a = true;
            const_of_genjet = genjets_->size();
            //std::cout << "!!! constituents of genjet:" << const_of_genjet << std::endl; 
            DoubleMatchCheck++;
            JetMatchCount++;
          }
      }
    if (DRJ > JetThres)
    {
      std::cout << "DRJ > JetThres" << DRJ << "> ?" << JetThres << std::endl;
      continue;
    }
    nBranches_->DeltaRJET.push_back(DRJ);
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
    nBranches_->Random.push_back(1+ (rand() % 10));
    //std::cout<<"!!!Number of Jet:"<< i << endl; 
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
      
      if (abs(item->pdgId()) != 211) continue; 
      if(!static_cast<const pat::PackedCandidate*>(&*item)->hasTrackDetails()) continue;
      //if abs(pdgid = el oder posi) continue; 
      float DRC = 999999. ;
      int PID = 999999 ;
      
      for (unsigned int j=0; j<packedGenParticles_->size(); j++) 
      {
        //std::cout << "Gen particle: " << j << std::endl; 
        auto genparticle = packedGenParticles_->at(j); 
        if (genparticle.status() == 1) // if it is a final state particle 
        {
          TLorentzVector genFinalState; 
          genFinalState.SetPtEtaPhiM(genparticle.pt(), genparticle.eta(), genparticle.phi(), genparticle.mass()); 
          // check if it is genmatched to the jet consituent
          double deltaR = isGenMatch(genFinalState, jetConstituent, fGenMatchDrThres);

          if (deltaR < DRC)
          {
            DRC = deltaR;
            PID = genparticle.pdgId();
          }
        }
      }

      if (DRC < fGenMatchDrThres)
      {
        reco::TransientTrack  const_track = (*builder).build(item->bestTrack());
        
        if (abs(PID) == 211)
        {
          pion_counter++;
        }
        if(abs(PID) == 321)
        {
          kaon_counter++;
        }
        if (abs(PID) == 2212)
        {
          proton_counter++;
        }

        nMatch++;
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
        nBranches_->PID.push_back(PID);
        //if ((abs(PID) != 211) && (abs(PID) != 321) && (abs(PID) != 2212))
        //{
          //std::cout << "!!! PID speziell: " << PID << std::endl;
        //}
        nBranches_->recoPID.push_back(item->pdgId());
        nBranches_->COJ.push_back(i);
        nBranches_->Mass.push_back(item->mass());
        nBranches_->DeltaRJetConst.push_back(DRC);
        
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
      

      //std::cout << "The size of the pt vector is : "<< nBranches_->Pt.size() << std::endl; 
      nBranches_->nMatches.push_back(nMatch);

    }

    //std::cout << "Delta match: " << (const_of_genjet - MatchCount) << std::endl;   

    if (i == 0)
    {
      if ((kaon_counter < 1) and (proton_counter < 1))
      {
        nBranches_->reset();
        continue;
      }
    }
    std::cout << "Number of kaons in event:" << kaon_counter << std::endl;
    std::cout << "Number of protons in event:" << proton_counter <<std::endl;
    std::cout << "Number of corresponding jets" << i << std::endl;
    nBranches_->MatchCounter.push_back(MatchCount);
    nBranches_->Pion_Counter.push_back(pion_counter);
    nBranches_->Kaon_Counter.push_back(kaon_counter);
    nBranches_->Proton_Counter.push_back(proton_counter);
    

  }


  return true;

}

