#include "../interface/NtupleBranches.h"

//===================================================================================================================        
NtupleBranches::NtupleBranches( std::map< std::string, bool >& runFlags, TTree* tree )
   : tree_( tree )
{
   branch( runFlags );
}

//===================================================================================================================
NtupleBranches::~NtupleBranches( void )
{
}

//===================================================================================================================      
void NtupleBranches::branch( std::map< std::string, bool >& runFlags ){


    if ( runFlags["runOnMC"] ){
    if ( runFlags["doGenParticles"] ){
      /** genParticles */
      tree_->Branch( "genParticle_N"	     , &genParticle_N	       );
      tree_->Branch( "genParticle_pt"	     , &genParticle_pt	       ); 
//      tree_->Branch( "genParticle_px"	     , &genParticle_px	       ); 
//      tree_->Branch( "genParticle_py"	     , &genParticle_py	       ); 
//      tree_->Branch( "genParticle_pz"	     , &genParticle_pz	       ); 
//      tree_->Branch( "genParticle_e" 	     , &genParticle_e	       ); 
      tree_->Branch( "genParticle_eta"	     , &genParticle_eta        ); 
      tree_->Branch( "genParticle_phi"	     , &genParticle_phi        ); 
      tree_->Branch( "genParticle_mass"	     , &genParticle_mass       ); 
      tree_->Branch( "genParticle_pdgId"     , &genParticle_pdgId      );
      tree_->Branch( "genParticle_status"    , &genParticle_status     );
      tree_->Branch( "genParticle_isPrompt"  , &genParticle_isPrompt   );
      tree_->Branch( "genParticle_isDirectPromptTauDecayProduct"  , &genParticle_isDirectPromptTauDecayProduct);
      tree_->Branch( "genParticle_isDirectHardProcessTauDecayProductFinalState"  , &genParticle_isDirectHardProcessTauDecayProductFinalState);
      tree_->Branch( "genParticle_fromHardProcessFinalState"  , &genParticle_fromHardProcessFinalState   );
      tree_->Branch( "genParticle_mother"    , &genParticle_mother     );
      tree_->Branch( "genParticle_mother_pt" , &genParticle_mother_pt  );
      tree_->Branch( "genParticle_nMoth"     , &genParticle_nMoth      );
      tree_->Branch( "genParticle_nDau"	     , &genParticle_nDau       ); 
      tree_->Branch( "genParticle_dau"	     , &genParticle_dau        );
    
      
 
    } //doGenParticles
    
    if ( runFlags["doGenEvent"] ){
      /** generator info */
      tree_->Branch( "lheV_pt"	             , &lheV_pt                ); 
      tree_->Branch( "lheHT"	             , &lheHT                  ); 
      tree_->Branch( "lheNj"	             , &lheNj                  );
      tree_->Branch( "lheNb"	             , &lheNb                  );
      tree_->Branch( "lheNl"	             , &lheNl                  );
      tree_->Branch( "lheV_mass"           , &lheV_mass              ); 
      tree_->Branch( "genWeight"	         , &genWeight              );
      tree_->Branch( "genFacWeightUp"	     , &genFacWeightUp         );
      tree_->Branch( "genFacWeightDown"	   , &genFacWeightDown       );
      tree_->Branch( "genRenWeightUp"	     , &genRenWeightUp         );
      tree_->Branch( "genRenWeightDown"	   , &genRenWeightDown       );
      tree_->Branch( "genFacRenWeightUp"	 , &genFacRenWeightUp      );
      tree_->Branch( "genFacRenWeightDown" , &genFacRenWeightDown    );
      tree_->Branch( "qScale"	             , &qScale                 );
      tree_->Branch( "PDF_rms"	           , &PDF_rms                );
      tree_->Branch( "PDF_x"	             , &PDF_x                  );
      tree_->Branch( "PDF_xPDF"	           , &PDF_xPDF               );
      tree_->Branch( "PDF_id"	             , &PDF_id                 );

    } //doGenEvent
  } //runOnMC
  
  
  if (runFlags["doTriggerDecisions"]) {
    /** HLT trigger decisions */
    tree_->Branch("HLT_isFired", &HLT_isFired );
  }

  
  if (runFlags["doTriggerObjects"]) {
    /** HLT trigger objects */
    tree_->Branch("triggerObject_pt"		, &triggerObject_pt		);
    tree_->Branch("triggerObject_eta"		, &triggerObject_eta		);
    tree_->Branch("triggerObject_phi"		, &triggerObject_phi	        );
    tree_->Branch("triggerObject_mass"		, &triggerObject_mass	        );
    tree_->Branch("triggerObject_lastname"	, &triggerObject_lastname	);
    tree_->Branch("triggerObject_filterLabels"	, &triggerObject_filterLabels	);
    tree_->Branch("triggerObject_firedTrigger"	, &triggerObject_firedTrigger	);
    tree_->Branch("triggerObject_filterIDs"	, &triggerObject_filterIDs	);

  } //doTriggerObjects
  
  if (runFlags["doHltFilters"]) {
    /** HLT filter decisions */
    tree_->Branch("passFilter_HBHE"                 ,&passFilter_HBHE_                ,"passFilter_HBHE_/O");
    tree_->Branch("passFilter_HBHELoose"            ,&passFilter_HBHELoose_	          ,"passFilter_HBHELoose_/O");
    tree_->Branch("passFilter_HBHETight"            ,&passFilter_HBHETight_	          ,"passFilter_HBHETight_/O");
    tree_->Branch("passFilter_HBHEIso"              ,&passFilter_HBHEIso_	            ,"passFilter_HBHEIso_/O");
    tree_->Branch("passFilter_CSCHalo"              ,&passFilter_CSCHalo_             ,"passFilter_CSCHalo_/O");
    tree_->Branch("passFilter_CSCTightHalo2015"     ,&passFilter_CSCTightHalo2015_    ,"passFilter_CSCTightHalo2015_/O");
    tree_->Branch("passFilter_HCALlaser"            ,&passFilter_HCALlaser_           ,"passFilter_HCALlaser_/O");
    tree_->Branch("passFilter_ECALDeadCell"         ,&passFilter_ECALDeadCell_        ,"passFilter_ECALDeadCell_/O");
    tree_->Branch("passFilter_GoodVtx"              ,&passFilter_GoodVtx_             ,"passFilter_GoodVtx_/O");
    tree_->Branch("passFilter_TrkFailure"           ,&passFilter_TrkFailure_          ,"passFilter_TrkFailure_/O");
    tree_->Branch("passFilter_EEBadSc"              ,&passFilter_EEBadSc_             ,"passFilter_EEBadSc_/O");
    tree_->Branch("passFilter_ECALlaser"            ,&passFilter_ECALlaser_           ,"passFilter_ECALlaser_/O");
    tree_->Branch("passFilter_TrkPOG"               ,&passFilter_TrkPOG_              ,"passFilter_TrkPOG_/O");
    tree_->Branch("passFilter_TrkPOG_manystrip"     ,&passFilter_TrkPOG_manystrip_    ,"passFilter_TrkPOG_manystrip_/O");
    tree_->Branch("passFilter_TrkPOG_toomanystrip"  ,&passFilter_TrkPOG_toomanystrip_ ,"passFilter_TrkPOG_toomanystrip_/O");
    tree_->Branch("passFilter_TrkPOG_logError"      ,&passFilter_TrkPOG_logError_     ,"passFilter_TrkPOG_logError_/O");
    tree_->Branch("passFilter_METFilters"           ,&passFilter_METFilters_          ,"passFilter_METFilters_/O");
    
     //NEW FOR ICHEP
    tree_->Branch("passFilter_CSCTightHaloTrkMuUnvetoFilter", &passFilter_CSCTightHaloTrkMuUnvetoFilter_   ,"passFilter_CSCTightHaloTrkMuUnvetoFilter_/O");
    tree_->Branch("passFilter_globalTightHalo2016"          , &passFilter_globalTightHalo2016_             ,"passFilter_globalTightHalo2016_/O");
    tree_->Branch("passFilter_globalSuperTightHalo2016"          , &passFilter_globalSuperTightHalo2016_             ,"passFilter_globalSuperTightHalo2016_/O");
    tree_->Branch("passFilter_HcalStripHalo"                , &passFilter_HcalStripHalo_                   ,"passFilter_HcalStripHalo_/O");
    tree_->Branch("passFilter_chargedHadronTrackResolution" , &passFilter_chargedHadronTrackResolution_    ,"passFilter_chargedHadronTrackResolution_/O");
    tree_->Branch("passFilter_muonBadTrack"                 , &passFilter_muonBadTrack_                    ,"passFilter_muonBadTrack_/O");
    tree_->Branch("flag_badMuons"                 , &flag_badMuons_                    ,"flag_badMuons_/O");
    tree_->Branch("flag_duplicateMuons"                 , &flag_duplicateMuons_                    ,"flag_duplicateMuons_/O");
    tree_->Branch("flag_nobadMuons"                 , &flag_nobadMuons_                    ,"flag_nobadMuons_/O");
    tree_->Branch("passFilter_ecalBadCalib_"    ,&passFilter_ecalBadCalib_, "passFilter_ecalBadCalib_/O");
  } //do HltFilters

  if (runFlags["doMissingEt"]) {
    /** MET */
    tree_->Branch( "rho", &rho );
    tree_->Branch("METraw_et"		        , &METraw_et	     );
    tree_->Branch("METraw_phi"		        , &METraw_phi	     ); 
    tree_->Branch("METraw_sumEt"		, &METraw_sumEt	     );   
    tree_->Branch("MET_corrPx"		        , &MET_corrPx	     ); 
    tree_->Branch("MET_corrPy"		        , &MET_corrPy	     );   
    tree_->Branch("MET_et"	                , &MET_et  	     ); 
    tree_->Branch("MET_phi"	                , &MET_phi           );
    tree_->Branch("MET_puppi_et"	        , &MET_puppi_et      ); 
    tree_->Branch("MET_puppi_phi"               , &MET_puppi_phi     );
    tree_->Branch("MET_sumEt"	                , &MET_sumEt 	     ); 
    tree_->Branch("MET_JetEnUp"	                , &MET_JetEnUp 	     ); 
    tree_->Branch("MET_JetEnDown"	                , &MET_JetEnDown 	     ); 
    tree_->Branch("MET_JetResUp"	                , &MET_JetResUp 	     ); 
    tree_->Branch("MET_JetResDown"	                , &MET_JetResDown 	     ); 
    tree_->Branch("MET_UnclusteredEnUp"	                , &MET_UnclusteredEnUp 	     ); 
    tree_->Branch("MET_UnclusteredEnDown"	                , &MET_UnclusteredEnDown 	     ); 
    
  } //doMissingEt

  if ( runFlags["doMVAMET"] ){
    /** MET SVift*/
    tree_->Branch("MET_Nmva"	                , &MET_Nmva 	     ); 
    tree_->Branch("MET_mva_et"	                , &MET_mva_et        ); 
    tree_->Branch("MET_mva_phi"                 , &MET_mva_phi       );
    tree_->Branch( "MET_mva_cov00"                                        , &MET_mva_cov00 );
    tree_->Branch( "MET_mva_cov10"                                        , &MET_mva_cov10 );
    tree_->Branch( "MET_mva_cov11"                                        , &MET_mva_cov11 );
    tree_->Branch( "MET_mva_recoil_pt"                                        , &MET_mva_recoil_pt );
    tree_->Branch( "MET_mva_recoil_eta"                                        , &MET_mva_recoil_eta );
    tree_->Branch( "MET_mva_recoil_phi"                                        , &MET_mva_recoil_phi );
    tree_->Branch( "MET_mva_recoil_pdgId"                                        , &MET_mva_recoil_pdgId );

  }

  
  /*------------- ------EVENT infos-----------------------------*/
  tree_->Branch("EVENT_event"	 , &EVENT_event     );
  tree_->Branch("EVENT_run"	 , &EVENT_run	    );
  tree_->Branch("EVENT_lumiBlock", &EVENT_lumiBlock );
  
  if (runFlags["runOnMC"]) {
    if (runFlags["doPileUp"]) {
      /*--------------------------PU infos--------------------------*/
      tree_->Branch("nPuVtxTrue", &nPuVtxTrue );	
      tree_->Branch("nPuVtx"    , &nPuVtx     );
      tree_->Branch("bX"	, &bX	      );
    } //doPileUp
  } //runOnMC
  
  if (runFlags["doVertices"]) {  
    /*--------------------------PV infos--------------------------*/
    tree_->Branch("PV_N"     , &PV_N      );
    tree_->Branch("PV_filter", &PV_filter );
    tree_->Branch("PV_chi2"  , &PV_chi2   );
    tree_->Branch("PV_ndof"  , &PV_ndof   );
    tree_->Branch("PV_rho"   , &PV_rho    );
    tree_->Branch("PV_z"     , &PV_z      );
    tree_->Branch("BeamSpot_x0" , &BeamSpot_x0     );
    tree_->Branch("BeamSpot_y0" , &BeamSpot_y0     );
    tree_->Branch("BeamSpot_z0" , &BeamSpot_z0     );


  }


  //if (runFlags["doBsDstarTauNu"]){
    tree_->Branch("BsDstarTauNu_PV_vx", &BsDstarTauNu_PV_vx );
    tree_->Branch("BsDstarTauNu_PV_vy", &BsDstarTauNu_PV_vy );
    tree_->Branch("BsDstarTauNu_PV_vz", &BsDstarTauNu_PV_vz );

    tree_->Branch("BsDstarTauNu_bbPV_vx", &BsDstarTauNu_bbPV_vx );
    tree_->Branch("BsDstarTauNu_bbPV_vy", &BsDstarTauNu_bbPV_vy );
    tree_->Branch("BsDstarTauNu_bbPV_vz", &BsDstarTauNu_bbPV_vz );

    tree_->Branch("BsDstarTauNu_bbPV_refit_vx", &BsDstarTauNu_bbPV_vx );
    tree_->Branch("BsDstarTauNu_bbPV_refit_vy", &BsDstarTauNu_bbPV_vy );
    tree_->Branch("BsDstarTauNu_bbPV_refit_vz", &BsDstarTauNu_bbPV_vz );

    tree_->Branch("BsDstarTauNu_genPV_vx", &BsDstarTauNu_genPV_vx );
    tree_->Branch("BsDstarTauNu_genPV_vy", &BsDstarTauNu_genPV_vy );
    tree_->Branch("BsDstarTauNu_genPV_vz", &BsDstarTauNu_genPV_vz );

    tree_->Branch("BsDstarTauNu_gen_q2", &gen_q2); 
    tree_->Branch("BsDstarTauNu_gen_mm2", &gen_mm2); 
    tree_->Branch("BsDstarTauNu_gen_ptmiss", &gen_ptmiss); 
    tree_->Branch("BsDstarTauNu_gen_ptB", &gen_ptB); 

    tree_->Branch("BsDstarTauNu_mu1_pt", &BsDstarTauNu_mu1_pt );
    tree_->Branch("BsDstarTauNu_mu1_eta", &BsDstarTauNu_mu1_eta );
    tree_->Branch("BsDstarTauNu_mu1_phi", &BsDstarTauNu_mu1_phi );
    tree_->Branch("BsDstarTauNu_mu1_mass", &BsDstarTauNu_mu1_mass );
    tree_->Branch("BsDstarTauNu_mu1_q", &BsDstarTauNu_mu1_q );
    tree_->Branch("BsDstarTauNu_mu1_isLoose"  , &BsDstarTauNu_mu1_isLoose   );
    tree_->Branch("BsDstarTauNu_mu1_isTight"  , &BsDstarTauNu_mu1_isTight   );
    tree_->Branch("BsDstarTauNu_mu1_isPF"     , &BsDstarTauNu_mu1_isPF      );
    tree_->Branch("BsDstarTauNu_mu1_isGlobal" , &BsDstarTauNu_mu1_isGlobal  );
    tree_->Branch("BsDstarTauNu_mu1_isTracker", &BsDstarTauNu_mu1_isTracker );
    tree_->Branch("BsDstarTauNu_mu1_isSoft"   , &BsDstarTauNu_mu1_isSoft    );
    tree_->Branch("BsDstarTauNu_mu1_vx"   , &BsDstarTauNu_mu1_vx    );
    tree_->Branch("BsDstarTauNu_mu1_vy"   , &BsDstarTauNu_mu1_vy    );
    tree_->Branch("BsDstarTauNu_mu1_vz"   , &BsDstarTauNu_mu1_vz    );
    tree_->Branch("BsDstarTauNu_mu1_iso"   , &BsDstarTauNu_mu1_iso    );
    tree_->Branch("BsDstarTauNu_mu1_dbiso"   , &BsDstarTauNu_mu1_dbiso    );

    tree_->Branch("BsDstarTauNu_k_charge", &BsDstarTauNu_k_charge );
    tree_->Branch("BsDstarTauNu_pi_charge", &BsDstarTauNu_pi_charge );
    tree_->Branch("BsDstarTauNu_spi_charge", &BsDstarTauNu_spi_charge );

    tree_->Branch("BsDstarTauNu_gen_K_pt", &BsDstarTauNu_gen_K_pt); 
    tree_->Branch("BsDstarTauNu_gen_K_eta", &BsDstarTauNu_gen_K_eta); 
    tree_->Branch("BsDstarTauNu_gen_K_phi", &BsDstarTauNu_gen_K_phi); 
    tree_->Branch("BsDstarTauNu_gen_pi_pt", &BsDstarTauNu_gen_pi_pt); 
    tree_->Branch("BsDstarTauNu_gen_pi_eta", &BsDstarTauNu_gen_pi_eta); 
    tree_->Branch("BsDstarTauNu_gen_pi_phi", &BsDstarTauNu_gen_pi_phi); 
    tree_->Branch("BsDstarTauNu_gen_pis_pt", &BsDstarTauNu_gen_pis_pt); 
    tree_->Branch("BsDstarTauNu_gen_pis_eta", &BsDstarTauNu_gen_pis_eta); 
    tree_->Branch("BsDstarTauNu_gen_pis_phi", &BsDstarTauNu_gen_pis_phi); 

    tree_->Branch("IsBsDstarTauNu", &IsBsDstarTauNu );

    tree_->Branch("BsDstarTauNu_nCandidates", &BsDstarTauNu_nCandidates );
    #include "D0branches.gcf"
    #include "Dstarbranches.gcf"
    #include "taubranches.gcf"

    #include "Bbranches.gcf"

    tree_->Branch("nPi0", &nPi0, "nPi0/I"); 
    tree_->Branch("track_doca", &track_doca); 
    tree_->Branch("track_docaerror", &track_docaerror); 
    tree_->Branch("track_docasigma", &track_docasigma); 
    tree_->Branch("track_dR_Dstar", &track_dR_Dstar); 
    tree_->Branch("track_doca2D", &track_doca2D); 
    tree_->Branch("track_doca2Derror", &track_doca2Derror); 
    tree_->Branch("track_doca2Dsigma", &track_doca2Dsigma); 
    tree_->Branch("track_PV_doca", &track_PV_doca); 
    tree_->Branch("track_PV_docaerror", &track_PV_docaerror); 
    tree_->Branch("track_PV_docasigma", &track_PV_docasigma); 
    tree_->Branch("track_PV_doca2D", &track_PV_doca2D); 
    tree_->Branch("track_PV_doca2Derror", &track_PV_doca2Derror); 
    tree_->Branch("track_PV_doca2Dsigma", &track_PV_doca2Dsigma); 
    tree_->Branch("track_pvAssociationQuality", &track_pvAssociationQuality); 
    tree_->Branch("track_pt", &track_pt); 
    tree_->Branch("track_eta", &track_eta); 
    tree_->Branch("track_phi", &track_phi_orig); 
    tree_->Branch("track_charge", &track_charge); 
    tree_->Branch("track_mass", &track_mass); 
    tree_->Branch("track_isAssociatedToPV", &track_isAssociatedToPV); 
    tree_->Branch("track_dzToPV", &track_dzToPV); 
    tree_->Branch("track_dzToClosestVertex", &track_dzToClosestVertex); 
    tree_->Branch("track_chi2", &track_chi2); 
    tree_->Branch("track_ndof", &track_ndof); 
    tree_->Branch("track_qoverp", &track_qoverp);
    tree_->Branch("track_lambda", &track_lambda);
    tree_->Branch("track_phi", &track_phi);
    tree_->Branch("track_theta", &track_theta);
    tree_->Branch("track_dxy", &track_dxy);
    tree_->Branch("track_dsz", &track_dsz);
    tree_->Branch("track_dz", &track_dz);
    tree_->Branch("track_cov_00", &track_cov_00);
    tree_->Branch("track_cov_01", &track_cov_01);
    tree_->Branch("track_cov_02", &track_cov_02);
    tree_->Branch("track_cov_03", &track_cov_03);
    tree_->Branch("track_cov_04", &track_cov_04);
    tree_->Branch("track_cov_11", &track_cov_11);
    tree_->Branch("track_cov_12", &track_cov_12);
    tree_->Branch("track_cov_13", &track_cov_13);
    tree_->Branch("track_cov_14", &track_cov_14);
    tree_->Branch("track_cov_22", &track_cov_22);
    tree_->Branch("track_cov_23", &track_cov_23);
    tree_->Branch("track_cov_24", &track_cov_24);
    tree_->Branch("track_cov_33", &track_cov_33);
    tree_->Branch("track_cov_34", &track_cov_34);
    tree_->Branch("track_cov_44", &track_cov_44);

    tree_->Branch("track_vz", &track_vz);
    tree_->Branch("track_vy", &track_vy);
    tree_->Branch("track_vx", &track_vx);
    tree_->Branch("track_beta", &track_beta); 
    tree_->Branch("track_pz", &track_pz);
    tree_->Branch("track_py", &track_py);
    tree_->Branch("track_px", &track_px);

    tree_->Branch("vertex_x", &vertex_x); 
    tree_->Branch("vertex_y", &vertex_y); 
    tree_->Branch("vertex_z", &vertex_z); 
    tree_->Branch("vertex_chi2", &vertex_chi2); 
    tree_->Branch("vertex_prob", &vertex_prob); 
 



       



    // Same for the genmatched tracks 
    tree_->Branch("track_genmatched_doca", &track_genmatched_doca); 
    tree_->Branch("track_genmatched_docaerror", &track_genmatched_docaerror); 
    tree_->Branch("track_genmatched_docasigma", &track_genmatched_docasigma); 
    tree_->Branch("track_genmatched_dR_Dstar", &track_genmatched_dR_Dstar); 
    tree_->Branch("track_genmatched_doca2D", &track_genmatched_doca2D); 
    tree_->Branch("track_genmatched_doca2Derror", &track_genmatched_doca2Derror); 
    tree_->Branch("track_genmatched_doca2Dsigma", &track_genmatched_doca2Dsigma); 
    tree_->Branch("track_genmatched_pvAssociationQuality", &track_genmatched_pvAssociationQuality); 
    tree_->Branch("track_genmatched_pt", &track_genmatched_pt); 
    tree_->Branch("track_genmatched_eta", &track_genmatched_eta); 
    tree_->Branch("track_genmatched_phi", &track_genmatched_phi); 
    tree_->Branch("track_genmatched_charge", &track_genmatched_charge); 
    tree_->Branch("track_genmatched_isAssociatedToPV", &track_genmatched_isAssociatedToPV); 
    tree_->Branch("track_genmatched_dzToPV", &track_genmatched_dzToPV); 
    tree_->Branch("track_genmatched_chi2", &track_genmatched_chi2); 
    tree_->Branch("track_genmatched_ndof", &track_genmatched_ndof); 
    tree_->Branch("track_genmatched_qoverp", &track_genmatched_qoverp);
    tree_->Branch("track_genmatched_lambda", &track_genmatched_lambda);
    tree_->Branch("track_genmatched_phi", &track_genmatched_phi_orig);
    tree_->Branch("track_genmatched_theta", &track_genmatched_theta);
    tree_->Branch("track_genmatched_dxy", &track_genmatched_dxy);
    tree_->Branch("track_genmatched_dsz", &track_genmatched_dsz);
    tree_->Branch("track_genmatched_dz", &track_genmatched_dz);
    tree_->Branch("track_genmatched_vz", &track_genmatched_vz);
    tree_->Branch("track_genmatched_vy", &track_genmatched_vy);
    tree_->Branch("track_genmatched_vx", &track_genmatched_vx);
    tree_->Branch("track_genmatched_beta", &track_genmatched_beta); 
    tree_->Branch("track_genmatched_pz", &track_genmatched_pz);
    tree_->Branch("track_genmatched_py", &track_genmatched_py);
    tree_->Branch("track_genmatched_px", &track_genmatched_px);
 
    tree_->Branch("track_isgenmatched", &track_isgenmatched); 
    tree_->Branch("gen_pi_eta", &gen_pi_eta); 

    tree_->Branch("BsDstarTauNu_dnn", &pfPi_dnn); 
    tree_->Branch("BsDstarTauNu_dnn_1prong", &pfPi_dnn_1prong); 
    tree_->Branch("BsDstarTauNu_dnn_otherB", &pfPi_dnn_otherB); 
    tree_->Branch("BsDstarTauNu_dnn_pu", &pfPi_dnn_pu); 

    tree_->Branch("numGeneratedSignal", &numGeneratedSignal, "numGeneratedSignal/I"); 
    tree_->Branch("DstarGenmatchedPtRank", &DstarGenmatchedPtRank, "DstarGenmatchedPtRank/I"); 
    tree_->Branch("D0GenmatchedPtRank", &D0GenmatchedPtRank, "D0GenmatchedPtRank/I"); 
    tree_->Branch("TauGenmatchedPtRank", &TauGenmatchedPtRank, "TauGenmatchedPtRank/I"); 
    tree_->Branch("genstring", &genstring); 

    tree_->Branch("track_pre_multiplicity", &track_pre_multiplicity, "track_pre_multiplicity/I"); 
    tree_->Branch("track_multiplicity", &track_multiplicity, "track_multiplicity/I"); 

    tree_->Branch("BsDstarTauNu_ngenmuons", &BsDstarTauNu_ngenmuons);
    tree_->Branch("BsDstarTauNu_isgen3", &BsDstarTauNu_isgen3);
    tree_->Branch("BsDstarTauNu_isgen3matched", &BsDstarTauNu_isgen3matched);
    tree_->Branch("BsDstarTauNu_nch", &BsDstarTauNu_nch);
    tree_->Branch("BsDstarTauNu_nch_after_dnn", &BsDstarTauNu_nch_after_dnn);
    tree_->Branch("BsDstarTauNu_nch_before_dnn", &BsDstarTauNu_nch_before_dnn);
    tree_->Branch("BsDstarTauNu_nch_qr", &BsDstarTauNu_nch_qr);
    tree_->Branch("BsDstarTauNu_ngentau3", &BsDstarTauNu_ngentau3); 
    tree_->Branch("BsDstarTauNu_ngentau", &BsDstarTauNu_ngentau);
    tree_->Branch("BsDstarTauNu_gentaupt", &BsDstarTauNu_gentaupt);
    tree_->Branch("BsDstarTauNu_gentaudm", &BsDstarTauNu_gentaudm);
    
  //}

}

