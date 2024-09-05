#ifndef NtupleBranches_H
#define NtupleBranches_H

#include <DataFormats/PatCandidates/interface/Electron.h>
#include <DataFormats/PatCandidates/interface/Muon.h>
#include <DataFormats/PatCandidates/interface/Tau.h>
#include <DataFormats/MuonReco/interface/Muon.h>
#include "DataFormats/VertexReco/interface/Vertex.h"
#include "DataFormats/EgammaCandidates/interface/GsfElectron.h"
#include "DataFormats/EgammaCandidates/interface/Conversion.h"
#include "DataFormats/RecoCandidate/interface/IsoDeposit.h"
#include <DataFormats/PatCandidates/interface/MET.h>
#include <DataFormats/PatCandidates/interface/Jet.h>
#include <DataFormats/JetReco/interface/Jet.h>
#include "DataFormats/FWLite/interface/Event.h"
#include "DataFormats/Common/interface/Handle.h"
#include "DataFormats/Common/interface/TriggerResults.h"
#include "CondFormats/JetMETObjects/interface/JetCorrectionUncertainty.h"
#include "CondFormats/JetMETObjects/interface/FactorizedJetCorrector.h"
#include "CondFormats/JetMETObjects/interface/JetCorrectorParameters.h"
#include "FWCore/Common/interface/TriggerNames.h"
#include "RecoEgamma/EgammaTools/interface/ConversionTools.h"
#include "RecoEgamma/EgammaTools/interface/ConversionFinder.h"
#include "DataFormats/MuonReco/interface/MuonFwd.h"
#include "DataFormats/MuonReco/interface/MuonCocktails.h"
#include "SimDataFormats/PileupSummaryInfo/interface/PileupSummaryInfo.h"
#include "SimDataFormats/GeneratorProducts/interface/GenEventInfoProduct.h"
#include "FWCore/Framework/interface/Event.h"
#include "TMatrixD.h"
#include "TMatrix.h"
#include "../interface/CutFlowMonitor.h"
//#include "CustomClasses/TauCandidate/interface/TauCandidate.h"
#include "../interface/TauCandidate.h"
#include "../interface/BCandidate.h"

#include "TTree.h"
#include "TLorentzVector.h"

/*here we declare the input and output variables*/

class NtupleBranches {

public:
  NtupleBranches( std::map< std::string, bool >& runFlags, TTree* tree = 0);
  ~NtupleBranches( void );
   
  void branch( std::map< std::string, bool >& runFlags );
  void getEventByLabels( edm::EventBase const & event );
  void reset( void );
  void fillTree( void ){ tree_->Fill(); };
  void LabelHistograms (std::map< std::string, bool >& runFlags );
  //=================================================================================================================== 

  /* output histogram */
  /* Cutflow */
  TH1F* cutflow_perevt ;
  TH1F* hammer_width;
  CutFlow *cutflow; 
  CutFlow *D0cutflow; 
  CutFlow *Dstarcutflow; 
  CutFlow *GenMatchCutflow; 
  CutFlow *D0cutflowGenmatch; 
  CutFlow *Taucutflow; 
  CutFlow *numMatchTau; 
  CutFlow *genMatchDetails; 
  CutFlow *TaucutflowNew; 
  TH1F *mcContainsSignal; 
  TH1F *dzDistribution; 
  TH1F *histoDstarVProb; 
  TH1F *histoDstarFlsig; 
  TH1F *dzDistributionSlowPi; 
  CutFlow *vertexFitStats; 
  TH1F *histoD0Flsig; 
  TH1F *histDstarVtxPisPt; 
  TH1F *histDstarVtxPisEta; 
  TH1F *histDstarVtxPisPhi; 
  TH1F *histDstarVtxPisDz; 
  TH1F *histDstarVtxDstarFl; 
  TH1F *histDstarVtxKaonPt; 
  TH1F *histDstarVtxKaonEta; 
  TH1F *histDstarVtxKaonPhi; 
  TH1F *histDstarVtxKaonDz; 
  TH1F *histDstarVtxD0Fl; 
  TH1F *histDstarVtxPionPt; 
  TH1F *histDstarVtxPionEta; 
  TH1F *histDstarVtxPionPhi; 
  TH1F *histDstarVtxPionDz; 
  TH1I* numgen; 
  TH1I *numMatchPerPF; 
  TH1I *genmatchingCheck; 
  TH1F *DNNResponseMatch;
  TH1F *DNNResponseBackground;
  TH1I *muVertexIdx; 
  TH1I *genVertexIdx; 
  
