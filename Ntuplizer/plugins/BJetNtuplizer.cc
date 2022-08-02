#include "../interface/BJetNtuplizer.h"
#include "DataFormats/PatCandidates/interface/MET.h"
#include "CommonTools/Utils/interface/StringCutObjectSelector.h"
#include <TFormula.h>
#include "FWCore/Framework/interface/ConsumesCollector.h"
#include <typeinfo>

//===================================================================================================================        
BJetNtuplizer::BJetNtuplizer( 	edm::EDGetTokenT<pat::MuonCollection> muonToken, 
        edm::EDGetTokenT<reco::VertexCollection> verticeToken, 
        edm::EDGetTokenT<reco::BeamSpot> bsToken, 
        edm::EDGetTokenT<pat::JetCollection>       jettoken    ,
        edm::EDGetTokenT<pat::PackedCandidateCollection> packedpfcandidatesToken, 
        edm::EDGetTokenT<pat::PackedCandidateCollection> losttrackToken, 
        edm::EDGetTokenT<edm::TriggerResults> triggertoken, 
        edm::EDGetTokenT<pat::TriggerObjectStandAloneCollection> triggerobject, 
        edm::EDGetTokenT<reco::GenParticleCollection> genptoken, 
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
    , packedpfcandidatesToken_(packedpfcandidatesToken)
    , losttrackToken_(losttrackToken)
    , HLTtriggersToken_(triggertoken)
    , triggerObjects_(triggerobject)
    , genParticlesToken_(genptoken)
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

  std::cout << "Size of jet collection: " << jets_->size() << std::endl; 
    
  for (unsigned int i=0; i<jets_->size(); i++) 
  {
    const auto jet = jets_->at(i); 
    std::cout << "Jet pt: " << jet.pt() << std::endl; 

    std::cout << "Number of constituents, daughters: " << jet.nConstituents() << ", " << jet.numberOfDaughters() << std::endl; 
    assert(jet.nConstituents() == static_cast<int>(jet.numberOfDaughters())); 

    for (int j=0; j < jet.nConstituents(); j++) 
    {
      auto item = static_cast<const pat::PackedCandidate*>(jet.daughter(j)); 
      //std::cout << "Type of jet constituent: " << typeid(item).name() << std::endl; 
      //if (item->status() == 1) // Final state particles
      {
        std::cout << "\tConstituent pid: " << item->pdgId() << ", status: " << item->status() << std::endl; 
      }
    }

    auto constituents = jet.getJetConstituents(); 

    for (auto item: constituents) 
    {
      //auto item = static_cast<const pat::PackedCandidate*>(jet.daughter(j)); 
      //std::cout << "Type of jet constituent: " << typeid(item).name() << std::endl; 
      //if (item->status() == 1) // Final state particles
      {
        std::cout << "\tConstituent pid: " << item->pdgId() << ", status: " << item->status() << std::endl; 
      }
    }
  }


  return true;

}

