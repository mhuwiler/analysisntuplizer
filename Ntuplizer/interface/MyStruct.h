#ifndef MyStruct_H
#define MyStruct_H

#include "RecoVertex/KinematicFitPrimitives/interface/RefCountedKinematicTree.h"
#include "RecoVertex/KinematicFitPrimitives/interface/KinematicParticleFactoryFromTransientTrack.h"
#include "TrackingTools/GeomPropagators/interface/AnalyticalImpactPointExtrapolator.h"
#include "DataFormats/PatCandidates/interface/PackedCandidate.h"
#include "DataFormats/TrackReco/interface/Track.h"
#include "TLorentzVector.h"
#include "../interface/CutFlowMonitor.h"



class Candidate 
{
public: 
  Candidate(Float_t longitudinalIP, Float_t longitudinalIPsig, Float_t IPtoPV, Float_t IPtoPVsig, Float_t flightSignificance3D, Float_t flightSignificance3Dsig, Float_t openingangle)
    : lip(longitudinalIP), lips(longitudinalIPsig), pvip(IPtoPV), pvips(IPtoPVsig), fl3d(flightSignificance3D), fls3d(flightSignificance3Dsig), alpha(openingangle) {}; 
  Candidate(const Candidate& other) = default; 
  Candidate() = default; 
  Candidate(const RefCountedKinematicParticle& kinematicParticle, const RefCountedKinematicVertex& kinematicVertex, const TLorentzVector& LorentzVector, Float_t pT)
    : particle(kinematicParticle), vertex(kinematicVertex), vector(LorentzVector), pt(pT) {}; 

  inline void setLIP(Float_t newLongIP) { lip = newLongIP; }; // not const reference for basic types (more efficient thanks to optimizations)
  inline void setLIPsig(Float_t newLIPsig) { lips = newLIPsig; }; 
  inline void setPVIP(Float_t newPVIP) { pvip = newPVIP; }; 
  inline void setPVIPsig(Float_t newPVIPsig) { pvips = newPVIPsig; }; 
  inline void setFL(Float_t newFL) { fl3d = newFL; }; 
  inline void setFLsig(Float_t newFLsig) { fls3d = newFLsig; }; 
  inline void setAlpha(Float_t newAngle) { alpha = newAngle; }; 

  inline Float_t LIP() const { return lip; }; 
  inline Float_t LIPsig() const { return lips; }; 
  inline Float_t PVIP() const { return pvip; }; 
  inline Float_t PVIPsig() const { return pvips; }; 
  inline Float_t FL() const { return fl3d; }; // maybe rename? 
  inline Float_t FLsig() const { return fls3d; }; 
  inline Float_t Alpha() const { return alpha; }; 

  inline Float_t mass() const { return vector.M(); }; 

  //inline RefCountedKinematicParticle& particle() { return particle; }; 
  void setParticle(RefCountedKinematicParticle newParticle) { particle = newParticle; }; 

  bool calculateIPvariables(const AnalyticalImpactPointExtrapolator& extrapolator, const reco::Vertex& wrtVertex, CutFlow* cutflow = nullptr); 

  bool operator>(const Candidate& other) const 
  { 
      return particle->currentState().globalMomentum().perp() > other.particle->currentState().globalMomentum().perp();
  };


  RefCountedKinematicParticle particle; // TODO: make them pointers to check existence 
  RefCountedKinematicVertex vertex; 
  TLorentzVector vector; 
  Float_t pt = -1;

  Bool_t genmatched = false; 

  // Longitudinal impact parameter and its significance
  Float_t lip; // TODO: change those to Measurement1D returned from IPTools 
  Float_t lips;
  
  // Impact parameter for the PV and its significance
  Float_t pvip;
  Float_t pvips;
  
  // Flight length and its significance
  Float_t fl3d;
  Float_t fls3d;

  Float_t vtxProb; 
  
  // opening angle
  Float_t alpha;

  double mu_alpha = -9999.; 
  
}; 