//=================================================================================================================== 
void NtupleBranches::reset( void ){

  /** genParticle */
  genParticle_N = 0;
  genParticle_pt.clear();
//  genParticle_px.clear();
//  genParticle_py.clear();
//  genParticle_pz.clear();
//  genParticle_e.clear();
  genParticle_eta.clear();
  genParticle_phi.clear();
  genParticle_mass.clear();
  genParticle_pdgId.clear();
  genParticle_isPrompt.clear();
  genParticle_isDirectPromptTauDecayProduct.clear();
  genParticle_fromHardProcessFinalState.clear();
  genParticle_isDirectHardProcessTauDecayProductFinalState.clear();
  genParticle_status.clear();
  genParticle_mother.clear();
  genParticle_mother_pt.clear();
  genParticle_nMoth.clear();
  genParticle_nDau.clear();
  genParticle_dau.clear();
  
  /** generator info */
  genWeight   = 0;
  qScale      = 0;
  genFacWeightUp       = 0;
  genFacWeightDown     = 0;
  genRenWeightUp       = 0;
  genRenWeightDown     = 0;
  genFacRenWeightUp    = 0;
  genFacRenWeightDown  = 0;
  PDF_rms = 0;
  PDF_id.clear();  
  PDF_x.clear();	
  PDF_xPDF.clear();
  lheV_pt = 0;
  lheHT = 0;
  lheNj = 0;
  lheNb = 0;
  lheV_mass = 0;
  nPi0 = 0; 
    
 

  /** HLT trigger decisions */
  HLT_isFired.clear();
  HLT_BPH_isFired.clear();

  /** HLT trigger objects */
  triggerObject_pt.clear();
  triggerObject_eta.clear();
  triggerObject_phi.clear();
  triggerObject_mass.clear();
  triggerObject_lastname.clear();
  triggerObject_filterIDs.clear();
  triggerObject_filterLabels.clear();
  triggerObject_firedTrigger.clear();

  /** HLT filter decisions */
  passFilter_HBHE_                  = false;
  passFilter_HBHELoose_             = false;
  passFilter_HBHETight_             = false;
  passFilter_HBHEIso_               = false;
  passFilter_CSCHalo_               = false;
  passFilter_CSCTightHalo2015_      = false;
  passFilter_HCALlaser_             = false;
  passFilter_ECALDeadCell_          = false;
  passFilter_GoodVtx_               = false;
  passFilter_TrkFailure_            = false;
  passFilter_EEBadSc_               = false;
  passFilter_ECALlaser_             = false;
  passFilter_TrkPOG_                = false;
  passFilter_TrkPOG_manystrip_      = false;
  passFilter_TrkPOG_toomanystrip_   = false;
  passFilter_TrkPOG_logError_       = false;
  passFilter_METFilters_            = false;
   //NEW FOR ICHEP
  passFilter_CSCTightHaloTrkMuUnvetoFilter_   = false;
  passFilter_globalTightHalo2016_             = false;
  passFilter_globalSuperTightHalo2016_             = false;
  passFilter_HcalStripHalo_                   = false;
  passFilter_chargedHadronTrackResolution_    = false;
  passFilter_muonBadTrack_                    = false;
  flag_badMuons_                    = false;
  flag_duplicateMuons_              = false;
  flag_nobadMuons_                  = false;

  /** energy density */
  rho = 0;
  
 

  /** MET */
  METraw_et.clear();	 
  METraw_phi.clear();
  METraw_sumEt.clear();
  MET_corrPx.clear();
  MET_corrPy.clear();
  MET_et.clear();
  MET_phi.clear();
  MET_puppi_et.clear();
  MET_puppi_phi.clear();

  MET_sumEt.clear();
  MET_T1Uncertainty.clear();
  
  MET_JetEnUp.clear();
  MET_JetEnDown.clear();
  MET_JetResUp.clear();
  MET_JetResDown.clear();
  MET_UnclusteredEnUp.clear();
  MET_UnclusteredEnDown.clear();

  /** MET SVift*/
  MET_significance.clear();
  MET_cov00.clear();
  MET_cov10.clear();
  MET_cov11.clear();
  MET_mva_et.clear();
  MET_mva_phi.clear();
  MET_mva_cov00.clear();
  MET_mva_cov10.clear();
  MET_mva_cov11.clear();
  MET_mva_recoil_pt.clear();
  MET_mva_recoil_eta.clear();
  MET_mva_recoil_phi.clear();
  MET_mva_recoil_pdgId.clear();
  MET_Nmva.clear();

  /*------------------------EVENT infos-------------------------*/    
  EVENT_event = 0;
  EVENT_run = 0;
  EVENT_lumiBlock = 0;

  /*--------------------------PV infos--------------------------*/
  PV_N = 0;
  PV_filter = true;
  PV_chi2.clear();
  PV_ndof.clear();
  PV_rho.clear();
  PV_z.clear();
  BeamSpot_x0.clear();
  BeamSpot_y0.clear();
  BeamSpot_z0.clear();
  /*--------------------------PU infos--------------------------*/  			       
  nPuVtxTrue.clear();
  nPuVtx.clear();
  bX.clear();

  /*-------------------------JPSI infos--------------------------*/ 
  IsBsDstarTauNu.clear();



  BsDstarTauNu_nCandidates.clear();


  BsDstarTauNu_mu1_pt.clear();
  BsDstarTauNu_mu1_eta.clear();
  BsDstarTauNu_mu1_phi.clear();
  BsDstarTauNu_mu1_mass.clear();
  BsDstarTauNu_mu1_q.clear();
  BsDstarTauNu_mu1_isLoose.clear();
  BsDstarTauNu_mu1_isTight.clear();
  BsDstarTauNu_mu1_isPF.clear();
  BsDstarTauNu_mu1_isGlobal.clear();
  BsDstarTauNu_mu1_isTracker.clear();
  BsDstarTauNu_mu1_isSoft.clear();
  BsDstarTauNu_mu1_vx.clear();
  BsDstarTauNu_mu1_vy.clear();
  BsDstarTauNu_mu1_vz.clear();
  BsDstarTauNu_mu1_iso.clear();
  BsDstarTauNu_mu1_dbiso.clear();

  track_doca.clear(); 
  track_docaerror.clear(); 
  track_docasigma.clear(); 
  track_dR_Dstar.clear(); 
  track_doca2D.clear(); 
  track_doca2Derror.clear(); 
  track_doca2Dsigma.clear(); 
  track_PV_doca.clear(); 
  track_PV_docaerror.clear(); 
  track_PV_docasigma.clear(); 
  track_PV_doca2D.clear(); 
  track_PV_doca2Derror.clear(); 
  track_PV_doca2Dsigma.clear(); 
  track_pvAssociationQuality.clear(); 
  track_pt.clear(); 
  track_eta.clear(); 
  track_phi.clear(); 
  track_charge.clear(); 
  track_mass.clear(); 
  track_isAssociatedToPV.clear(); 
  track_dzToPV.clear(); 
  track_dzToClosestVertex.clear(); 
  track_chi2.clear();
  track_ndof.clear();
  track_qoverp.clear();
  track_lambda.clear();
  track_phi.clear();
  track_theta.clear();
  track_dxy.clear();
  track_dsz.clear();
  track_dz.clear();
  track_cov_00.clear();
  track_cov_01.clear();
  track_cov_02.clear();
  track_cov_03.clear();
  track_cov_04.clear();
  track_cov_11.clear();
  track_cov_12.clear();
  track_cov_13.clear();
  track_cov_14.clear();
  track_cov_22.clear();
  track_cov_23.clear();
  track_cov_24.clear();
  track_cov_33.clear();
  track_cov_34.clear();
  track_cov_44.clear();
  track_vz.clear();
  track_vy.clear();
  track_vx.clear();
  track_beta.clear(); 
  track_pz.clear();
  track_py.clear();
  track_px.clear();
  vertex_x.clear();
  vertex_y.clear();
  vertex_z.clear();
  vertex_chi2.clear();
  vertex_prob.clear();

  track_genmatched_doca.clear(); 
  track_genmatched_docaerror.clear(); 
  track_genmatched_docasigma.clear(); 
  track_genmatched_dR_Dstar.clear(); 
  track_genmatched_doca2D.clear(); 
  track_genmatched_doca2Derror.clear(); 
  track_genmatched_doca2Dsigma.clear(); 
  track_genmatched_pvAssociationQuality.clear(); 
  track_genmatched_pt.clear(); 
  track_genmatched_eta.clear(); 
  track_genmatched_phi.clear(); 
  track_genmatched_charge.clear(); 
  track_genmatched_isAssociatedToPV.clear(); 
  track_genmatched_dzToPV.clear(); 
  track_genmatched_chi2.clear();
  track_genmatched_ndof.clear();
  track_genmatched_qoverp.clear();
  track_genmatched_lambda.clear();
  track_genmatched_phi.clear();
  track_genmatched_theta.clear();
  track_genmatched_dxy.clear();
  track_genmatched_dsz.clear();
  track_genmatched_dz.clear();
  track_genmatched_vz.clear();
  track_genmatched_vy.clear();
  track_genmatched_vz.clear();
  track_genmatched_beta.clear();
  track_genmatched_pz.clear();
  track_genmatched_py.clear();
  track_genmatched_px.clear();

  track_isgenmatched.clear(); 
  gen_pi_eta.clear(); 
  numGeneratedSignal = 0; 
  DstarGenmatchedPtRank = -1; 
  D0GenmatchedPtRank = -1; 
  TauGenmatchedPtRank = -1; 
  track_pre_multiplicity = 0; 
  track_multiplicity = 0; 
  genstring = ""; 
  #include "D0branchcleaning.gcf"
  #include "Dstarbranchcleaning.gcf"
  #include "taubranchcleaning.gcf"
  #include "Bbranchcleaning.gcf"

  pfPi_dnn.clear(); 
  pfPi_dnn_1prong.clear(); 
  pfPi_dnn_otherB.clear(); 
  pfPi_dnn_pu.clear(); 

  BsDstarTauNu_PV_vx.clear();
  BsDstarTauNu_PV_vy.clear();
  BsDstarTauNu_PV_vz.clear();

  BsDstarTauNu_bbPV_vx.clear();
  BsDstarTauNu_bbPV_vy.clear();
  BsDstarTauNu_bbPV_vz.clear();

  BsDstarTauNu_bbPV_refit_vx.clear();
  BsDstarTauNu_bbPV_refit_vy.clear();
  BsDstarTauNu_bbPV_refit_vz.clear();

  BsDstarTauNu_genPV_vx.clear();
  BsDstarTauNu_genPV_vy.clear();
  BsDstarTauNu_genPV_vz.clear();

  gen_q2.clear(); 
  gen_mm2.clear(); 
  gen_ptmiss.clear(); 
  gen_ptB.clear(); 

  BsDstarTauNu_k_charge.clear();
  BsDstarTauNu_pi_charge.clear();
  BsDstarTauNu_spi_charge.clear();

  BsDstarTauNu_gen_K_pt.clear(); 
  BsDstarTauNu_gen_K_eta.clear(); 
  BsDstarTauNu_gen_K_phi.clear(); 
  BsDstarTauNu_gen_pi_pt.clear(); 
  BsDstarTauNu_gen_pi_eta.clear(); 
  BsDstarTauNu_gen_pi_phi.clear(); 
  BsDstarTauNu_gen_pis_pt.clear(); 
  BsDstarTauNu_gen_pis_eta.clear(); 
  BsDstarTauNu_gen_pis_phi.clear(); 

  BsDstarTauNu_ngenmuons.clear();

  BsDstarTauNu_isgen3.clear();
  BsDstarTauNu_isgen3matched.clear();
  BsDstarTauNu_nch.clear();
  BsDstarTauNu_nch_after_dnn.clear();
  BsDstarTauNu_nch_before_dnn.clear();
  BsDstarTauNu_nch_qr.clear();
  BsDstarTauNu_ngentau3.clear();
  BsDstarTauNu_ngentau.clear();
  BsDstarTauNu_gentaupt.clear();
  BsDstarTauNu_gentaudm.clear();


  ////////////////////////


 
} 


