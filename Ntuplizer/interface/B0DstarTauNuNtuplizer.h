#ifndef B0DstarTauNuNtuplizer_H
#define B0DstarTauNuNtuplizer_H

#include "../interface/CandidateNtuplizer.h"
#include "../interface/MyStruct.h"
//#include "DataFormats/JetMatching/interface/JetFlavourMatching.h"
//#include "DataFormats/JetMatching/interface/JetFlavour.h"

#include "DataFormats/VertexReco/interface/VertexFwd.h"
#include "DataFormats/VertexReco/interface/Vertex.h"
//#include "DataFormats/PatCandidates/interface/Jet.h"
#include "DataFormats/PatCandidates/interface/PackedCandidate.h"
#include "DataFormats/Candidate/interface/Candidate.h"

#include "JetMETCorrections/Modules/interface/JetResolution.h"
//#include <CondFormats/JetMETObjects/interface/JetResolutionObject.h>

#include "DataFormats/BeamSpot/interface/BeamSpot.h"

// for vertexing
#include "PhysicsTools/PatUtils/interface/TriggerHelper.h"
#include "EgammaAnalysis/ElectronTools/interface/ElectronEffectiveArea.h"

#include "FWCore/Framework/interface/ESHandle.h"
#include "FWCore/MessageLogger/interface/MessageLogger.h"
#include "FWCore/Common/interface/TriggerNames.h"

#include "DataFormats/Common/interface/Handle.h"  // edm::Handle
#include "DataFormats/GsfTrackReco/interface/GsfTrack.h"   
#include "DataFormats/GsfTrackReco/interface/GsfTrackFwd.h"
#include "DataFormats/TrackReco/interface/DeDxData.h" 
#include "DataFormats/MuonReco/interface/MuonSelectors.h"
#include "DataFormats/MuonReco/interface/MuonQuality.h"

#include "DataFormats/Math/interface/deltaR.h"
//#include "DataFormats/Common/interface/TriggerResults.h"
//#include "DataFormats/PatCandidates/interface/TriggerObjectStandAlone.h"
#include "DataFormats/HepMCCandidate/interface/GenParticle.h"
#include "DataFormats/PatCandidates/interface/PackedGenParticle.h"
#include "DataFormats/HepMCCandidate/interface/GenParticleFwd.h"
//#include "DataFormats/PatCandidates/interface/TriggerEvent.h"

#include "TrackingTools/IPTools/interface/IPTools.h"
#include "TrackingTools/TransientTrack/interface/TransientTrack.h"             
#include "TrackingTools/TransientTrack/interface/TransientTrackBuilder.h"
#include "TrackingTools/Records/interface/TransientTrackRecord.h"
#include "TrackingTools/GeomPropagators/interface/AnalyticalImpactPointExtrapolator.h"
#include "TrackingTools/PatternTools/interface/TwoTrackMinimumDistance.h"
#include "TrackingTools/PatternTools/interface/TransverseImpactPointExtrapolator.h"
#include "TrackingTools/PatternTools/interface/ClosestApproachInRPhi.h"
#include "MagneticField/Engine/interface/MagneticField.h"
#include "MagneticField/Records/interface/IdealMagneticFieldRecord.h"

#include "RecoVertex/KinematicFit/interface/KinematicParticleFitter.h"
#include "RecoVertex/KinematicFit/interface/KinematicParticleVertexFitter.h"
#include "RecoVertex/KinematicFit/interface/KinematicConstrainedVertexFitter.h"
#include "RecoVertex/KinematicFit/interface/MassKinematicConstraint.h"
#include "RecoVertex/KinematicFit/interface/MultiTrackMassKinematicConstraint.h"
#include "RecoVertex/KinematicFitPrimitives/interface/KinematicParticleFactoryFromTransientTrack.h"
#include "RecoVertex/VertexTools/interface/VertexDistanceXY.h"
#include "RecoVertex/VertexTools/interface/VertexDistance3D.h"
#include "RecoVertex/VertexPrimitives/interface/ConvertToFromReco.h"
#include "RecoVertex/AdaptiveVertexFit/interface/AdaptiveVertexFitter.h"
#include "RecoVertex/VertexPrimitives/interface/TransientVertex.h"
#include "RecoVertex/KalmanVertexFit/interface/KalmanVertexFitter.h"