class IPvariables
{
public:
  IPvariables(std::pair<bool, Measurement1D> measuredDoca, std::pair<bool, Measurement1D> measuredDoca2D, std::pair<bool, Measurement1D> measuredIP) 
    : _doca(measuredDoca), _doca2D(measuredDoca2D), _ip(measuredIP) {}; 
  IPvariables() 
    : _doca(std::make_pair(false, Measurement1D())), _doca2D(std::make_pair(false, Measurement1D())), _ip(std::make_pair(false, Measurement1D())) {}; 

  inline Float_t doca() const {return _doca.second.value(); }; 
  inline Float_t docaError() const {return _doca.second.error(); }; 
  inline Float_t docaSigma() const {return _doca.second.significance(); }; 

  inline Bool_t isValid() const { return (_doca.first && _doca2D.first && _ip.first); }; 

  inline Float_t doca2D() const {return _doca2D.second.value(); }; 
  inline Float_t doca2DError() const {return _doca2D.second.error(); }; 
  inline Float_t doca2DSigma() const {return _doca2D.second.significance(); }; 

  inline Float_t ip() const {return _ip.second.value(); }; 
  inline Float_t ipError() const {return _ip.second.error(); }; 
  inline Float_t ipSigma() const {return _ip.second.significance(); }; 

  inline void setDoca(const std::pair<bool, Measurement1D>& other) {_doca = other; }; 
  inline void setDoca2D(const std::pair<bool, Measurement1D>& other) {_doca2D = other; }; 
  inline void setIp(const std::pair<bool, Measurement1D>& other) {_ip = other; }; 

  std::pair<bool, Measurement1D> _doca; 
  std::pair<bool, Measurement1D> _doca2D; 
  std::pair<bool, Measurement1D> _ip; 

}; 


class PiTrackCandidate
{
public: 
  Float_t pt = -999.;
  Float_t eta = -999.; 
  Float_t phi = -999.; // TODO: remove? 

  PiTrackCandidate(std::pair<const edm::Ref<pat::PackedCandidateCollection>, reco::TransientTrack>* otherElement, bool isMatched = false) //std::pair<const edm::Ref<pat::PackedCandidateCollection>, reco::TransientTrack>* otherElement, const reco::Track& otherCorrectedTrack, bool isMatched = false
    : element(otherElement), matched(isMatched) {}; //element(otherElement), correctedTrack(otherCorrectedTrack), matched(isMatched)

  PiTrackCandidate() = delete; 

  //const edm::Ref<pat::PackedCandidateCollection>& pf; 

  std::pair<const edm::Ref<pat::PackedCandidateCollection>, reco::TransientTrack>* element; 

  //reco::Track correctedTrack; 

  inline const edm::Ref<pat::PackedCandidateCollection> pf() const {return element->first; }; 
  inline reco::TransientTrack& track() {return element->second; }; 

  // TODO: check for validity of members 

  //inline void fill(const std::pair<const edm::Ref<pat::PackedCandidateCollection>, reco::TransientTrack>& other) {element = other: }; 

  // Storing the IP variables computed w.r.t. a given vertex 
  std::unordered_map<std::string, IPvariables> IPvars; 

  //const reco::TransientTrack *track; 

   // Longitudinal impact parameter and its significance
  Float_t lip = -999.; // TODO: change those to Measurement1D returned from IPTools 
  Float_t lips = -999.;
  
  // Impact parameter for the PV and its significance
  Float_t pvip = -999.;
  Float_t pvips = -999.;
  
  // Flight length and its significance
  Float_t fl3d = -999.;
  Float_t fls3d = -999.;
  
  // opening angle
  Float_t alpha = -999.;

  //Float_t pvAssociationQuality;

  Bool_t isAssociatedToPV = -1; 

  Float_t dzToPV = -999.; 

  Float_t dRwrtD = -999.; 

  Float_t dzToClosestVtx = -999.; 

  Int_t pvAssociationQuality = -999.; 

  bool matched; 