void NtupleBranches::LabelHistograms( std::map< std::string, bool >& runFlags ){
  if ( runFlags["doCutFlow"] ){
    std::vector bins_string = {"Precut", "Trigger","muons", "D^{0}", "D^{*}","Tau  presence"};
    for(size_t i=0; i< bins_string.size(); i++){
      cutflow_perevt->GetXaxis()->SetBinLabel(i+1, bins_string[i]);
    }
  }


    std::vector bins_hammer = {"den", "num", "num_a0_up", "num_a0_down", "num_a1_up", "num_a1_down","num_a2_up", "num_a2_down", "num_b0_up", "num_b0_down", "num_b1_up", "num_b1_down","num_b2_up", "num_b2_down", "num_c1_up", "num_c1_down", "num_c2_up", "num_c2_down", "num_d0_up", "num_d0_down", "num_d1_up", "num_d1_down","num_d2_up", "num_d2_down"};

    for(size_t i=0; i< bins_hammer.size(); i++){
      hammer_width->GetXaxis()->SetBinLabel(i+1, bins_hammer[i]);
    }



  if ( runFlags["doGenHist"] ){
    std::vector bins_string = { "#mu", "#pi^{0}", "#pi^{#pm}","#rho^{0}","#rho^{#pm}","#eta","#eta^{`}","#omega","#phi","K^{0}","K^{#pm}","K^{*0}","K^{*#pm}","D^{#pm}","D^{0}","#eta_{c}","#eta_{b}","#Upsilon"};
    for(size_t i=0; i< bins_string.size(); i++){
      genParticle_Bdau_X_id->GetXaxis()->SetBinLabel(i+1, bins_string[i]);
    }       
  }
}
