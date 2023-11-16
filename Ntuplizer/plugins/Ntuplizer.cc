#include "../interface/Ntuplizer.h"
#include "../interface/CandidateNtuplizer.h"
#include "../interface/METsNtuplizer.h"
#include "../interface/PileUpNtuplizer.h"
#include "../interface/GenEventNtuplizer.h"
#include "../interface/GenParticlesNtuplizer.h"
#include "../interface/VerticesNtuplizer.h"
#include "../interface/B0DstarTauNuNtuplizer.h"
#include "../interface/B0Dstar3piNtuplizer.h"

#include "DataFormats/PatCandidates/interface/TriggerObjectStandAlone.h"
#include "DataFormats/PatCandidates/interface/PackedTriggerPrescales.h"

#include "FWCore/ParameterSet/interface/FileInPath.h"

// #include "DataFormats/METReco/interface/PFMET.h"


///////////////////////////////////////////////////////////////////////////////////
Ntuplizer::Ntuplizer(const edm::ParameterSet& iConfig):
 

  beamToken_                  (consumes<reco::BeamSpot>(iConfig.getParameter<edm::InputTag>("beamSpot"))),
	vtxToken_             	    (consumes<reco::VertexCollection>(iConfig.getParameter<edm::InputTag>("vertices"))),
	rhoToken_             	    (consumes<double>(iConfig.getParameter<edm::InputTag>("rho"))),
	packedpfcandidatesToken_    (consumes<std::vector<pat::PackedCandidate>>(iConfig.getParameter<edm::InputTag>("packedpfcandidates"))), 
        svToken_                    (consumes<std::vector<reco::VertexCompositePtrCandidate>>(iConfig.getParameter<edm::InputTag>("SecondaryVertices"))), 
    losttrackToken_    (consumes<std::vector<pat::PackedCandidate>>(iConfig.getParameter<edm::InputTag>("losttrack"))),
	puinfoToken_          	    (consumes<std::vector<PileupSummaryInfo> >(iConfig.getParameter<edm::InputTag>("PUInfo"))),
	geneventToken_        	    (consumes<GenEventInfoProduct>(iConfig.getParameter<edm::InputTag>("genEventInfo"))),     
	lheEventProductToken_       (consumes<LHEEventProduct>(iConfig.getParameter<edm::InputTag>("externallheProducer"))),     
	genparticleToken_     	    (consumes<reco::GenParticleCollection>(iConfig.getParameter<edm::InputTag>("genparticles"))),
    gentauToken_     	    (consumes<std::vector<reco::GenJet>>(iConfig.getParameter<edm::InputTag>("gentaus"))),

	muonToken_	      	    (consumes<pat::MuonCollection>(iConfig.getParameter<edm::InputTag>("muons"))),
	electronToken_	      	    (consumes<pat::ElectronCollection>(iConfig.getParameter<edm::InputTag>("electrons"))),

	//mvaValuesMapToken_          (consumes<edm::ValueMap<float> >(iConfig.getParameter<edm::InputTag>("mvaValuesMap"))),
	//mvaCategoriesMapToken_      (consumes<edm::ValueMap<int> >(iConfig.getParameter<edm::InputTag>("mvaCategoriesMap"))),
	//ebRecHitsToken_             (consumes<edm::SortedCollection<EcalRecHit,edm::StrictWeakOrdering<EcalRecHit>>>(iConfig.getParameter<edm::InputTag>("ebRecHits"))),

	tauToken_	      	    (consumes<pat::TauCollection>(iConfig.getParameter<edm::InputTag>("taus"))),
				     //tauBoostedTauToken_	    (consumes<pat::TauCollection>(iConfig.getParameter<edm::InputTag>("tausBoostedTau"))),

	metToken_	      	    (consumes<pat::METCollection>(iConfig.getParameter<edm::InputTag>("mets"))),
	metpuppiToken_	      	    (consumes<pat::METCollection>(iConfig.getParameter<edm::InputTag>("mets_puppi"))),
	metmvaToken_	      	    (consumes<pat::METCollection>(iConfig.getParameter<edm::InputTag>("mets_mva"))),
	//metSigToken_	      	    (consumes<double>(edm::InputTag("METSignificance","METSignificance"))),
	//metCovToken_	      	    (consumes<math::Error<2>::type>(edm::InputTag("METSignificance","METCovariance"))),

	jetForMetCorrToken_   	    (consumes<pat::JetCollection>(iConfig.getParameter<edm::InputTag>("jetsForMetCorr"))),

	triggerToken_	      	    (consumes<edm::TriggerResults>(iConfig.getParameter<edm::InputTag>("HLT"))),
	triggerObjects_	      	    (consumes<pat::TriggerObjectStandAloneCollection>(iConfig.getParameter<edm::InputTag>("triggerobjects"))),
	triggerPrescales_     	    (consumes<pat::PackedTriggerPrescales>(iConfig.getParameter<edm::InputTag>("triggerprescales"))),
        //noiseFilterToken_     	    (consumes<edm::TriggerResults>(iConfig.getParameter<edm::InputTag>("noiseFilter"))),
        //HBHENoiseFilterLooseResultToken_(consumes<bool>(iConfig.getParameter<edm::InputTag>("noiseFilterSelection_HBHENoiseFilterLoose"))),
        //HBHENoiseFilterTightResultToken_(consumes<bool>(iConfig.getParameter<edm::InputTag>("noiseFilterSelection_HBHENoiseFilterTight"))),
	//HBHENoiseIsoFilterResultToken_(consumes<bool>(iConfig.getParameter<edm::InputTag>("noiseFilterSelection_HBHENoiseIsoFilter"))),
	 //ecalBadCalibFilterUpdateToken_(consumes< bool >(iConfig.getParameter<edm::InputTag>("noiseFilterSelection_ecalBadCalibReducedMINIAODFilter"))),
   pdtToken_(esConsumes<ParticleDataTable, edm::DefaultRecord>())