#include "RecoVertex/PrimaryVertexProducer/interface/VertexHigherPtSquared.h"
#include "RecoBTag/SecondaryVertex/interface/SecondaryVertex.h"
#include "RecoVertex/KinematicFitPrimitives/interface/RefCountedKinematicTree.h"


// kinematic fit package
#include "DataFormats/TrackReco/interface/Track.h"
#include "DataFormats/TrackReco/interface/TrackFwd.h"
#include "FWCore/Framework/interface/MakerMacros.h"

#include "RecoVertex/KinematicFitPrimitives/interface/ParticleMass.h"
#include "RecoVertex/KinematicFitPrimitives/interface/MultiTrackKinematicConstraint.h"
#include "RecoVertex/KinematicFit/interface/TwoTrackMassKinematicConstraint.h"


#include "CommonTools/Statistics/interface/ChiSquaredProbability.h"

#include "PhysicsTools/JetMCUtils/interface/JetMCTag.h"

#include "FWCore/ParameterSet/interface/FileInPath.h"
#include "PhysicsTools/TensorFlow/interface/TensorFlow.h"

#include "helper.h"

#include <tuple>
#include <sstream>
#include <iostream>
#include <cstdlib>
#include <fstream>
#include <string>
#include <algorithm> 
#include <stdio.h>
#include <stdlib.h>
#include <vector>
#include <map>

//struct particle_cand 
//{
//
//  // Longitudinal impact parameter and its significance
//  Float_t lip;
//  Float_t lips;
//  
//  // Impact parameter for the PV and its significance
//  Float_t pvip;
//  Float_t pvips;
//
//  // Flight length and its significance
//  Float_t fl3d;
//  Float_t fls3d;
//  
//  // opening angle
//  Float_t alpha;
//
//};

typedef std::vector<std::pair<const edm::Ref<pat::PackedCandidateCollection>, reco::TransientTrack> > PFtrackCollection; 



class B0DstarTauNuNtuplizer : public CandidateNtuplizer {


public:
    B0DstarTauNuNtuplizer(edm::EDGetTokenT<pat::MuonCollection> muonToken, 
		edm::EDGetTokenT<reco::VertexCollection> verticeToken, 
		edm::EDGetTokenT<reco::BeamSpot> bsToken, 
		edm::EDGetTokenT<pat::PackedCandidateCollection> packedpfcandidatesToken, 
		edm::EDGetTokenT<pat::PackedCandidateCollection> losttrackToken, 
        edm::EDGetTokenT<pat::ElectronCollection> electronToken,
		edm::EDGetTokenT<edm::TriggerResults> triggertoken, 
		edm::EDGetTokenT<pat::TriggerObjectStandAloneCollection> triggerobject, 
		edm::EDGetTokenT<reco::GenParticleCollection> genptoken, 
        edm::EDGetTokenT<pat::PackedGenParticleCollection> packedgenparticlestoken, 
		edm::EDGetTokenT<std::vector<reco::GenJet>> genttoken, 
        edm::ESGetToken<ParticleDataTable, edm::DefaultRecord> pdtToken_,
        edm::ESGetToken<TransientTrackBuilder, TransientTrackRecord> ttbToken_,
        edm::ESGetToken<MagneticField, IdealMagneticFieldRecord> mfToken_,
		std::map< std::string, bool >& runFlags, 
		std::map< std::string, double >& runValues, 
		std::map< std::string, std::string >& runStrings, 
		NtupleBranches* nBranches);

    ~B0DstarTauNuNtuplizer( void ); 

    std::tuple<Float_t, TransientVertex> vertexProb(const std::vector<reco::TransientTrack>& tracks); 

