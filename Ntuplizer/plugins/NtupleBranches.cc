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
void NtupleBranches::branch( std::map< std::string, bool >& runFlags )
{

  /*------------- ------EVENT infos-----------------------------*/
  tree_->Branch("EVENT_event"	 , &EVENT_event     );
  tree_->Branch("EVENT_run"	 , &EVENT_run	    );
  tree_->Branch("EVENT_lumiBlock", &EVENT_lumiBlock );

  // Define branches here

  tree_->Branch("PT_Vector", &Pt);
  tree_->Branch("Eta_Vector", &Eta);
  tree_->Branch("Phi_Vector", &Phi);
  tree_->Branch("PID_Vector", &PID);  //gen particle PID
  tree_->Branch("RecoPID", &recoPID); //reco PID
  tree_->Branch("NMatches", &nMatches); //number of matches in the pid, that concern the same particle but with different matches of genpid
  tree_->Branch("PT_Jet", &JetPt);
  tree_->Branch("Eta_Jet", &JetEta);
  tree_->Branch("Phi_Jet", &JetPhi);
  tree_->Branch("nJet", &nJet);
  tree_->Branch("ConstOfJet", &COJ);
  tree_->Branch("ConstPerJet", &nConstPerJet);
  tree_->Branch("MatchCounter", &MatchCounter);
  tree_->Branch("JetMatchCounter", &JetMatchCounter);
  tree_->Branch("JetDoubleMatch", &JetDoubleMatch);

}

//=================================================================================================================== 
void NtupleBranches::reset( void )
{

  /*------------------------EVENT infos-------------------------*/    
  EVENT_event = 0;
  EVENT_run = 0;
  EVENT_lumiBlock = 0;

  // Clean vector branches e.g. 
  Pt.clear();
  Eta.clear();
  Phi.clear();
  PID.clear();
  recoPID.clear();
  nMatches.clear();
  JetPt.clear();
  JetEta.clear();
  JetPhi.clear();
  nJet.clear();
  COJ.clear();
  nConstPerJet.clear();
  MatchCounter.clear();
  JetMatchCounter.clear();
  JetDoubleMatch.clear();


  ////////////////////////


 
} 