{


  nevents = 0;
  nevents_all = 0;

  /*=======================================================================================*/
  edm::Service<TFileService> fs;
  TTree* tree = fs->make<TTree>( "tree", "tree" );
 
  //std::map< std::string, bool > runFlags;
  runStrings["sample"] = iConfig.getParameter<std::string>("sample");
  runFlags["useDNN"] = iConfig.getParameter<bool>("useDNN");
  runFlags["doGenParticles"] = iConfig.getParameter<bool>("doGenParticles");
  runFlags["doGenEvent"] = iConfig.getParameter<bool>("doGenEvent");
  runFlags["doPileUp"] = iConfig.getParameter<bool>("doPileUp");
  runFlags["doVertices"] = iConfig.getParameter<bool>("doVertices");
  runFlags["doMissingEt"] = iConfig.getParameter<bool>("doMissingEt");
  runFlags["doCutFlow"] = iConfig.getParameter<bool>("doCutFlow");
  runFlags["doGenHist"] = iConfig.getParameter<bool>("doGenHist");
  runFlags["wrongSign"] = iConfig.getParameter<bool>("wrongSign"); 
  runFlags["useGenDstar"] = iConfig.getParameter<bool>("useGenDstar"); 
  runValues["dzcut"] = iConfig.getParameter<double>("dzcut");
  runValues["fsigcut"] = iConfig.getParameter<double>("fsigcut");
  runValues["vprobcut"] = iConfig.getParameter<double>("vprobcut");
  runValues["fsigThresTau"] = iConfig.getParameter<double>("fsigcuttau"); 
  runValues["vprobThresTau"] = iConfig.getParameter<double>("vprobcuttau"); 
  runValues["dnncut"] = iConfig.getParameter<double>("dnncut");
  runValues["tauCharge"] = iConfig.getParameter<unsigned int>("tau_charge");
  runValues["verbosity"] = iConfig.getParameter<unsigned int>("verbosity"); 
  runValues["D0MW"] = iConfig.getParameter<double>("D0MassWindow");
  runValues["DstarMW"] = iConfig.getParameter<double>("DstarMassWindow"); 

  runStrings["dnnfile"] = iConfig.getParameter<std::string>("dnnfile");  
  runFlags["runOnMC"] = (runStrings["sample"] != "data"); 

  effs = fs->make<TTree>("EffCalc", "EffCalc"); 


  std::cout << "Ntuplizer: dnn file: " << runStrings["dnnfile"] << std::endl;
  std::cout << "Ntuplizer: (dzcut, fsigcut, vprobcut, dnn cut, tau_charge) = " << runValues["dzcut"] << " " << runValues["fsigcut"] << " " << runValues["vprobcut"] << " " << runValues["dnncut"] << " " << runValues["tau_charge"] << std::endl;
  

  std::string jecpath = iConfig.getParameter<std::string>("jecpath");
  jecpath = "EXOVVNtuplizerRunII/Ntuplizer/data/" + jecpath;
  std::cout << "jecpath  "<< jecpath  <<std::endl;
 
  nBranches_ = new NtupleBranches( runFlags, tree );
  
  /*=======================================================================================*/
  /* Histogram buildinng, definition in NtupleBrances */
  /* Histogram for cutflow */

  nBranches_->cutflow_perevt = fs->make<TH1F>("cutflow_perevt", "Per Event Ntuplizer Cutflow", 10, 0, 10);

  nBranches_->cutflow = new CutFlow("cutflow", "Cut flow generated with CutFlowMonitor", fs->getBareDirectory()); 

  nBranches_->D0cutflow = new CutFlow("D0cutflow", "Cut flow for D0 reconstruction", fs->getBareDirectory()); 

  nBranches_->Dstarcutflow = new CutFlow("Dstarcutflow", "Cut flow for Dstar reconstruction", fs->getBareDirectory()); 

  nBranches_->GenMatchCutflow = new CutFlow("GenMatchCutflow", "Cut flow for genmatching", fs->getBareDirectory(), true); 

  nBranches_->D0cutflowGenmatch = new CutFlow("D0cutflowGenmatch", "Cut flow for D0 genmatching", fs->getBareDirectory(), true); 

  nBranches_->vertexFitStats = new CutFlow("vertexFitStats", "Statistics for the Dstar vertex fit", fs->getBareDirectory()); 

  nBranches_->Taucutflow = new CutFlow("Taucutflow", "Cut flow for tau reconstruction", fs->getBareDirectory(), true); 

  nBranches_->numMatchTau = new CutFlow("numMatchTau", "Number of gen matches for tau pions", fs->getBareDirectory()); 

  nBranches_->genMatchDetails = new CutFlow("genMatchDetails", "Genmatching in details", fs->getBareDirectory()); 

  nBranches_->TaucutflowNew = new CutFlow("TaucutflowNew", "Cut flow for tau reconstruction", fs->getBareDirectory(), true); 

  nBranches_->mcContainsSignal = fs->make<TH1F>("mcContainsSignal", "MC sample contains signal", 3, -0.5, 2.5); 

  nBranches_->dzDistribution = fs->make<TH1F>("dzDistribution", "dz of track without preselection", 1000, -1., 1.); 

  nBranches_->histoDstarVProb = fs->make<TH1F>("histoDstarVProb", "Dstar vtx prob", 100, -0.1, 1.1); 

  nBranches_->histoDstarFlsig = fs->make<TH1F>("histoDstarFlsig", "Dstar flight significance", 100, -0.1, 1.1); 

  nBranches_->dzDistributionSlowPi = fs->make<TH1F>("dzDistributionSlowPi", "dz of slow pion without preselection", 100, -1., 1.); 

  nBranches_->histoD0Flsig = fs->make<TH1F>("histoD0Flsig", "D0 flight significance",  100, -0.1, 1.1); 

  nBranches_->histDstarVtxPisPt = fs->make<TH1F>("histDstarVtxPisPt", "pis pT for Dstar vtx fit",  100, -0.1, 10.); 

  nBranches_->histDstarVtxPisEta = fs->make<TH1F>("histDstarVtxPisEta", "pis eta for Dstar vtx fit",  100, -3.5, 3.5); 

  nBranches_->histDstarVtxPisPhi = fs->make<TH1F>("histDstarVtxPisPhi", "pis phi for Dstar vtx fit",  100, -3.5, 3.5); 

  nBranches_->histDstarVtxPisDz = fs->make<TH1F>("histDstarVtxPisDz", "pis dz for Dstar vtx fit",  100, -0.4, 0.4); 

  nBranches_->histDstarVtxDstarFl = fs->make<TH1F>("histDstarVtxDstarFl", "Dstar flight length for Dstar vtx fit",  100, -0.1, 5.); 

  nBranches_->histDstarVtxKaonPt = fs->make<TH1F>("histDstarVtxKaonPt", "K pT for Dstar vtx fit",  100, -0.1, 10.); 

  nBranches_->histDstarVtxKaonEta = fs->make<TH1F>("histDstarVtxKaonEta", "K eta for Dstar vtx fit",  100, -3.5, 3.5); 

  nBranches_->histDstarVtxKaonPhi = fs->make<TH1F>("histDstarVtxKaonPhi", "K phi for Dstar vtx fit",  100, -3.5, 3.5); 

  nBranches_->histDstarVtxKaonDz = fs->make<TH1F>("histDstarVtxKaonDz", "K dz for Dstar vtx fit",  100, -0.4, 0.4); 

  nBranches_->histDstarVtxD0Fl = fs->make<TH1F>("histDstarVtxD0Fl", "D0 flight length for Dstar vtx fit",  100, -0.1, 5.); 

  nBranches_->histDstarVtxPionPt = fs->make<TH1F>("histDstarVtxPionPt", "pi pT for Dstar vtx fit",  100, -0.1, 10.); 

  nBranches_->histDstarVtxPionEta = fs->make<TH1F>("histDstarVtxPionEta", "pi eta for Dstar vtx fit",  100, -3.5, 3.5); 

  nBranches_->histDstarVtxPionPhi = fs->make<TH1F>("histDstarVtxPionPhi", "pi phi for Dstar vtx fit",  100, -3.5, 3.5); 

  nBranches_->histDstarVtxPionDz = fs->make<TH1F>("histDstarVtxPionDz", "pi dz for Dstar vtx fit",  100, -0.4, 0.4); 

  nBranches_->hammer_width = fs->make<TH1F>("hammer_width", "Hammer width", 24, 0, 24);  

  nBranches_->numgen = fs->make<TH1I>("numgen", "Number of gen events", 12, -1, 11); 

  nBranches_->numMatchPerPF = fs->make<TH1I>("numMatchPerPF", "Number of gen matched per pf", 6, -1, 5); 

  nBranches_->genmatchingCheck = fs->make<TH1I>("genmatchingCheck", "Check for correct genmatching", 4, -1, 2); 

  nBranches_->DNNResponseMatch = fs->make<TH1F>("DNNResponseMatch", "DNN response on matched tracks", 200, -1.1, 1.1);

  nBranches_->DNNResponseBackground = fs->make<TH1F>("DNNResponseBackground", "DNN response on background tracks", 200, -1.1, 1.1);  

  nBranches_->muVertexIdx = fs->make<TH1I>("muVertexIdx", "Index of mu vertex in vertex collection", 22, -1, 21); 

  nBranches_->genVertexIdx = fs->make<TH1I>("genVertexIdx", "Index of gen vertex in vertex collection", 22, -1, 21); 
  
  /* Histogram for genParticles */ 
  if (runFlags["doGenHist"]){
      nBranches_->genParticle_Bdau_X_id=fs->make<TH1F>("genParticle_Bdau_X_id", "Identity of X in B->J/#psi+X;id;Events;", 18, 0, 18);
      nBranches_->genParticle_Bdau_X_pt =fs->make<TH1F>("genParticle_Bdau_X_pt", "p_{T} of X in B->J/#psi+X;pt[GeV];Events;", 100, 0, 20);
      nBranches_->genParticle_Bdau_X_eta =fs->make<TH1F>("genParticle_Bdau_X_eta", "#eta of X in B->J/#psi+X", 48, -2.4, 2.4);
      nBranches_->genParticle_Bdau_X_phi =fs->make<TH1F>("genParticle_Bdau_X_phi", "#phi of X in B->J/#psi+X", 64, -3.2, 3.2);
      nBranches_->genParticle_Bdau_X_mass =fs->make<TH1F>("genParticle_Bdau_X_mass", "#phi of X in B->J/#psi+X", 64, -3.2, 3.2);
      nBranches_->genParticle_Bdau_mu1_pt =fs->make<TH1F>("genParticle_Bdau_mu1_pt", "p_{T} of #mu_{J/#psi,1} in B->J/#psi+X;pt[GeV];Events;", 50, 0, 10);
      nBranches_->genParticle_Bdau_mu1_eta =fs->make<TH1F>("genParticle_Bdau_mu1_eta", "#eta of #mu_{J/#psi,1} in B->J/#psi+X", 48, -2.4, 2.4);
      nBranches_->genParticle_Bdau_mu1_phi =fs->make<TH1F>("genParticle_Bdau_mu1_phi", "#phi of #mu_{J/#psi,1} in B->J/#psi+X", 64, -3.2, 3.2);
      nBranches_->genParticle_Bdau_mu2_pt =fs->make<TH1F>("genParticle_Bdau_mu2_pt", "p_{T} of #mu_{J/#psi,2} in B->J/#psi+X;pt[GeV];Events;", 50, 0, 10);
      nBranches_->genParticle_Bdau_mu2_eta =fs->make<TH1F>("genParticle_Bdau_mu2_eta", "#eta of #mu_{J/#psi,2} in B->J/#psi+X", 48, -2.4, 2.4);
      nBranches_->genParticle_Bdau_mu2_phi =fs->make<TH1F>("genParticle_Bdau_mu2_phi", "#phi of #mu_{J/#psi,2} in B->J/#psi+X", 64, -3.2, 3.2);
      nBranches_->genParticle_Bdau_Jpsi_pt =fs->make<TH1F>("genParticle_Bdau_Jpsi_pt", "p_{T} of J/#psi in B->J/#psi+X;pt[GeV];Events;", 100, 0, 20);
      nBranches_->genParticle_Bdau_Jpsi_eta =fs->make<TH1F>("genParticle_Bdau_Jpsi_eta", "#eta of J/#psi in B->J/#psi+X", 48, -2.4, 2.4);
      nBranches_->genParticle_Bdau_Jpsi_phi =fs->make<TH1F>("genParticle_Bdau_Jpsi_phi", "#phi of J/#psi in B->J/#psi+X", 64, -3.2, 3.2);
      nBranches_->genParticle_Bdau_Jpsi_mass =fs->make<TH1F>("genParticle_Bdau_Jpsi_mass", "mass of J/#psi in B->J/#psi+X", 100, 0, 20);
      nBranches_->genParticle_Bvis_pt =fs->make<TH1F>("genParticle_Bvis_pt", "Visible p_{T} of B in B->J/#psi+X;pt[GeV];Events;", 100, 0, 20);
      nBranches_->genParticle_Bvis_eta =fs->make<TH1F>("genParticle_Bvis_eta", "Visible #eta of B in B->J/#psi+X", 48, -2.4, 2.4);
      nBranches_->genParticle_Bvis_phi =fs->make<TH1F>("genParticle_Bvis_phi", "Visible #phi of B in B->J/#psi+X", 64, -3.2, 3.2);
      nBranches_->genParticle_Bvis_mass =fs->make<TH1F>("genParticle_Bvis_mass", "Visible mass of B in B->J/#psi+X", 100, 0, 20);
  } 
  //  if (runFlags["doGenHist"]) {
  nBranches_-> LabelHistograms( runFlags );
      //  }

  /*=======================================================================================*/


 
  /*=======================================================================================*/
  if (runFlags["doMissingEt"]) {
    std::vector<std::string> corrFormulas;
    corrFormulas.push_back(iConfig.getParameter<std::string>("corrMetPx"));
    corrFormulas.push_back(iConfig.getParameter<std::string>("corrMetPy"));

    std::vector<std::string> jecAK4Labels;
    std::vector<std::string> tmpVec = iConfig.getParameter<std::vector<std::string> >("jecAK4forMetCorr");
    std::string tmpString = "";
    for( unsigned int v = 0; v < tmpVec.size(); ++v ){
       tmpString = jecpath + tmpVec[v];
       std::cout << " tmpString "<< tmpString <<std::endl;
       jecAK4Labels.push_back(edm::FileInPath(tmpString).fullPath());
    }
    
    nTuplizers_["MET"] = std::make_unique<METsNtuplizer>( metToken_          , 
					    metpuppiToken_     , 
					    metmvaToken_     , 
                        jetForMetCorrToken_, 
					    muonToken_         ,
					    rhoToken_	       ,
					    vtxToken_	       ,
					    jecAK4Labels       ,
					    nBranches_         ,
					    runFlags  );
  }
    
  
  /*=======================================================================================*/  
  std::vector<edm::EDGetTokenT<reco::VertexCollection>> vtxTokens;
  vtxTokens.push_back( vtxToken_  );  


  /*=======================================================================================*/  

						      
  if (runFlags["doVertices"]) {
    nTuplizers_["vertices"] = std::make_unique<VerticesNtuplizer>( vtxTokens   , 
						     beamToken_,
                                                     nBranches_  ,
						     runFlags    );
  }



  if (false) {
    std::cout<<"\n\n --->GETTING INSIDE doBsDstarTauNu<---\n\n"<<std::endl;
    nTuplizers_["BsDstarTauNu"] = std::make_unique<B0DstarTauNuNtuplizer>( muonToken_   , 
							 vtxToken_   , 
							 beamToken_ ,
							 packedpfcandidatesToken_,
							 losttrackToken_,
               electronToken_,
							 triggerToken_,
							 triggerObjects_,
							 genparticleToken_,
							 gentauToken_,
               pdtToken_,
							 runFlags,
							 runValues,
							 runStrings,
							 nBranches_ );
  }

  if (true) {
    std::cout<<"\n\n --->GETTING INSIDE doBsDstarTauNu<---\n\n"<<std::endl;
    nTuplizers_["BsDstarTauNu"] = std::make_unique<B0DstarTauNuNtuplizer>( muonToken_   , 
               vtxToken_   , 
               beamToken_ ,
               packedpfcandidatesToken_,
               losttrackToken_,
               electronToken_,
               triggerToken_,
               triggerObjects_,
               genparticleToken_,
               gentauToken_,
               pdtToken_,
               runFlags,
               runValues,
               runStrings,
               nBranches_ );
  }
  

 
  /*=======================================================================================*/    
  if ( runFlags["runOnMC"] ){

     
    if (runFlags["doGenParticles"]) {
      std::vector<edm::EDGetTokenT<reco::GenParticleCollection>> genpTokens;
      genpTokens.push_back( genparticleToken_ );

      nTuplizers_["genParticles"] = std::make_unique<GenParticlesNtuplizer>( genpTokens, nBranches_, runFlags );
    }

    if (runFlags["doPileUp"]) {
      std::vector<edm::EDGetTokenT< std::vector<PileupSummaryInfo> > > puTokens;
      puTokens.push_back( puinfoToken_ );
      nTuplizers_["PU"] = std::make_unique<PileUpNtuplizer>( puTokens, nBranches_, runFlags );
    }

    if (runFlags["doGenEvent"]) {
      std::vector<edm::EDGetTokenT< GenEventInfoProduct > > geneTokens;
      geneTokens.push_back( geneventToken_ );
      std::vector<edm::EDGetTokenT<  LHEEventProduct > > lheTokens;
      lheTokens.push_back( lheEventProductToken_);
      nTuplizers_["genEvent"] = std::make_unique<GenEventNtuplizer>( geneTokens, nBranches_ , lheTokens, runFlags);
    }
  }


  // if (runFlags["doGenHist"] || runFlags["doGenHist"]){
  //     LabelHistogram(nBranches_, runFlags );


  // }
}

