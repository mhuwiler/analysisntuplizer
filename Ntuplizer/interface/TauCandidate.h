//#include "TObject.h"

class TauCandidate 
//: public TObject 
{
  public:
    TauCandidate() = default; 

    #include "tauobjectcontent.gcf"

    //ClassDef(TauCandidate, 0);

    virtual ~TauCandidate() = default; 

};


