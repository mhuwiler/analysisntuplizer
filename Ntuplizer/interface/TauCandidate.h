//#include "TObject.h"

class TauCandidate 
//: public TObject 
{
  public:
    TauCandidate() = default; 

    float pt = -999.; 
    float eta = -999.; 
    float phi = -999.; 
    int q = -999; 
    float m = -999.; 

    // Prefit kinematics
    float prefit_pt = -999.; 
    float prefit_eta = -999.; 
    float prefit_phi = -999.;
    float prefit_m = -999.; 
    float vprob = -999.; 
    float fsig = -999.; 
    float lip = -999.; 
    float lipsig = -999.; 
    int idx1 = -999; 
    int idx2 = -999; 
    int idx3 = -999; 
    float sumdnn = -999.; 
    float dnn1 = -999.; 
    float dnn2 = -999.; 
    float dnn3 = -999.; 
    float alpha = -999.; 
    float fl = -999.; 
    float pvip = -999.; 
    float pvips = -999.; 
    float dr = -999.; 

    float pi1pt = -999.; 
    float pi2pt = -999.; 
    float pi3pt = -999.; 
    float pi1eta = -999.; 
    float pi2eta = -999.; 
    float pi3eta = -999.; 
    float pi1phi = -999.; 
    float pi2phi = -999.; 
    float pi3phi = -999.; 

    float rhomass1; 
    float rhomass2; 

    bool match1 = false; 
    bool match2 = false; 
    bool match3 = false; 

    float vChi2 = -999.;
    float vChi2Ndof = -999.; 

    // TODO: decide if useful
    float vx = -999.;
    float vy = -999.;
    float vz = -999.;

    float r = -999.;

    float legacyMaxdr = -999.; 

    float fitB_pt = -999.;
    float fitB_eta = -999.;
    float fitB_phi = -999.;

    //ClassDef(TauCandidate, 0);

    virtual ~TauCandidate() = default; 

};