///////////////////////////////////////////////////////////////////////////////////
Ntuplizer::~Ntuplizer()
{
	  
  //for( std::unordered_map<std::string, std::uCandidateNtuplizer*>::iterator it = nTuplizers_.begin(); it != nTuplizers_.end(); ++it ){
    //std::cout << "deconstructor: Branches: " << it->first << std::endl;
    //delete it->second;
  //}
   nTuplizers_.clear();

   nBranches_->cutflow->WriteHistogram(); 
   nBranches_->D0cutflow->WriteHistogram(); 
   nBranches_->Dstarcutflow->WriteHistogram(); 
   nBranches_->GenMatchCutflow->WriteHistogram(); 
   nBranches_->D0cutflowGenmatch->WriteHistogram(); 
   nBranches_->vertexFitStats->WriteHistogram(); 
   nBranches_->Taucutflow->WriteHistogram(); 
   nBranches_->numMatchTau->WriteHistogram(); 
   nBranches_->genMatchDetails->WriteHistogram(); 
   nBranches_->TaucutflowNew->WriteHistogram(); 
   
   delete nBranches_;

   // Dumping stats for efficiency calculation 
   effs->Branch("numSelected", &nevents, "numSelected/I"); 
   effs->Branch("numTotal", &nevents_all, "numTotal/I"); 
   effs->Fill(); 
   
   std::cout << "Total number of filled events = " << nevents << "/" << nevents_all << ", eff = " << Float_t(nevents)/Float_t(nevents_all) << std::endl;

}

