#ifndef BJetNtuplizer_H
#define BJetNtuplizer_H

#include "../interface/CandidateNtuplizer.h"
#include "FWCore/Framework/interface/ConsumesCollector.h"
#include "DataFormats/PatCandidates/interface/PackedGenParticle.h"
#include "MyStruct.h"
class TFormula;

class BJetNtuplizer : public CandidateNtuplizer {

public:
   BJetNtuplizer(edm::EDGetTokenT<pat::MuonCollection> muonToken, 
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
        NtupleBranches* nBranches);

   
   ~BJetNtuplizer( void );
   
   bool 	fillBranches      ( edm::Event const & event, const edm::EventSetup& iSetup );

   double isGenMatch(const TLorentzVector& candVector, const TLorentzVector& genVector, double threshold = 0.1);  
   
   private:
     edm::EDGetTokenT<pat::MuonCollection> muonToken_; 
     edm::EDGetTokenT<reco::VertexCollection> verticeToken_; 
     edm::EDGetTokenT<reco::BeamSpot> bsToken_; 
     edm::EDGetTokenT<pat::JetCollection>     jetInputToken_  ; 
     edm::EDGetTokenT<reco::GenJetCollection>     genJetInputToken_  ; 
     edm::EDGetTokenT<pat::PackedCandidateCollection> packedpfcandidatesToken_; 
     edm::EDGetTokenT<pat::PackedCandidateCollection> losttrackToken_; 
     edm::EDGetTokenT<edm::TriggerResults> HLTtriggersToken_; 
     edm::EDGetTokenT<pat::TriggerObjectStandAloneCollection> triggerObjects_; 
     edm::EDGetTokenT<reco::GenParticleCollection> genParticlesToken_; 
     edm::EDGetTokenT<pat::PackedGenParticleCollection> packedgentoken_; 
     edm::EDGetTokenT<std::vector<reco::GenJet>> genTauToken_; 

     edm::Handle<pat::MuonCollection> muons_;  
     edm::Handle<reco::VertexCollection> vertices_; 
     edm::Handle<reco::BeamSpot> beamspot_; 
     edm::Handle<pat::JetCollection>      jets_       ;
     edm::Handle<reco::GenJetCollection>      genjets_       ;
     edm::Handle<std::vector<pat::PackedCandidate>> packedpfcandidates_; 
     edm::Handle<std::vector<pat::PackedCandidate>> losttrack_; 
     edm::Handle<edm::TriggerResults> HLTtriggers_; 
     edm::Handle<pat::TriggerObjectStandAloneCollection> triggerObjects; 
     edm::Handle<reco::GenParticleCollection> genParticles_; 
     edm::Handle<pat::PackedGenParticleCollection> packedGenParticles_; 
     edm::Handle<std::vector<reco::GenJet>> genTaus_; 

     Double_t fGenMatchDrThres = 0.01;  
     Double_t fGenMatchPtRmax = 1.15; 
     Double_t fGenMatchPtRmin = 0.85; 

    
     int verbosity = 0; 
   
    
};

#endif // BJetNtuplizer_H
