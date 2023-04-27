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

  event.getByToken(genParticlesToken_, genParticles_);

  event.getByToken(packedgentoken_, packedGenParticles_);

  //std::cout << "Size of jet collection: " << jets_->size() << std::endl; 
    
  for (unsigned int i=0; i<jets_->size(); i++) 
  {
    std::cout << "!!! Number of Jet: " << i << std::endl;
    const auto jet = jets_->at(i); 
    //std::cout << "Jet pt: " << jet.pt() << std::endl; 

    TLorentzVector recojet;
    recojet.SetPtEtaPhiM(jet.pt(), jet.eta(), jet.phi(), jet.mass());
    bool a = false;
    int JetMatchCount = 0;

    for (unsigned int k=0; k<genjets_->size(); k++) 
      {
        auto genjetparams = genjets_->at(k);
        TLorentzVector genjet;
        genjet.SetPtEtaPhiM(genjetparams.pt(), genjetparams.eta(), genjetparams.phi(), genjetparams.mass());

        //bool HasBeenGenMatched = false;
      

        if (isGenMatch(genjet, recojet, fGenMatchDrThres))
          {
            //std::cout << "!!! Something has been genmatched:" << HasBeenGenMatched;
            std::cout << "!!! Something has been genmatched" << a << std::endl;
            a = true;
            JetMatchCount++;
          }
      }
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

    /*for (int j=0; j < jet.nConstituents(); j++) 
    {
      auto item = static_cast<const pat::PackedCandidate*>(jet.daughter(j)); 
      //std::cout << "Type of jet constituent: " << typeid(item).name() << std::endl; 
      //if (item->status() == 1) // Final state particles
      {
        std::cout << "\tConstituent pid: " << item->pdgId() << ", status: " << item->status() << std::endl; 
      }
    }*/

    auto constituents = jet.getJetConstituents(); 

    for (auto item: constituents) 
    {
      //auto item = static_cast<const pat::PackedCandidate*>(jet.daughter(j)); 
      //std::cout << "Type of jet constituent: " << typeid(item).name() << std::endl; 
      //if (item->status() == 1) // Final state particles
      {
        //std::cout << "\tConstituent pid: " << item->pdgId() << std::endl; 
      }

      // Loop over the gen particles and find the matching one 
      TLorentzVector jetConstituent; 
      jetConstituent.SetPtEtaPhiM(item->pt(), item->eta(), item->phi(), item->mass()); 
      //std::cout << "Size of gen collection: " << genParticles_->size() << std::endl; 
      int nMatch = 0; 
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
            //std::cout << "Final state particle of type " << genparticle.pdgId() << " matched to jet constituent with status " << item->status() << std::endl;
            nBranches_->Pt.push_back(item->pt());
            nBranches_->Eta.push_back(item->eta());
            nBranches_->Phi.push_back(item->phi());
            nBranches_->PID.push_back(genparticle.pdgId());
            nBranches_->recoPID.push_back(item->pdgId());
            nBranches_->nMatches.push_back(nMatch++);
            nBranches_->COJ.push_back(i);
            
            MatchCount++;
          }
        }
      }
      

      std::cout << "The size of the pt vector is : "<< nBranches_->Pt.size() << std::endl;

    }

    nBranches_->MatchCounter.push_back(MatchCount);

  }


  return true;

}