///////////////////////////////////////////////////////////////////////////////////
void Ntuplizer::analyze(const edm::Event& iEvent, const edm::EventSetup& iSetup){
  
  nBranches_->reset();

  Checkpoint::reset(); 

  edm::Handle<reco::VertexCollection> vertices;
  iEvent.getByToken(vtxToken_, vertices);
  if( vertices->empty() ) return; // skip the event if no PV found
  
  nBranches_->EVENT_event     = iEvent.id().event();
  nBranches_->EVENT_run       = iEvent.id().run();
  nBranches_->EVENT_lumiBlock = iEvent.id().luminosityBlock();  

  //  std::cout<<" ----------------- before the branches loop"<<std::endl; 

  bool isSave = true;
  for( std::unordered_map<std::string,std::unique_ptr<CandidateNtuplizer> >::iterator it = nTuplizers_.begin(); it != nTuplizers_.end(); ++it ){

    isSave = (it->second)->fillBranches( iEvent, iSetup );
    //    std::cout << "Fill Branchines: " << it->first << ", result = " << isSave << std::endl;
    if(!isSave) break;
  }

  //  std::cout << "isSave =  " << isSave << std::endl;
  if(isSave){
    //    std::cout << "-------------- save -----------" << std::endl;
    nBranches_->fillTree();
    nevents++;
  }
  
  nBranches_->reset();    
 
  nevents_all++;
}