  /* Histogram for genParticles */
   TH1F* genParticle_Bdau_X_id;
   TH1F* genParticle_Bdau_X_pt; 
   TH1F* genParticle_Bdau_X_eta; 
   TH1F* genParticle_Bdau_X_phi; 
   TH1F* genParticle_Bdau_X_mass; 
   TH1F* genParticle_Bdau_mu1_pt;
   TH1F* genParticle_Bdau_mu1_eta;
   TH1F* genParticle_Bdau_mu1_phi; 
   TH1F* genParticle_Bdau_mu2_pt;
   TH1F* genParticle_Bdau_mu2_eta; 
   TH1F* genParticle_Bdau_mu2_phi; 
   TH1F* genParticle_Bdau_Jpsi_pt; 
   TH1F* genParticle_Bdau_Jpsi_eta; 
   TH1F* genParticle_Bdau_Jpsi_phi; 
   TH1F* genParticle_Bdau_Jpsi_mass;
   TH1F* genParticle_Bvis_pt; 
   TH1F* genParticle_Bvis_eta;
   TH1F* genParticle_Bvis_phi; 
   TH1F* genParticle_Bvis_mass;

  /* output tree variables*/
    
  /** genParticles */
  int                             genParticle_N;
  std::vector<float>              genParticle_pt       ;
//  std::vector<float>              genParticle_px       ;
//  std::vector<float>              genParticle_py       ;
//  std::vector<float>              genParticle_pz       ;
//  std::vector<float>              genParticle_e        ;
  std::vector<float>              genParticle_eta      ;
  std::vector<float>              genParticle_phi      ;
  std::vector<float>              genParticle_mass     ;
  std::vector<int  >              genParticle_pdgId    ;
  std::vector<int  >              genParticle_isPrompt ;
  std::vector<int  >              genParticle_isDirectPromptTauDecayProduct;
  std::vector<int  >              genParticle_fromHardProcessFinalState;
  std::vector<int  >              genParticle_isDirectHardProcessTauDecayProductFinalState;
  std::vector<int  >              genParticle_status   ;
  std::vector<int  >              genParticle_nDau     ;
  std::vector<int  >              genParticle_nMoth    ;
  std::vector<std::vector<int> >  genParticle_mother   ; 
  std::vector<std::vector<float>> genParticle_mother_pt;
  std::vector<std::vector<int> >  genParticle_dau      ;

  /** generator info */
  float                           lheV_pt              ;
  float                           lheHT                ;
  int                             lheNj                ;
  int                             lheNb                ;
  int                             lheNl                ;
  float                           lheV_mass            ;
  float                           genWeight            ;
  float                           genFacWeightUp       ;
  float                           genFacWeightDown     ;
  float                           genRenWeightUp       ;
  float                           genRenWeightDown     ;
  float                           genFacRenWeightUp    ;
  float                           genFacRenWeightDown  ;
  float                           qScale               ;
  float                           PDF_rms              ;
  std::vector<int  >              PDF_id               ;
  std::vector<float>              PDF_x                ;
  std::vector<float>              PDF_xPDF             ;

          
 


  
   
  
  /** HLT trigger decisions */
  std::map<std::string,bool> HLT_isFired;

  /** HLT trigger decisions for Jpsi */
  std::map<std::string,bool> HLT_BPH_isFired;
	 
  /** HLT trigger objects */
  std::vector<float>  		    triggerObject_pt	      ;
  std::vector<float>  		    triggerObject_eta	      ;
  std::vector<float>  		    triggerObject_phi	      ;
  std::vector<float>  		    triggerObject_mass	      ;
  std::vector<std::string>  		    triggerObject_lastname    ;
  std::vector< std::vector<float> > triggerObject_filterIDs   ; // as defined in http://cmslxr.fnal.gov/lxr/source/DataFormats/HLTReco/interface/TriggerTypeDefs.h
  //  std::vector< std::vector<std::string> > triggerObject_filterLabels;
  std::map<std::string, std::vector<std::string> > triggerObject_filterLabels;
  std::vector< std::vector<int> >   triggerObject_firedTrigger; // as defined in plugins/TriggersNtuplizer.cc