    void calculateIPvariables(Candidate& cand, 
        const AnalyticalImpactPointExtrapolator& extrapolator, 
		const reco::Vertex& wrtVertex); 
  
    std::pair<bool, Measurement1D> absoluteImpactParameter(const TrajectoryStateOnSurface& tsos, 
		const RefCountedKinematicVertex& vertex, 
		VertexDistance& distanceComputer); 


    math::PtEtaPhiMLorentzVector daughter_p4(std::vector< RefCountedKinematicParticle > fitted_children, size_t i); 

    float MuonPFIso(pat::Muon muon); 
    bool fillBranches( edm::Event const & event, const edm::EventSetup& iSetup ); 
    Float_t getMaxDoca(std::vector<RefCountedKinematicParticle> &kinParticles); 
    Float_t getMinDoca(std::vector<RefCountedKinematicParticle> &kinParticles); 
    TVector3 getVertex(const reco::GenParticle& part); 

    void printout(const RefCountedKinematicVertex& myVertex); 
    void printout(const RefCountedKinematicParticle& myParticle); 
    void printout(const RefCountedKinematicTree& myTree); 

    Int_t decaymode_id(std::string str); 

    bool checkTriggers(edm::Handle<edm::TriggerResults>& HLTtriggers, const edm::TriggerNames& trigNames, std::vector<std::string>& finalTriggerName); 

    void doGenMatching(edm::Event const & event); 

    std::vector<D0Candidate> reconstructD0Candidate(edm::Event const & event, const PFtrackCollection& tracksprefiltered, const AnalyticalImpactPointExtrapolator& extrapolator, std::unordered_map<std::string, TLorentzVector>& genParticles, const pat::Muon&); 
    std::vector<DstarCandidate> reconstructDstarCandidate(const PFtrackCollection& tracksprefiltered, const std::vector<D0Candidate>& D0cand, const AnalyticalImpactPointExtrapolator& extrapolator, std::unordered_map<std::string, TLorentzVector>& genVectorsMatched, const pat::Muon&); 
    std::vector<std::pair<TauCandidate, BCandidate> > reconstructTauCandidate(edm::Event const & event, std::vector<PiTrackCandidate>& trackcandidates, const DstarCandidate& DstarCand, const std::vector<Float_t>& mydnn, const AnalyticalImpactPointExtrapolator& extrapolator, const pat::Muon&, const PFtrackCollection&); 
    IPvariables computeDoca(reco::TransientTrack& track, const RefCountedKinematicVertex& vertex, const reco::Vertex& refVertex, const AnalyticalImpactPointExtrapolator& extrapolato); 
    //std::vector<pat::PackedCandidate> filterPFcandidates(const std::vector<PiTrackCandidate>& trackcandidates); 
    //std::vector<pat::PackedCandidate> 
    void filterPFcandidatesDNN(std::vector<PiTrackCandidate>& trackcandidates, const DstarCandidate& Dstarcand); 
    bool genMatchTrack(const pat::PackedCandidate& pf, const TLorentzVector& genParticleP4, Double_t dR = -999.); 
    std::vector<D0Candidate> reconstructGenD0Candidate(const edm::Handle<std::vector<pat::PackedCandidate> >&, const AnalyticalImpactPointExtrapolator& extrapolator, std::unordered_map<std::string, TLorentzVector>& genVectorsMatched); 
    std::vector<DstarCandidate> reconstructGenDstarCandidate(const edm::Handle<std::vector<pat::PackedCandidate> >& trackcandidates, const std::vector<D0Candidate>&, const AnalyticalImpactPointExtrapolator& extrapolator, std::unordered_map<std::string, TLorentzVector>& genVectorsMatched); 
    TLorentzVector convertLorentzVector(const math::XYZTLorentzVectorD& myLorentzVector); 
    void alternativeGenUnpacking(const edm::Event& event, const TString&); 
    template <typename T>
    bool checkOverlap(const reco::Candidate *cand, const T& collection);
    void recoverPackedGen(const reco::GenParticleRef& directAncestor, const reco::GenParticleRef& initialAncestor, const reco::GenParticleRef& vetoedAncestor, std::vector<const pat::PackedGenParticle*>& collection);
    void recoverPackedGen(const reco::GenParticleRef& directAncestor, const reco::GenParticleRef& vetoedAncestor, std::vector<const pat::PackedGenParticle*>& collection);
    void genMatchTracks(const edm::Handle<std::vector<pat::PackedCandidate> >& pfCollection);
    TLorentzVector getGenKinematics(const reco::GenParticle* genCand);
    void genMatchTracks(const PFtrackCollection& trackCandidateCollection); 
    bool verifyGenMatching(const DstarCandidate& Dstarcands, const taucand& Taucand, const pat::PackedCandidate *pf1, const pat::PackedCandidate *pf2, const pat::PackedCandidate *pf3, MatchCheck&);
    bool isGenMatch(const TLorentzVector& candVector, const TLorentzVector& genVector);
    int matchTrack(const pat::PackedCandidate& track);
    TLorentzVector getKinematics(const reco::Candidate* cand, double mass = -1.); 
    void atomicDbg(const std::string& message);
    void finaliseTau(TauCandidate&); 
    void finaliseBCandidate(BCandidate&, const DstarCandidate&, const TauCandidate&); 
    void finaliseD0Candidate(D0Candidate&); 
    void finaliseDstarCandidate(DstarCandidate&); 
    void fillTauVariables(const std::vector<std::pair<TauCandidate, BCandidate> >& candidates, NtupleBranches&); 
    void fillTauVariables(const TauCandidate&, NtupleBranches&); 
    void fillBVariables(const BCandidate&, NtupleBranches&); 
    void fillD0Variables(const D0Candidate&, NtupleBranches&); 
    void fillDstarVariables(const DstarCandidate&, NtupleBranches&); 
    //TLorentzVector getKinematics(const pat::Candidate* cand, double mass = -1.);
    // TODO: implement methods for: prefilter tracks for D0, Dstar, tau. 
    void resetVectors(); 
    void resetVariables(); 
    void resetGenDecay(); 
  
private:
    // For tau and B collection sorting 
    struct 
    {
        bool operator()(const std::pair<TauCandidate, BCandidate>& element1, const std::pair<TauCandidate, BCandidate>& element2) const 
        { 
            return  measure(element1) > measure(element2); 
        }   