  // Variables for DNN score 
  Float_t dnn = -1.; // TODO: change to double 
  Float_t dnn_1prong = -1.; 
  Float_t dnn_otherB = -1.; 
  Float_t dnn_pu = -1.; 
  
}; 


class D0Candidate : public Candidate
{
public: 
    D0Candidate(RefCountedKinematicParticle kinematicParticle, RefCountedKinematicVertex kinematicVertex, Candidate cand, TLorentzVector LorentzVector, Float_t pT, Int_t kidx, Int_t pidx, Int_t chargek, Int_t chargep)
      : Candidate(cand), kidx(kidx), pidx(pidx), qk(chargek), qp(chargep) {}; 

    D0Candidate() = default; 

    Int_t kidx = -1;  // Index of pat::PackedCandidate inside collection std::vector 
    Int_t pidx = -1;
    Int_t qk = -9999;
    Int_t qp = -9999;
    edm::Ref<pat::PackedCandidateCollection> Kaon; 
    edm::Ref<pat::PackedCandidateCollection> Pion; 
}; 

class DstarCandidate : public Candidate
{
public: 
    DstarCandidate(RefCountedKinematicParticle kinematicParticle, RefCountedKinematicVertex kinematicVertex, Candidate cand, TLorentzVector LorentzVector, Float_t pT, Int_t idx, Int_t charge, const D0Candidate& refD0)
      : Candidate(cand), D0(refD0), spidx(idx), qsp(charge) {}; 

    DstarCandidate() = default; 

    D0Candidate D0; 
    Int_t spidx; 
    Int_t qsp; 
    edm::Ref<pat::PackedCandidateCollection> sPion; 

}; 

// TODO: change indices to reference, to avoid undefined behaviour in case of different collections 
//class TauCandidate : public TObject 
//{
//  public:
//    TauCandidate() {}; //

//    float pt = -999.; 
//    float eta = -999.; 
//    float phi = -999.; 
//    int q = -999; 
//    float m = -999.; //

//    // Prefit kinematics
//    float prefit_pt = -999.; 
//    float prefit_eta = -999.; 
//    float prefit_phi = -999.;
//    float prefit_m = -999.; 
//    float vprob = -999.; 
//    float fsig = -999.; 
//    float lip = -999.; 
//    float lipsig = -999.; 
//    int idx1 = -999; 
//    int idx2 = -999; 
//    int idx3 = -999; 
//    float sumdnn = -999.; 
//    float dnn1 = -999.; 
//    float dnn2 = -999.; 
//    float dnn3 = -999.; 
//    float alpha = -999.; 
//    float fl = -999.; 
//    float pvip = -999.; 
//    float pvips = -999.; 
//    float dr = -999.; //

//    float pi1pt = -999.; 
//    float pi2pt = -999.; 
//    float pi3pt = -999.; 
//    float pi1eta = -999.; 
//    float pi2eta = -999.; 
//    float pi3eta = -999.; 
//    float pi1phi = -999.; 
//    float pi2phi = -999.; 
//    float pi3phi = -999.; //

//    float rhomass1; 
//    float rhomass2; //

//    ClassDef(TauCandidate, 0);//

//    ~TauCandidate() {}; //

//};//

//class ExtendedTauCandidate : public TauCandidate
//{
//  public:
//    // Any additional variables that will not be saved to file //

//};


struct taucand{
  