  /** HLT filter decisions */
  bool passFilter_HBHE_;
  bool passFilter_HBHELoose_;
  bool passFilter_HBHETight_;
  bool passFilter_HBHEIso_;
  bool passFilter_CSCHalo_;
  bool passFilter_CSCTightHalo2015_;
  bool passFilter_HCALlaser_;
  bool passFilter_ECALDeadCell_;
  bool passFilter_GoodVtx_;
  bool passFilter_TrkFailure_;
  bool passFilter_EEBadSc_;
  bool passFilter_ECALlaser_;
  bool passFilter_TrkPOG_;
  bool passFilter_TrkPOG_manystrip_;
  bool passFilter_TrkPOG_toomanystrip_;
  bool passFilter_TrkPOG_logError_;
  bool passFilter_METFilters_;
  bool passFilter_CSCTightHaloTrkMuUnvetoFilter_   ;
  bool passFilter_globalTightHalo2016_             ;
  bool passFilter_globalSuperTightHalo2016_             ;
  bool passFilter_HcalStripHalo_                   ;
  bool passFilter_chargedHadronTrackResolution_    ;
  bool passFilter_muonBadTrack_                    ;
  bool flag_badMuons_;
  bool flag_duplicateMuons_;
  bool flag_nobadMuons_;
  bool passFilter_ecalBadCalib_;

  /** MET */
  /** energy density */
  float                             rho;
 
  std::vector<float>                METraw_et		      ;	 
  std::vector<float>                METraw_phi		      ;
  std::vector<float>  	            METraw_sumEt	      ;
  std::vector<float>  	      	    MET_corrPx  	      ;
  std::vector<float>  	            MET_corrPy  	      ;
  std::vector<float>  	      	    MET_et		      ;
  std::vector<float>  	      	    MET_phi		      ;
  std::vector<float>  	      	    MET_puppi_et		      ;
  std::vector<float>  	      	    MET_puppi_phi	      ;
  std::vector<float>  	      	    MET_mva_et		      ;
  std::vector<float>  	      	    MET_mva_phi	              ;
  std::vector<float>  	      	    MET_sumEt		      ;
  std::vector<float>  	      	    MET_T1Uncertainty	      ;
  
  std::vector<float>  	      	    MET_JetEnUp	      ;
  std::vector<float>  	      	    MET_JetEnDown	      ;
  std::vector<float>  	      	    MET_JetResUp	      ;
  std::vector<float>  	      	    MET_JetResDown	      ;
  std::vector<float>  	      	    MET_UnclusteredEnUp	      ;
  std::vector<float>  	      	    MET_UnclusteredEnDown	      ;
  

  /** MET SVift*/
  std::vector<float>                MET_significance	      ;	 
  std::vector<float>                MET_cov00	      ;	 
  std::vector<float>                MET_cov10	      ;	 
  std::vector<float>                MET_cov11	      ;	 
  std::vector<float>                MET_mva_cov00	      ;	 
  std::vector<float>                MET_mva_cov10	      ;	 
  std::vector<float>                MET_mva_cov11	      ;	 
  std::vector< std::vector<float> > MET_mva_recoil_pt;
  std::vector< std::vector<float> > MET_mva_recoil_eta;
  std::vector< std::vector<float> > MET_mva_recoil_phi;
  std::vector< std::vector<int> >   MET_mva_recoil_pdgId;
  std::vector<int>  	            MET_Nmva;

  /*------------------------EVENT infos-------------------------*/    
  int                               EVENT_event            ;
  int                               EVENT_run              ;
  int                               EVENT_lumiBlock        ;
  /*-------------------------JPSI VARIABLES---------------------*/
  std::vector<int  >                IsBsDstarTauNu   ;