        float measure(const std::pair<TauCandidate, BCandidate>& element) const 
        {
            return element.first.pt; 
        }   

    } SortCandidates; 
    edm::EDGetTokenT<pat::MuonCollection> muonToken_; 
    edm::EDGetTokenT<reco::VertexCollection> verticeToken_; 
    edm::EDGetTokenT<reco::BeamSpot> bsToken_; 
    edm::EDGetTokenT<pat::PackedCandidateCollection> packedpfcandidatesToken_; 
    edm::EDGetTokenT<pat::PackedCandidateCollection> losttrackToken_; 
    edm::EDGetTokenT<pat::ElectronCollection> electronToken_;   
    edm::EDGetTokenT<edm::TriggerResults> HLTtriggersToken_; 
    edm::EDGetTokenT<pat::TriggerObjectStandAloneCollection> triggerObjects_; 
    edm::EDGetTokenT<reco::GenParticleCollection> genParticlesToken_; 
    edm::EDGetTokenT<pat::PackedGenParticleCollection> packedgenParticlesToken_; 
    edm::EDGetTokenT<std::vector<reco::GenJet>> genTauToken_; 
    edm::ESGetToken<ParticleDataTable, edm::DefaultRecord> particleDataToken; 
    edm::ESGetToken<TransientTrackBuilder, TransientTrackRecord> transientTrackBuilderToken;
    edm::ESGetToken<MagneticField, IdealMagneticFieldRecord> magneticFieldToken;

