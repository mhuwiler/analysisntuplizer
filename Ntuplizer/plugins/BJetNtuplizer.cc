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
  
  edm::ESHandle<TransientTrackBuilder> builder; 
  iSetup.get<TransientTrackRecord>().get("TransientTrackBuilder", builder);

  edm::ESHandle<MagneticField> fieldHandle;
  const MagneticField *fMagneticField; 
  iSetup.get<IdealMagneticFieldRecord>().get(fieldHandle);    // TODO: put this at top 
  fMagneticField = fieldHandle.product();

  AnalyticalImpactPointExtrapolator extrapolator(fMagneticField); 
  
  for (unsigned int i = 0; i<jets_->size(); i++)
  {
    const auto jet = jets_->at(i);
    auto constituents = jet.getJetConstituents();
    std::cout << "!!!jet constituents taken" << std::endl;

    for (auto item: constituents) 
    {
      // Loop over the gen particles and find the matching one 
      TLorentzVector jetConstituent; 
      jetConstituent.SetPtEtaPhiM(item->pt(), item->eta(), item->phi(), item->mass()); 
      int nMatch = 0; 
      
      if(!static_cast<const pat::PackedCandidate*>(&*item)->hasTrackDetails()) continue;
      //if abs(pdgid = el oder posi) continue; 
      float DRC = 999999. ;
      int PID = 999999 ;
      
      for (unsigned int j=0; j<packedGenParticles_->size(); j++) 
      {
        auto genparticle = packedGenParticles_->at(j); 
        if (genparticle.status() == 1) // if it is a final state particle 
        {
          TLorentzVector genFinalState; 
          genFinalState.SetPtEtaPhiM(genparticle.pt(), genparticle.eta(), genparticle.phi(), genparticle.mass()); 
          // check if the jetConstituent is in the radius fGenMatchDrThres to the genparticle-candidate
          double deltaR = isGenMatch(genFinalState, jetConstituent, fGenMatchDrThres);

          if (deltaR < DRC) //if this genparticle-candidate is closer to the jetConstituent than the previous one...
          {
            //... match the two particles
            DRC = deltaR;
            PID = genparticle.pdgId();
          }
          
        }
      }

      if (DRC < fGenMatchDrThres) //if the closest genparticle to your jetConstituent is closer than the threshold -> if the jetConstituent is matched to a genparticle
      {
        std::cout << "Chosen!" << std::endl;
        reco::TransientTrack  const_track = (*builder).build(item->bestTrack());
        nMatch++;
        nBranches_->Pt.push_back(item->pt());
        nBranches_->Eta.push_back(item->eta());
        nBranches_->Phi.push_back(item->phi());
        nBranches_->Charge.push_back(item->charge());     
        nBranches_->PID.push_back(PID);
        nBranches_->recoPID.push_back(item->pdgId());
        nBranches_->Mass.push_back(item->mass());
        nBranches_->DeltaRConst.push_back(DRC);
        nBranches_->Random.push_back((rand() % 10) + 1);
      }
      
      nBranches_->nMatches.push_back(nMatch);

    }
  }

  return true;

}