  std::vector<float>       BsTauTauFH_mr_tau_pi1_pt;
  std::vector<float>       BsTauTauFH_mr_tau_pi1_eta;
  std::vector<float>       BsTauTauFH_mr_tau_pi1_phi;
  std::vector<float>       BsTauTauFH_mr_tau_pi1_mass;
  std::vector<float>       BsTauTauFH_mr_tau_pi2_pt;
  std::vector<float>       BsTauTauFH_mr_tau_pi2_eta;
  std::vector<float>       BsTauTauFH_mr_tau_pi2_phi;
  std::vector<float>       BsTauTauFH_mr_tau_pi2_mass;
  std::vector<float>       BsTauTauFH_mr_tau_pi3_pt;
  std::vector<float>       BsTauTauFH_mr_tau_pi3_eta;
  std::vector<float>       BsTauTauFH_mr_tau_pi3_phi;
  std::vector<float>       BsTauTauFH_mr_tau_pi3_mass;
  std::vector<float>       BsTauTauFH_mr_tau_genpt;
  std::vector<float>       BsTauTauFH_mr_tau_geneta;
  std::vector<float>       BsTauTauFH_mr_tau_genphi;
  std::vector<float>       BsTauTauFH_mr_tau_genmass;
  std::vector<float>       BsTauTauFH_mr_tau_genpt_bd;
  std::vector<float>       BsTauTauFH_mr_tau_geneta_bd;
  std::vector<float>       BsTauTauFH_mr_tau_genphi_bd;
  std::vector<float>       BsTauTauFH_mr_tau_genmass_bd;



  std::vector<int  >                BsDstarTauNu_nCandidates ;

  std::vector<float>                BsDstarTauNu_mu1_pt      ;
  std::vector<float>                BsDstarTauNu_mu1_eta     ;
  std::vector<float>                BsDstarTauNu_mu1_phi     ;
  std::vector<float>                BsDstarTauNu_mu1_mass     ;
  std::vector<float>                BsDstarTauNu_mu1_unfit_pt      ;
  std::vector<float>                BsDstarTauNu_mu1_unfit_eta     ;
  std::vector<float>                BsDstarTauNu_mu1_unfit_phi     ;
  std::vector<float>                BsDstarTauNu_mu1_unfit_mass     ;
  std::vector<int  >                BsDstarTauNu_mu1_q      ;   
  std::vector<int  >                BsDstarTauNu_mu1_isLoose   ;
  std::vector<int  >                BsDstarTauNu_mu1_isTight   ;
  std::vector<int  >                BsDstarTauNu_mu1_isPF      ;
  std::vector<int  >                BsDstarTauNu_mu1_isGlobal  ;
  std::vector<int  >                BsDstarTauNu_mu1_isTracker ;
  std::vector<int  >                BsDstarTauNu_mu1_isSoft    ;
  std::vector<float>                BsDstarTauNu_mu1_vx       ;
  std::vector<float>                BsDstarTauNu_mu1_vy       ;
  std::vector<float>                BsDstarTauNu_mu1_vz       ;
  std::vector<float>                BsDstarTauNu_mu1_iso       ;
  std::vector<float>                BsDstarTauNu_mu1_dbiso       ;

  int nPi0; 
  std::vector<float> track_doca; 
  std::vector<float> track_docaerror; 
  std::vector<float> track_docasigma; 
  std::vector<float> track_dR_Dstar; 
  std::vector<float> track_doca2D; 
  std::vector<float> track_doca2Derror; 
  std::vector<float> track_doca2Dsigma; 
  std::vector<float> track_PV_doca; 
  std::vector<float> track_PV_docaerror; 
  std::vector<float> track_PV_docasigma; 
  std::vector<float> track_PV_doca2D; 
  std::vector<float> track_PV_doca2Derror; 
  std::vector<float> track_PV_doca2Dsigma; 
  std::vector<float> track_charge; 
  std::vector<float> track_mass; 
  std::vector<float> track_pvAssociationQuality; 
  std::vector<float> track_pt, track_eta, track_phi; 
  std::vector<float> track_isAssociatedToPV, track_dzToPV; 
  std::vector<float> track_dzToClosestVertex; 
  std::vector<float> track_chi2; 
  std::vector<int> track_ndof; 
  std::vector<float> track_qoverp; 
  std::vector<float> track_lambda; 
  std::vector<float> track_phi_orig; 
  std::vector<float> track_theta; 
  std::vector<float> track_beta; 
  std::vector<float> track_dxy; 
  std::vector<float> track_dsz; 

