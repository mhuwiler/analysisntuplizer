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
  tree_->Branch("nJet", &nJet); //assigns a number to each jet
  tree_->Branch("ConstOfJet", &COJ); //assigns the jet-number to each constituent of the jet
  tree_->Branch("ConstPerJet", &nConstPerJet); //how many constituents there are in the jets
  tree_->Branch("MatchCounter", &MatchCounter); //Counts th reco constituents of the Jet that were matched with an identity of a generated particle
  tree_->Branch("JetMatchCounter", &JetMatchCounter); //Shows how many recojets per event are genmatched
  tree_->Branch("JetDoubleMatch", &JetDoubleMatch); //shows for each jet how often it is matched with a genjet
  tree_->Branch("ConstPerGenjet", &Const_Per_Genjet); //counts the number of constituents in the genjet
  tree_->Branch("DZ", &DZ);
  tree_->Branch("Charge", &Charge);
  tree_->Branch("PvAssoQuality", &PvAssoQuality);
  tree_->Branch("DeltaRXY", &DeltaRXY);
  tree_->Branch("DeltaRJetConst", &DeltaRJetConst);
  tree_->Branch("NearDZ", &NearDZ);
  tree_->Branch("Mass_Vector", &Mass);
  tree_->Branch("DOCA", &Doca);
  tree_->Branch("DOCAE", &Docae);
  tree_->Branch("DOCA2D", &Doca2d);
  tree_->Branch("DOCA2DE", &Doca2de);
  tree_->Branch("Random", &Random);
  tree_->Branch("DeltaRJET", &DeltaRJET);
  tree_->Branch("Pion_Counter", &Pion_Counter);
  tree_->Branch("Kaon_Counter", &Kaon_Counter);
  tree_->Branch("Proton_Counter", &Proton_Counter);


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
  Const_Per_Genjet.clear();
  DZ.clear();
  Charge.clear();
  PvAssoQuality.clear();
  DeltaRXY.clear();
  DeltaRJetConst.clear();
  NearDZ.clear();
  Mass.clear();
  Doca.clear();
  Docae.clear();
  Doca2d.clear();
  Doca2de.clear();
  Random.clear();
  DeltaRJET.clear();
  Pion_Counter.clear();
  Kaon_Counter.clear();
  Proton_Counter.clear();
  




  ////////////////////////


 
} 