///////////////////////////////////////////////////////////////////////////////////
void Ntuplizer::beginJob(){
}

///////////////////////////////////////////////////////////////////////////////////
void Ntuplizer::endJob( ) {
}

///////////////////////////////////////////////////////////////////////////////////
void Ntuplizer::beginRun(edm::Run const&, edm::EventSetup const&){
}


///////////////////////////////////////////////////////////////////////////////////
void Ntuplizer::endRun(edm::Run const&, edm::EventSetup const&){
}

///////////////////////////////////////////////////////////////////////////////////
void Ntuplizer::beginLuminosityBlock(edm::LuminosityBlock const&, edm::EventSetup const&){
}


///////////////////////////////////////////////////////////////////////////////////
void Ntuplizer::endLuminosityBlock(edm::LuminosityBlock const&, edm::EventSetup const&){
}


///////////////////////////////////////////////////////////////////////////////////
void Ntuplizer::fillDescriptions(edm::ConfigurationDescriptions& descriptions) {
  //The following says we do not know what parameters are allowed so do no validation
  // Please change this to state exactly what you do use, even if it is no parameters
  edm::ParameterSetDescription desc;
  desc.setUnknown();
  descriptions.addDefault(desc);
}

//define this as a plug-in
DEFINE_FWK_MODULE(Ntuplizer);