  std::vector<float> track_cov_00;
  std::vector<float> track_cov_01;
  std::vector<float> track_cov_02;
  std::vector<float> track_cov_03;
  std::vector<float> track_cov_04;
  std::vector<float> track_cov_11;
  std::vector<float> track_cov_12;
  std::vector<float> track_cov_13;
  std::vector<float> track_cov_14;
  std::vector<float> track_cov_22;
  std::vector<float> track_cov_23;
  std::vector<float> track_cov_24;
  std::vector<float> track_cov_33;
  std::vector<float> track_cov_34;
  std::vector<float> track_cov_44;


  std::vector<float> track_vx; 
  std::vector<float> track_vy; 
  std::vector<float> track_vz; 
  std::vector<float> track_px; 
  std::vector<float> track_py; 
  std::vector<float> track_pz; 
  std::vector<float> track_dz;
  std::vector<float> track_genmatched_chi2; 
  std::vector<int> track_genmatched_ndof; 
  std::vector<float> track_genmatched_qoverp; 
  std::vector<float> track_genmatched_lambda; 
  std::vector<float> track_genmatched_phi_orig; 
  std::vector<float> track_genmatched_theta; 
  std::vector<float> track_genmatched_beta; 
  std::vector<float> track_genmatched_dxy; 
  std::vector<float> track_genmatched_dsz; 
  std::vector<float> track_genmatched_vx; 
  std::vector<float> track_genmatched_vy; 
  std::vector<float> track_genmatched_vz; 
  std::vector<float> track_genmatched_px; 
  std::vector<float> track_genmatched_py; 
  std::vector<float> track_genmatched_pz; 
  std::vector<float> track_genmatched_dz; 
  std::vector<float> track_genmatched_doca; 
  std::vector<float> track_genmatched_docaerror; 
  std::vector<float> track_genmatched_docasigma; 
  std::vector<float> track_genmatched_dR_Dstar; 
  std::vector<float> track_genmatched_doca2D; 
  std::vector<float> track_genmatched_doca2Derror; 
  std::vector<float> track_genmatched_doca2Dsigma; 
  std::vector<float> track_genmatched_pvAssociationQuality; 
  std::vector<float> track_genmatched_charge; 
  std::vector<float> track_genmatched_pt, track_genmatched_eta, track_genmatched_phi; 
  std::vector<float> track_genmatched_isAssociatedToPV, track_genmatched_dzToPV; 
  std::vector<int> track_isgenmatched; 
  std::vector<float> gen_pi_eta; 

  std::vector<std::vector<float> > vertex_x; 
  std::vector<std::vector<float> > vertex_y; 
  std::vector<std::vector<float> > vertex_z; 
  std::vector<std::vector<float> > vertex_prob; 
  std::vector<std::vector<float> > vertex_chi2; 

  #include "D0variables.gcf"
  #include "Dstarvariables.gcf"
  #include "tauvariables.gcf"
  #include "Bvariables.gcf"

  Int_t numGeneratedSignal; 
  Int_t DstarGenmatchedPtRank; 
  Int_t D0GenmatchedPtRank; 
  Int_t TauGenmatchedPtRank; 
  Int_t track_pre_multiplicity; 
  Int_t track_multiplicity; 
  std::string genstring; 

  std::vector<float> pfPi_dnn; 
  std::vector<float> pfPi_dnn_1prong; 
  std::vector<float> pfPi_dnn_otherB; 
  std::vector<float> pfPi_dnn_pu; 



  std::vector<float>                BsDstarTauNu_PV_vx       ;
  std::vector<float>                BsDstarTauNu_PV_vy       ;
  std::vector<float>                BsDstarTauNu_PV_vz       ;

  std::vector<float>                BsDstarTauNu_bbPV_vx       ;
  std::vector<float>                BsDstarTauNu_bbPV_vy       ;
  std::vector<float>                BsDstarTauNu_bbPV_vz       ;