    edm::Handle<pat::MuonCollection> muons_; 
    edm::Handle<reco::VertexCollection> vertices_; 
    edm::Handle<reco::BeamSpot> beamspot_; 
    edm::Handle<std::vector<pat::PackedCandidate>> packedpfcandidates_; 
    edm::Handle<std::vector<pat::PackedCandidate>> losttrack_; 
    edm::Handle<pat::ElectronCollection> electrons_;
    edm::Handle<edm::TriggerResults> HLTtriggers_; 
    edm::Handle<pat::TriggerObjectStandAloneCollection> triggerObjects; 
    edm::Handle<reco::GenParticleCollection> genParticles_; 
    edm::Handle<pat::PackedGenParticleCollection> packedgenParticles_; 
    edm::Handle<std::vector<reco::GenJet>> genTaus_; 
    edm::ESHandle<ParticleDataTable> particleDataHandle;

    edm::ESHandle<TransientTrackBuilder> builder; 

    const MagneticField *fMagneticField; 

    edm::ESHandle<MagneticField> fieldHandle;

    KinematicParticleFactoryFromTransientTrack pFactory;
    KinematicParticleVertexFitter kpvFitter;

    //AnalyticalImpactPointExtrapolator extrapolator;

    // Externally provided parameters 
    float dzThres; 
    float flightSigThres; 
    float c_vprob; 
    float flightSigThresTau; 
    float vprobThresTau; 
    float c_dnn; 
    float D0MassWindow; 
    float DstarMassWindow; 
    int fTauCharge; 

    // Steering flags 
    bool debug; 

    bool displayMCstats; 

    std::string sample; 
    bool isMC; 
    bool useDNN_; 
    bool tauonly;  // Flag to specify if owe want to genmatch only the taun candidate (for efficiency in DNN training input)
    bool wrongSign; 

    std::string dnnfile_; 

    unsigned int verbosity; 

    // For debuging
    ofstream dnndebugfile; 
    ofstream dnnresponsefile;

    // Internal arguments 

    reco::Vertex muonVertex;

    Int_t npf_after_dnn = 0; 
    Int_t npf_before_dnn = 0; 
    Int_t isgen3 = 0; 
    Int_t isgen3matched = 0; 
    Int_t npf_qr = 0; 

    std::vector<Int_t> vec_gentaudm; 
    std::vector<TLorentzVector> vec_gentaup4; 
    std::vector<std::vector<TLorentzVector>> gps; 

    ParticleMass muon_mass = 0.1056583; 
    ParticleMass jpsi_mass = 3.09687; 
    ParticleMass pion_mass = 0.139571; 
    ParticleMass kaon_mass = 0.493677; 
    ParticleMass phi_mass = 1.019461; 
    ParticleMass ds_mass = 2.01026; 
    ParticleMass d0_mass = 1.86483; 
   
    float muon_sigma = 0.0000001; 
    float jp_m_sigma = 0.00004; 
    float pion_sigma = 0.000016; 
    float kaon_sigma = 0.000016; 
    float phi_sigma = 0.000016; 
    float ds_sigma = 0.00005; 
    float d0_sigma = 0.00005; 

    float chi = 0.; 
    float ndf = 0.; 

    Float_t mass_kaon = 0.493677; // TODO: rename to PDG_B0_mass etc. 
    Float_t mass_pion = 0.139571; 
    Float_t mass_D0 = 1.86483; 
    Float_t mass_Dstar = 2.01026; 
    Float_t mass_B0 = 5.27965; // TODO: cleanup this, why is it duplicate w.r.t above? 
 
   // Data formats for Gen content
    Int_t numGenSigPerEvent = 0; 
    TString genmatchoutputname = "BtoDstarTauNuNtuplizerGenContent.txt"; 

    Double_t fGenMatchDrThres = 0.015; // TODO: set this in the config file 
    Double_t fGenMatchPtRmax = 1.15; 
    Double_t fGenMatchPtRmin = 0.85; 

