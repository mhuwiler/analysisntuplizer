#ifndef CandidateNtuplizer_H
#define CandidateNtuplizer_H

#include "../interface/NtupleBranches.h"

class CandidateNtuplizer{

public:
   CandidateNtuplizer( NtupleBranches* nBranches );
   virtual ~CandidateNtuplizer( void );

   virtual bool fillBranches( edm::Event const & event, const edm::EventSetup& iSetup ){return true;};
   
protected:
   NtupleBranches* nBranches_;
      
};

enum verbosityLevel { critical = 1, error = 2, assertion = 2, exception = 3, warning = 3, milestone = 4, debug = 3, info = 5, eventinfo = 1}; 


#endif // CandidateNtuplizer_H