  Int_t cand_tau_id1;
  Int_t cand_tau_id2;
  Int_t cand_tau_id3; 
  PiTrackCandidate* pf1; 
  PiTrackCandidate* pf2; 
  PiTrackCandidate* pf3; 
//  Float_t cand_tau_fullfit_pt;
//  Float_t cand_tau_fullfit_eta;
//  Float_t cand_tau_fullfit_phi;
//  Float_t cand_tau_fullfit_mass;
  Float_t cand_tau_pt;
  Float_t cand_tau_eta;
  Float_t cand_tau_phi;
  Float_t cand_tau_mass;
  Float_t cand_tau_lip;
  Float_t cand_tau_lips;
  Float_t cand_tau_pvip;
  Float_t cand_tau_pvips;
  Float_t cand_tau_fl3d;
  Float_t cand_tau_fls3d;
  Float_t cand_tau_alpha;
  Float_t cand_tau_vprob;
  Float_t cand_tau_vx;
  Float_t cand_tau_vy;
  Float_t cand_tau_vz;
  Float_t cand_tau_max_dr_3prong;	
  Int_t cand_tau_charge;
  Bool_t cand_tau_isRight;
  Bool_t cand_tau_isRight1;
  Bool_t cand_tau_isRight2;
  Bool_t cand_tau_isRight3;
  Float_t cand_tau_dr1;
  Float_t cand_tau_dr2;
  Float_t cand_tau_dr3;
  Float_t cand_tau_ptres1;
  Float_t cand_tau_ptres2;
  Float_t cand_tau_ptres3;
  Int_t cand_tau_matched_ppdgId;
  Float_t cand_tau_matched_gentaupt;
  Float_t cand_tau_sumofdnn;
  Float_t cand_tau_pi1_dnn;
  Float_t cand_tau_pi2_dnn;
  Float_t cand_tau_pi3_dnn;
  Float_t cand_b_vprob;
  Float_t cand_b_vx;
  Float_t cand_b_vy;
  Float_t cand_b_vz;
  Float_t cand_b_pt;
  Float_t cand_b_eta; 
  Float_t cand_b_phi;
  Float_t cand_b_mass;
  Float_t cand_b_lip;
  Float_t cand_b_lips;
  Float_t cand_b_pvip;
  Float_t cand_b_pvips;
  Float_t cand_b_fl3d;
  Float_t cand_b_fls3d;
  Float_t cand_b_alpha;
  Float_t cand_b_iso;
  Float_t cand_b_iso_ntracks;
  Float_t cand_b_iso_mindoca;
  Float_t vtx4trkChi2; 
  Float_t vtx4trkProb; 
  Float_t vtx4trkChi2Ndof; 
  Float_t vtx4trkDeltaChi2; 
  Float_t vtx4trkDeltaChi2Ndof; 
    
  bool operator<(const taucand& another) const { 
    return cand_tau_pt > another.cand_tau_pt;
  }
};

class MatchCheck 
{
public: 

  bool Dstar() { return (D0() && pis); }; 
  bool D0() { return (K && pi); }; 
  bool tau() { return (pi1 && pi2 && pi3); }; 
  bool all() { return (Dstar() && tau()); }; 

  bool K = false; 
  bool pi = false; 
  //bool D0 = false; 
  bool pis = false; 
  //bool Dstar = false; 
  bool pi1 = false; 
  bool pi2 = false; 
  bool pi3 = false; 
  
}; 



struct taucandsimple{
  
  Int_t cand_tau_id1;
  Int_t cand_tau_id2;
  Int_t cand_tau_id3;
  Float_t cand_tau_pt;
  Int_t cand_tau_charge;

  bool operator<(const taucandsimple& another) const { 
    return cand_tau_pt > another.cand_tau_pt;
  }
};


struct taucandgen{
  
  Int_t cand_tau_id1;
  Int_t cand_tau_id2;
  Int_t cand_tau_id3;
  Float_t cand_gentau_pt;
  Float_t cand_gentau_eta;
  Float_t cand_gentau_phi;
  Float_t cand_gentau_mass;
  Float_t cand_gentau_pt_bd;
  Float_t cand_gentau_eta_bd;
  Float_t cand_gentau_phi_bd;
  Float_t cand_gentau_mass_bd;

  bool operator<(const taucandgen& another) const { 
    return cand_gentau_pt > another.cand_gentau_pt;
  }
};



struct pfcand{
  
  Int_t cand_idx;
  Float_t cand_absdz;
    
  bool operator<(const pfcand& another) const { 
    return cand_absdz < another.cand_absdz;
  }
};






#endif
