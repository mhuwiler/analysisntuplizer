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
  
  
  for (unsigned int j=0; j<packedGenParticles_->size(); j++) 
  {
    auto genparticle = packedGenParticles_->at(j); 
    if (genparticle.status() == 1) // if it is a final state particle 
    {
      TLorentzVector genFinalState; 
      genFinalState.SetPtEtaPhiM(genparticle.pt(), genparticle.eta(), genparticle.phi(), genparticle.mass()); 
      nBranches_->Pt.push_back(genparticle.pt());
      nBranches_->Eta.push_back(genparticle.eta());
      nBranches_->Phi.push_back(genparticle.phi());
      nBranches_->Charge.push_back(genparticle.charge());     
      nBranches_->PID.push_back(genparticle.pdgId());
      nBranches_->Random.push_back((rand() % 10) + 1);
      
    }
  }

  return true;

}

