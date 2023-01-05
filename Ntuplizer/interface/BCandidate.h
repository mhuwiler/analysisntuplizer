#ifndef BCandidate_H
#define BCandidate_H
//#include "TObject.h"

class BCandidate 
//: public TObject 
{
  public:
    BCandidate() = default; 

    #include "Bobjectcontent.gcf"

    //ClassDef(TauCandidate, 0);

    virtual ~BCandidate() = default; 

};


#endif // BCandidate_H