    bool tracksmatched = false; 

    std::vector<const reco::GenParticle*> genB0; 
    std::vector<const reco::GenParticle*> genDstar; 
    std::vector<const reco::GenParticle*> genD0; 
    std::vector<const reco::GenParticle*> genTau; 
    std::vector<const reco::GenParticle*> genPis; 
    std::vector<const reco::GenParticle*> genK; 
    std::vector<const reco::GenParticle*> genPi; 
    std::vector<const reco::GenParticle*> genNuBar; 
    std::vector<const reco::GenParticle*> genNu;  
    std::vector<std::vector<const reco::Candidate*> > genTauPis;  
    std::vector<std::vector<const reco::GenParticle*> > genTauPi0; 
    std::vector<std::vector<const reco::GenParticle*> > additionals; 
    std::vector<std::vector<reco::GenParticle> > neutrals; 

    std::vector<int> trackMatching; // TODO: include it in the latter

    Float_t ptsum = 0.;

   	const int numberofDNN = 20; //50

    const int batchsize = 10; 

    helper::genInfo* myGenInfo; 

    tensorflow::MetaGraphDef* graphDef; 
    tensorflow::Session* session; 
    tensorflow::Tensor data; // (tensorflow::DT_FLOAT, { 1, 50, 8 }); // single batch of dimension 10
    tensorflow::Tensor label; // (tensorflow::DT_FLOAT, { 1,50}); 
    tensorflow::Tensor add_global; //(tensorflow::DT_FLOAT, { 1, 2 }); 
    tensorflow::Tensor isTraining; //(tensorflow::DT_FLOAT, { 1, 2 }); 
    tensorflow::Tensor norm; //(tensorflow::DT_FLOAT, { 1, 2 }); 

    //   tensorflow::MetaGraphDef* graphDef_old;
   tensorflow::MetaGraphDef* graphDef_perPF;
   //   tensorflow::MetaGraphDef* graphDef_perEVT_v2;

   //   tensorflow::Session* session_old;
   tensorflow::Session* session_perPF;
   //   tensorflow::Session* session_perEVT_v2;

   tensorflow::Tensor data_perPF; // (tensorflow::DT_FLOAT, { 1, 50, 8 }); // single batch of dimension 10
   // (tensorflow::DT_FLOAT, { 1, 50, 8 }); // single batch of dimension 10

   //   tensorflow::Tensor label_perPF; // (tensorflow::DT_FLOAT, { 1,50}); 
   //   tensorflow::Tensor label_perEVT; // (tensorflow::DT_FLOAT, { 1,50}); 
   //   tensorflow::Tensor label_perEVT_v2; // (tensorflow::DT_FLOAT, { 1,50}); 
   tensorflow::Tensor label_perPF; // (tensorflow::DT_FLOAT, { 1,50}); 
   // (tensorflow::DT_FLOAT, { 1,50}); 

   //   tensorflow::Tensor data_old; // (tensorflow::DT_FLOAT, { 1, 50, 8 }); // single batch of dimension 10
   //   tensorflow::Tensor label_old; // (tensorflow::DT_FLOAT, { 1,50}); 
   //   tensorflow::Tensor add_global_old; //(tensorflow::DT_FLOAT, { 1, 2 }); 
   //   tensorflow::Tensor isTraining_old; //(tensorflow::DT_FLOAT, { 1, 2 }); 
   //   tensorflow::Tensor norm_old; //(tensorflow::DT_FLOAT, { 1, 2 }); 

    std::map<std::tuple<Int_t, Float_t, Float_t, Float_t>, std::vector<Int_t>> DNNidx; 
    std::map<std::tuple<Int_t, Float_t, Float_t, Float_t>, std::vector<Float_t>> DNNval; 

};

enum verbosityLevel { critical = 1, error = 2, assertion = 2, exception = 3, warning = 3, milestone = 4, debug = 3, info = 5, eventinfo = 1}; 




#endif // B0DstarTauNuNtuplizer_H