  std::vector<float>                BsDstarTauNu_bbPV_refit_vx       ;
  std::vector<float>                BsDstarTauNu_bbPV_refit_vy       ;
  std::vector<float>                BsDstarTauNu_bbPV_refit_vz       ;

  std::vector<float> gen_q2; 
  std::vector<float> gen_mm2; 
  std::vector<float> gen_ptmiss; 
  std::vector<float> gen_ptB; 

  std::vector<float>                BsDstarTauNu_k_charge;
  std::vector<float>                BsDstarTauNu_pi_charge;
  std::vector<float>                BsDstarTauNu_spi_charge;

  std::vector<float> BsDstarTauNu_gen_K_pt; 
  std::vector<float> BsDstarTauNu_gen_K_eta; 
  std::vector<float> BsDstarTauNu_gen_K_phi; 
  std::vector<float> BsDstarTauNu_gen_pi_pt; 
  std::vector<float> BsDstarTauNu_gen_pi_eta; 
  std::vector<float> BsDstarTauNu_gen_pi_phi; 
  std::vector<float> BsDstarTauNu_gen_pis_pt; 
  std::vector<float> BsDstarTauNu_gen_pis_eta; 
  std::vector<float> BsDstarTauNu_gen_pis_phi; 

  //std::vector<float> v_D0_mu_alpha; 
  //std::vector<int> v_D0_match; 

  std::vector<float>                BsDstarTauNu_genPV_vx       ;
  std::vector<float>                BsDstarTauNu_genPV_vy       ;
  std::vector<float>                BsDstarTauNu_genPV_vz       ;

  std::vector<int  >                BsDstarTauNu_ngenmuons      ;
  std::vector<bool  >                BsDstarTauNu_isgen3;
  std::vector<bool  >                BsDstarTauNu_isgen3matched;
  std::vector<int> BsDstarTauNu_nch;
  std::vector<int> BsDstarTauNu_nch_after_dnn;
  std::vector<int> BsDstarTauNu_nch_before_dnn;
  std::vector<int> BsDstarTauNu_nch_qr;
  std::vector<int> BsDstarTauNu_ngentau3;
  std::vector<int> BsDstarTauNu_ngentau;
  std::vector<float> BsDstarTauNu_gentaupt;
  std::vector<int> BsDstarTauNu_gentaudm;





  //////////////////////////




  /** HLT trigger objects */
  /* std::vector<float>  		    triggerObject_pt	      ; */
  /* std::vector<float>  		    triggerObject_eta	      ; */
  /* std::vector<float>  		    triggerObject_phi	      ; */
  /* std::vector<float>  		    triggerObject_mass	      ; */
  /* std::vector<std::string>  		    triggerObject_lastname    ; */
  /* std::vector< std::vector<float> > triggerObject_filterIDs   ; // as defined in http://cmslxr.fnal.gov/lxr/source/DataFormats/HLTReco/interface/TriggerTypeDefs.h */
  /* //  std::vector< std::vector<std::string> > triggerObject_filterLabels; */
  /* std::map<std::string, std::vector<std::string> > triggerObject_filterLabels; */
  /* std::vector< std::vector<int> >   triggerObject_firedTrigger; // as defined in plugins/TriggersNtuplizer.cc */


  /*--------------------------PV infos--------------------------*/
  int                               PV_N		     ;
  bool                              PV_filter		 ;
  std::vector<float>                PV_chi2          ;
  std::vector<float>                PV_ndof          ;
  std::vector<float>                PV_rho           ;
  std::vector<float>                PV_z             ;
  std::vector<float>                BeamSpot_x0;
  std::vector<float>                BeamSpot_y0;
  std::vector<float>                BeamSpot_z0;
  /*--------------------------PU infos--------------------------*/  			       
  std::vector<float  >                nPuVtxTrue             ;// the *true* mean number of the poisson distribution for this event from which the number of interactions each bunch crossing has been sampled // In MC it can be float 
  std::vector<int  >                nPuVtx                 ;// the number of pileup interactions that have been added to the event in the current bunch crossing
  std::vector<int  >                bX                     ;// to which bunch crossing do these interaction belong?  
  
private:
  TTree* tree_;

};

#endif // NtupleBranches_H
