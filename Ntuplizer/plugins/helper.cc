#include "../interface/helper.h"
#include "TMatrixDSym.h"
#include "TVectorD.h"
#include "PhysicsTools/HepMCCandAlgos/interface/GenParticlesHelper.h"
#include "DataFormats/HepMCCandidate/interface/GenParticle.h"
#include "DataFormats/HepMCCandidate/interface/GenParticleFwd.h"
#include <sstream>

bool DEBUG = false; 

TVector3 helper::getVertex(const reco::GenParticle& part){
  return TVector3(part.vx(),part.vy(),part.vz());
}

Int_t helper::decaymode_id(std::string str){
  if(str=="electron") return -2;
  else if(str=="muon") return -1;
  else if(str=="oneProng0Pi0") return 0;
  else if(str=="oneProng1Pi0") return 1;
  else if(str=="oneProng2Pi0") return 2;
  else if(str=="oneProng3Pi0") return 3;
  else if(str=="oneProngOther") return 4;  
  else if(str=="threeProng0Pi0") return 10;
  else if(str=="threeProng1Pi0") return 11;
  else if(str=="threeProngOther") return 14;
  else if(str=="rare") return 15;
  else return -9;
}


float helper::MuonPFIso(pat::Muon muon){
  
  float sumChargedHadronPt = muon.pfIsolationR04().sumChargedHadronPt;
  float sumNeutralHadronEt = muon.pfIsolationR04().sumNeutralHadronEt;
  float sumPhotonEt = muon.pfIsolationR04().sumPhotonEt;
  float sumPUPt = muon.pfIsolationR04().sumPUPt;
  float iso = (sumChargedHadronPt + std::max( 0. ,sumNeutralHadronEt + sumPhotonEt - 0.5 * sumPUPt));// / muon.pt()
  
  return iso;
}



Float_t helper::getMaxDoca(std::vector<RefCountedKinematicParticle> &kinParticles){

    double maxDoca = -1.0;

    TwoTrackMinimumDistance md;
    std::vector<RefCountedKinematicParticle>::iterator in_it, out_it;

    for (out_it = kinParticles.begin(); out_it != kinParticles.end(); ++out_it) {
        for (in_it = out_it + 1; in_it != kinParticles.end(); ++in_it) {
            md.calculate((*out_it)->currentState().freeTrajectoryState(),(*in_it)->currentState().freeTrajectoryState());
            if (md.distance() > maxDoca)
                maxDoca = md.distance();
        }
    }

    return maxDoca;
}



Float_t helper::getMinDoca(std::vector<RefCountedKinematicParticle> &kinParticles) {

    double minDoca = 99999.9;

    TwoTrackMinimumDistance md;
    unsigned j,k,n;

    n = kinParticles.size();
    for (j = 0; j < n; j++) {
        for (k = j+1; k < n; k++) {
            md.calculate(kinParticles[j]->currentState().freeTrajectoryState(),kinParticles[k]->currentState().freeTrajectoryState());
            if (md.distance() < minDoca)
                minDoca = md.distance();
        }
    }

    return minDoca;
}


void helper::printout(const RefCountedKinematicVertex& myVertex){
    std::cout << "Vertex:" << std::endl;
    if (myVertex->vertexIsValid()) {
        std::cout << "\t Decay vertex: " << myVertex->position() << myVertex->chiSquared() << " " << myVertex->degreesOfFreedom()
                  << std::endl;
    } else
        std::cout << "\t Decay vertex Not valid\n";
}

void helper::printout(const RefCountedKinematicParticle& myParticle){
    std::cout << "Particle:" << std::endl;
    //accessing the reconstructed Bs meson parameters:
    //SK: uncomment if needed  AlgebraicVector7 bs_par = myParticle->currentState().kinematicParameters().vector();

    //and their joint covariance matrix:
    //SK:uncomment if needed  AlgebraicSymMatrix77 bs_er = myParticle->currentState().kinematicParametersError().matrix();
    std::cout << "\t Momentum at vertex: " << myParticle->currentState().globalMomentum() << std::endl;
    std::cout << "\t Parameters at vertex: " << myParticle->currentState().kinematicParameters().vector() << std::endl;
}

void helper::printout(const RefCountedKinematicTree& myTree){
    if (!myTree->isValid()) {
        std::cout << "Tree is invalid. Fit failed.\n";
        return;
    }

    //accessing the tree components, move pointer to top
    myTree->movePointerToTheTop();

    //We are now at the top of the decay tree getting the B_s reconstructed KinematicPartlcle
    RefCountedKinematicParticle b_s = myTree->currentParticle();
    printout(b_s);

    // The B_s decay vertex
    RefCountedKinematicVertex b_dec_vertex = myTree->currentDecayVertex();
    printout(b_dec_vertex);

    // Get all the children of Bs:
    //In this way, the pointer is not moved
    std::vector<RefCountedKinematicParticle> bs_children = myTree->finalStateParticles();

    for (unsigned int i = 0; i < bs_children.size(); ++i) {
        printout(bs_children[i]);
    }

    std::cout << "\t ------------------------------------------" << std::endl;

    //Now navigating down the tree , pointer is moved:
    bool child = myTree->movePointerToTheFirstChild();

    if (child)
        while (myTree->movePointerToTheNextChild()) {
            RefCountedKinematicParticle aChild = myTree->currentParticle();
            printout(aChild);
        }
}


reco::Track helper::fix_track(const reco::Track *tk, double delta)
{
    unsigned int i, j;
    double min_eig = 1;   // Get the original covariance matrix.
    reco::TrackBase::CovarianceMatrix cov = tk->covariance();
    // Convert it from an SMatrix to a TMatrixD so we can get the eigenvalues.
    TMatrixDSym new_cov(cov.kRows);
    for (i = 0; i < cov.kRows; i++)
    {
        for (j = 0; j < cov.kRows; j++)
        {
            // Need to check for nan or inf, because for some reason these cause a segfault when calling Eigenvectors()
            if (std::isnan(cov(i,j)) || std::isinf(cov(i,j))) cov(i,j) = 1e-6;
            new_cov(i,j) = cov(i,j);
        }
    }

    // next - Get the eigenvalues.
    TVectorD eig(cov.kRows);
    new_cov.EigenVectors(eig);
    for (i = 0; i < cov.kRows; i++)
    {
        if (eig(i) < min_eig) min_eig = eig(i);
    }

    // If the minimum eigenvalue is less than zero, then subtract it from the diagonal and add `delta`.
    if (min_eig < 0)
    {
        for (i = 0; i < cov.kRows; i++)
        {
            cov(i,i) -= min_eig - delta;
        }
    }

    return reco::Track(tk->chi2(), tk->ndof(), tk->referencePoint(), tk->momentum(), tk->charge(), cov, tk->algo(), (reco::TrackBase::TrackQuality) tk->qualityMask());
}


bool helper::isDescendantOf(const reco::GenParticleRef& particle, const reco::GenParticleRef& potentialParent) 
{
    using namespace GenParticlesHelper; 

    bool particleFound = false; 

    const reco::GenParticleRefVector& daughters = potentialParent->daughterRefVector(); 
    for (auto daughter = daughters.begin(); daughter != daughters.end(); daughter++) 
    {
        if (*daughter == particle) 
        {
            particleFound = true; 
            //std::cout << "[GEN UNPACKING] Is descendant" << std::endl; 
        }
        else 
        {
            bool foundInDescendants = isDescendantOf(particle, *daughter); 
            if (foundInDescendants) particleFound = true; 
        }
    }

    //reco::GenParticleRefVector decayTree; 
    //findDescendents(particle, decayTree, 2); 

    return particleFound; 
}

/*
void findDescendents(const reco::GenParticleRef& base,
                       reco::GenParticleRefVector& descendents,
                       int status,
                       int pdgId) 
{
    const GenParticleRefVector& daughterRefs = base->daughterRefVector();

    for (IGR idr = daughterRefs.begin(); idr != daughterRefs.end(); ++idr) 
    {
      if ((*idr)->status() == status && (!pdgId || std::abs((*idr)->pdgId()) == pdgId)) 
      {
        // cout<<"adding "<<(*idr)<<endl;
        descendents.push_back(*idr);
      } 
      else
      {
        findDescendents(*idr, descendents, status, pdgId);
      }
    }
}*/

const pat::PackedGenParticle* helper::packedEquivalent(const reco::GenParticle *part, const edm::Handle<std::vector<pat::PackedGenParticle> >& packedGenParticles) 
{
    pat::PackedGenParticle *packedParticle = nullptr; 
    for(size_t i=0; i<packedGenParticles->size(); i++)
    {
        //get the pointer to the first survied ancestor of a given packed GenParticle in the prunedCollection 
        const reco::Candidate * motherInPrunedCollection = (*packedGenParticles)[i].mother(0);
        if(motherInPrunedCollection != nullptr && helper::isAncestor( part , motherInPrunedCollection))
        {
            std::cout << "     PdgID: " << (*packedGenParticles)[i].pdgId() << " pt " << (*packedGenParticles)[i].pt() << " eta: " << (*packedGenParticles)[i].eta() << " phi: " << (*packedGenParticles)[i].phi() << std::endl;
            packedParticle = const_cast<pat::PackedGenParticle*>(&(*packedGenParticles)[i]);
        }
    }
    return packedParticle; 
}


TLorentzVector helper::momentumVector(const pat::PackedCandidate& pf) 
{
    TLorentzVector result; 
    result.SetPtEtaPhiM(pf.pt(), pf.eta(), pf.phi(), pf.mass()); 
    return result; 
}


Candidate helper::calculateIPvariables(
					   AnalyticalImpactPointExtrapolator extrapolator,
					   RefCountedKinematicParticle particle,
					   RefCountedKinematicVertex vertex,
					   reco::Vertex wrtVertex
					   ){
  
    TrajectoryStateOnSurface tsos = extrapolator.extrapolate(particle->currentState().freeTrajectoryState(),
                                                             RecoVertex::convertPos(wrtVertex.position()));


    VertexDistance3D a3d;  

    // Computing the longitudinal IP to PV (or reference vertex)
    std::pair<bool,Measurement1D> longIp = IPTools::signedDecayLength3D(tsos, GlobalVector(0,0,1), wrtVertex); // OK 
    std::pair<bool,Measurement1D> PVIP = IPTools::absoluteImpactParameter(tsos, wrtVertex, a3d); // Check difference between doca and IP3D
  
    // flight length
    auto flightLength = a3d.distance(wrtVertex, vertex->vertexState()); // OK 
    Float_t fl3d = flightLength.value();
    Float_t fl3de = flightLength.error();
    Float_t fls3d = -1;

    if(fl3de!=0) fls3d = fl3d/fl3de;

    // longitudinal impact parameters
    Float_t lip = longIp.second.value();
    Float_t lipe = longIp.second.error();
    Float_t lips = -1;
  
    if(lipe!=0) lips = lip/lipe;

    // impact parameter to the PV
    Float_t pvip = PVIP.second.value();
    Float_t pvipe = PVIP.second.error();
    Float_t pvips = -1;
  
    if(pvipe!=0) pvips = pvip/pvipe;

    // opening angle
    TVector3 plab = TVector3(particle->currentState().globalMomentum().x(),
                             particle->currentState().globalMomentum().y(),
                             particle->currentState().globalMomentum().z());

    const TVector3 tv3diff = TVector3(vertex->vertexState().position().x() - wrtVertex.position().x(),
                                      vertex->vertexState().position().y() - wrtVertex.position().y(),
                                      vertex->vertexState().position().z() - wrtVertex.position().z()
                                      );

    Float_t alpha = -1;

    if(plab.Mag() != 0. && tv3diff.Mag()!=0)
    {
        alpha = plab.Dot(tv3diff) / (plab.Mag() * tv3diff.Mag()); // OK 
    }

    Candidate cand = {
        lip,
        lips,
        pvip, 
        pvips,
        fl3d,
        fls3d,
        alpha
    };


    return cand;
}


void helper::calculateIPvariables(
             AnalyticalImpactPointExtrapolator extrapolator, // TODO: build extrapolator here 
             RefCountedKinematicParticle particle,
             RefCountedKinematicVertex vertex,
             reco::Vertex wrtVertex, 
             TauCandidate& tau
             ){
  
    TrajectoryStateOnSurface tsos = extrapolator.extrapolate(particle->currentState().freeTrajectoryState(),
                                                             RecoVertex::convertPos(wrtVertex.position()));


    VertexDistance3D a3d;  

    // Computing the longitudinal IP to PV (or reference vertex)
    std::pair<bool,Measurement1D> longIp = IPTools::signedDecayLength3D(tsos, GlobalVector(0,0,1), wrtVertex); // OK 
    std::pair<bool,Measurement1D> PVIP = IPTools::absoluteImpactParameter(tsos, wrtVertex, a3d); // Check difference between doca and IP3D
  
    // flight length
    auto flightLength = a3d.distance(wrtVertex, vertex->vertexState()); // OK 
    Float_t fl3d = flightLength.value();
    Float_t fl3de = flightLength.error();
    Float_t fls3d = -1;

    if(fl3de!=0) fls3d = fl3d/fl3de;

    // longitudinal impact parameters
    Float_t lip = longIp.second.value();
    Float_t lipe = longIp.second.error();
    Float_t lips = -1;
  
    if(lipe!=0) lips = lip/lipe;

    // impact parameter to the PV
    Float_t pvip = PVIP.second.value();
    Float_t pvipe = PVIP.second.error();
    Float_t pvips = -1;
  
    if(pvipe!=0) pvips = pvip/pvipe;

    // opening angle
    TVector3 plab = TVector3(particle->currentState().globalMomentum().x(),
                             particle->currentState().globalMomentum().y(),
                             particle->currentState().globalMomentum().z());

    const TVector3 tv3diff = TVector3(vertex->vertexState().position().x() - wrtVertex.position().x(),
                                      vertex->vertexState().position().y() - wrtVertex.position().y(),
                                      vertex->vertexState().position().z() - wrtVertex.position().z()
                                      );

    Float_t alpha = -1;

    if(plab.Mag() != 0. && tv3diff.Mag()!=0)
    {
        alpha = plab.Dot(tv3diff) / (plab.Mag() * tv3diff.Mag()); // OK 
    }

    tau.pvip = pvip;
    tau.pvipsig = pvips;
    tau.fl = fl3d;
    tau.fsig = fls3d;
    tau.lip = lip;
    tau.lipsig = lips;
    tau.alpha = alpha;

}


IPvariables helper::computeDoca(reco::TransientTrack& track, const reco::Vertex& vertex) 
{
    //AnalyticalImpactPointExtrapolator extrapolator(fMagneticField); 

    //TrajectoryStateOnSurface tsos = extrapolator.extrapolate(track.impactPointState(), RecoVertex::convertPos(vertex.position())); 
    std::pair<bool, Measurement1D> doca = IPTools::absoluteImpactParameter3D(track, vertex);
    //VertexDistance3D distanceComputer;
    std::pair<bool, Measurement1D> doca2D = IPTools::absoluteTransverseImpactParameter(track, vertex);

    std::pair<bool,Measurement1D> currentIp = IPTools::signedDecayLength3D(track, GlobalVector(0,0,1), vertex); // TODO: check if this really makes sense

    IPvariables IPvars(doca, doca2D, currentIp); 
    return IPvars; 
}




std::pair<float, float> helper::calculateIPvariables(
						     RefCountedKinematicVertex tauVertex,
						     RefCountedKinematicVertex jpsiVertex,
						     reco::Vertex refitVertex
						     ){
  
  //  TrajectoryStateOnSurface tsos = extrapolator.extrapolate(particle->currentState().freeTrajectoryState(),
  //							   RecoVertex::convertPos(jpsiVertex->vertexState().position()));
  
  VertexDistance3D a3d;   
  // flight length
  Float_t fl3d = a3d.distance(jpsiVertex->vertexState(), tauVertex->vertexState()).value();
  Float_t fl3de = a3d.distance(jpsiVertex->vertexState(), tauVertex->vertexState()).error();
  Float_t fls3d = -1;
  
  if(fl3de!=0) fls3d = fl3d/fl3de;
  
  GlobalVector IPVec(tauVertex->vertexState().position().x() - jpsiVertex->vertexState().position().x(), 
		     tauVertex->vertexState().position().y() - jpsiVertex->vertexState().position().y(), 
		     tauVertex->vertexState().position().z() - jpsiVertex->vertexState().position().z());

  GlobalVector direction(jpsiVertex->vertexState().position().x() - refitVertex.position().x(), 
			 jpsiVertex->vertexState().position().y() - refitVertex.position().y(), 
			 jpsiVertex->vertexState().position().z() - refitVertex.position().z());

  double prod = IPVec.dot(direction);
  double sign = (prod >= 0) ? 1. : -1.;

  return pair<float, float>(sign*fl3d, sign*fls3d);
}

void helper::printPoints(std::string item, const TrajectoryStateOnSurface& tsos, const RefCountedKinematicVertex& vertex) 
{
  GlobalError vertexPositionErr = RecoVertex::convertError(vertex->vertexState().error()); 
  if (DEBUG) std::cout << item << " vertex: (" << vertex->vertexState().position().x() << ", " << vertex->vertexState().position().y() << ", " << vertex->vertexState().position().z()  << "), error: (" 
  << vertex->vertexState().error().cxx() << ", " << vertex->vertexState().error().cyy() << ", " << vertex->vertexState().error().czz() << ", "
  << vertex->vertexState().error().czy() << ", " << vertex->vertexState().error().czx() << ", " << vertex->vertexState().error().cyx() << ") " << std::endl 

  << "\tconverted error: (" << vertexPositionErr.cxx() << ", " << vertexPositionErr.cyy() << ", " << vertexPositionErr.czz() << ", "
  << vertexPositionErr.czy() << ", " << vertexPositionErr.czx() << ", " << vertexPositionErr.cyx() << ") " << std::endl 

  << "\ttsos: ("<< tsos.globalPosition().x() << ", " << tsos.globalPosition().y() << ", " << tsos.globalPosition().z() << "), error: ("
  << tsos.cartesianError().position().cxx() << ", " << tsos.cartesianError().position().cyy() << ", " << tsos.cartesianError().position().czz() << ", "
  << tsos.cartesianError().position().czy() << ", " << tsos.cartesianError().position().czx() << ", " << tsos.cartesianError().position().cyx() << ") " << std::endl; 

  if (DEBUG) std::cout << std::endl; 
}


std::pair<bool, Measurement1D> helper::absoluteImpactParameter(const TrajectoryStateOnSurface& tsos,
							       RefCountedKinematicVertex vertex,
							       VertexDistance& distanceComputer){
  if (!tsos.isValid()) {
    return std::pair<bool, Measurement1D>(false, Measurement1D(0., 0.));
  }
  if (DEBUG) printPoints("helper::absoluteImpactParameter", tsos, vertex); 
  GlobalPoint refPoint = tsos.globalPosition();
  GlobalError refPointErr = RecoVertex::convertError(tsos.cartesianError().position());
  GlobalPoint vertexPosition = vertex->vertexState().position();
  GlobalError vertexPositionErr = RecoVertex::convertError(vertex->vertexState().error());
  auto vtxState = VertexState(vertexPosition, vertexPositionErr); 
  auto ptState = VertexState(refPoint, refPointErr); 

  assert((GlobalPoint)vtxState.position() == vertexPosition); 
  //assert(static_cast<GlobalError>(ptState.position()) == refPoint); 
  //assert(static_cast<GlobalPoint>(vtxState.error()) == vertexPositionErr); 
  //assert(static_cast<GlobalError>(ptState.error()) == refPointErr); 

  auto distance = distanceComputer.distance(VertexState(vertexPosition, vertexPositionErr), VertexState(refPoint, refPointErr));
  //distance = distanceComputer.distance(vertexPosition, vertexPositionErr, refPoint, refPointErr);
  //distance = distanceComputer.distance(vertex->vertexState(), VertexState(refPoint, refPointErr)); 
  AlgebraicSymMatrix33 error = refPointErr.matrix() + vertexPositionErr.matrix();
  GlobalVector diff = vertexPosition - refPoint;
  AlgebraicVector3 vDiff;
  vDiff[0] = diff.x();
  vDiff[1] = diff.y();
  vDiff[2] = diff.z();

  double err2 = ROOT::Math::Similarity(error, vDiff);
  if (DEBUG) std::cout << "error: " << err2 << std::endl; 

  double dist = diff.mag();
  double err = 0; 
  if (dist != 0)
    err = sqrt(err2) / dist;
  Measurement1D measurement(dist, err); 
  if (DEBUG) std::cout << "dist, error: " << dist << ", " << err << ", " << measurement.value() << ", " << measurement.error() << ", " << measurement.significance() << std::endl; 


  if (DEBUG) std::cout << "distance, error: " << distance.value() << ", " << distance.error() << ", " << distance.significance() << std::endl; 
  return std::pair<bool, Measurement1D>(
					true,
					distance );
}


std::pair<bool, Measurement1D> helper::absoluteImpactParameter3D(const TrajectoryStateOnSurface& tsos,
								 RefCountedKinematicVertex vertex){

  VertexDistance3D dist;
  
  return absoluteImpactParameter(tsos, vertex, dist);
}


std::pair<bool, Measurement1D> helper::absoluteTransverseImpactParameter(const TrajectoryStateOnSurface& tsos,
									 RefCountedKinematicVertex vertex){

  VertexDistanceXY dist;
  
  return absoluteImpactParameter(tsos, vertex, dist);
}





std::pair<bool, Measurement1D> helper::signedTransverseImpactParameter(const TrajectoryStateOnSurface& tsos,
								       RefCountedKinematicVertex vertex,
								       reco::Vertex wrtVertex){
//  if (!tsos.isValid()) {
//    return std::pair<bool, Measurement1D>(false, Measurement1D(0., 0.));
//    }
//  GlobalPoint refPoint = tsos.globalPosition();
//  GlobalError refPointErr = tsos.cartesianError().position();
//  GlobalPoint vertexPosition = vertex->vertexState().position();
//  GlobalError vertexPositionErr = RecoVertex::convertError(vertex->vertexState().error());
//  return std::pair<bool, Measurement1D>(
//					true,
//					distanceComputer.distance(VertexState(vertexPosition, vertexPositionErr), VertexState(refPoint, refPointErr)));
  
  VertexDistanceXY dist;
  
  if (DEBUG) std::cout << "VertexDistance2D" << std::endl; 
  std::pair<bool,Measurement1D> result = absoluteImpactParameter(tsos, vertex, dist);
  if (!result.first)
    return result;

  //Compute Sign
  GlobalPoint impactPoint = tsos.globalPosition();
  GlobalVector IPVec(impactPoint.x() - vertex->vertexState().position().x(), impactPoint.y() - vertex->vertexState().position().y(), 0.);
  GlobalVector direction(vertex->vertexState().position().x() - wrtVertex.position().x(), 
			 vertex->vertexState().position().y() - wrtVertex.position().y(), 0);

  double prod = IPVec.dot(direction);
  double sign = (prod >= 0) ? 1. : -1.;
  
  //Apply sign to the result
  return pair<bool, Measurement1D>(result.first, Measurement1D(sign * result.second.value(), result.second.error()));
  
}


std::pair<bool, Measurement1D> helper::signedImpactParameter3D(const TrajectoryStateOnSurface& tsos,
							       RefCountedKinematicVertex vertex,
							       reco::Vertex wrtVertex){
//  if (!tsos.isValid()) {
//    return std::pair<bool, Measurement1D>(false, Measurement1D(0., 0.));
//    }
//  GlobalPoint refPoint = tsos.globalPosition();
//  GlobalError refPointErr = tsos.cartesianError().position();
//  GlobalPoint vertexPosition = vertex->vertexState().position();
//  GlobalError vertexPositionErr = RecoVertex::convertError(vertex->vertexState().error());
//  return std::pair<bool, Measurement1D>(
//					true,
//					distanceComputer.distance(VertexState(vertexPosition, vertexPositionErr), VertexState(refPoint, refPointErr)));
  
  VertexDistance3D dist;
  
  if (DEBUG) std::cout << "VertexDistance3D " << std::endl; 
  std::pair<bool,Measurement1D> result = absoluteImpactParameter(tsos, vertex, dist);
  if (!result.first)
    return result;
  
  //Compute Sign
  GlobalPoint impactPoint = tsos.globalPosition();
  GlobalVector IPVec(impactPoint.x() - vertex->vertexState().position().x(), 
		     impactPoint.y() - vertex->vertexState().position().y(),  
		     impactPoint.z() - vertex->vertexState().position().z());

  GlobalVector direction(vertex->vertexState().position().x() - wrtVertex.position().x(), 
			 vertex->vertexState().position().y() - wrtVertex.position().y(), 
			 vertex->vertexState().position().z() - wrtVertex.position().z());

  double prod = IPVec.dot(direction);
  double sign = (prod >= 0) ? 1. : -1.;
  
  //Apply sign to the result
  return pair<bool, Measurement1D>(result.first, Measurement1D(sign * result.second.value(), result.second.error()));
  
}









math::PtEtaPhiMLorentzVector helper::daughter_p4(std::vector< RefCountedKinematicParticle > fitted_children, size_t i){
  const auto& state = fitted_children.at(i)->currentState();

  return math::PtEtaPhiMLorentzVector(
				      state.globalMomentum().perp(), 
				      state.globalMomentum().eta() ,
				      state.globalMomentum().phi() ,
				      state.mass()
				      );
}


std::tuple<Float_t, TransientVertex> helper::vertexProb( const std::vector<reco::TransientTrack>& tracks){

    Float_t vprob = -1;
  
    KalmanVertexFitter kalman_fitter;
    TransientVertex vertex;

    try{
        vertex = kalman_fitter.vertex(tracks);
    }catch(std::exception e){
      std::cout << "No vertex found ... return" << std::endl;
      return std::forward_as_tuple(-9, vertex);
    }

    if(vertex.isValid()){

        vprob =  TMath::Prob(vertex.totalChiSquared(), vertex.degreesOfFreedom());

        //    vx = vertex.position().x();
        //    vy = vertex.position().y();
        //    vz = vertex.position().z();
    
        return std::forward_as_tuple(vprob, vertex);

    }else{

        return std::forward_as_tuple(-9, vertex);

    }
}



bool helper::isAncestor(const reco::Candidate* ancestor, const reco::Candidate * particle)
{
  //particle is already the ancestor
  //  std::cout << "isA 1" << std::endl;
  if(ancestor == particle ) return true;
  //  std::cout << "isA 2" << std::endl;
  //otherwise loop on mothers, if any and return true if the ancestor is found
  for(size_t i=0;i< particle->numberOfMothers();i++)
    {
      //      std::cout << "isA 3" << i << std::endl;
      if(isAncestor(ancestor,particle->mother(i))) return true;
      //      std::cout << "isA 4" << std::endl;
    }
  //if we did not return yet, then particle and ancestor are not relatives
  return false;
}



void helper::recursiveDaughters(size_t index,
				int rank, 
				const reco::GenParticleCollection &src,
				std::vector<size_t> &allIndices,
				std::vector<int> &pdgs,
				std::vector<int> &layers,
				std::vector<float> &ppt,
				std::vector<float> &peta,
				std::vector<float> &pphi,
				bool verbose
				) {
  
  reco::GenParticleRefVector daughters = src[index].daughterRefVector();
  // avoid infinite recursion if the daughters are set to "this" particle.
  size_t cachedIndex = index;

  for (reco::GenParticleRefVector::const_iterator i = daughters.begin(); i != daughters.end(); ++i) {

    index = i->key();

    // To also avoid infinite recursion if a "loop" is found in the daughter list,
    // check to make sure the index hasn't already been added.
    if (find(allIndices.begin(), allIndices.end(), index) == allIndices.end()) {

      allIndices.push_back(index);
      pdgs.push_back(src[index].pdgId());
      layers.push_back(rank);
      ppt.push_back(src[index].pt());
      peta.push_back(src[index].eta());
      pphi.push_back(src[index].phi());

      int _layer = -1;

      if(src[index].numberOfDaughters()!=0){
	_layer = rank;
      }

      layers.push_back(_layer);


      if(verbose){
	for(int ii=0; ii<rank-1; ii++){
	  std::cout << "  "; 
	}
	std::cout << " +->" << src[index].pdgId() << " (" << _layer << ")" << std::endl;
	
	if (cachedIndex == index) {
	  std::cout << "WARNING !!! This is already there ... " << cachedIndex << " " << index << " " << std::endl;
	}
      }


      if (cachedIndex != index) {
	recursiveDaughters(index, rank+1, src, allIndices, pdgs, layers, ppt, peta, pphi, verbose);
      }
    }
  }
}

std::tuple<Bool_t, RefCountedKinematicParticle, RefCountedKinematicVertex, RefCountedKinematicTree> helper::KinematicFit(std::vector<RefCountedKinematicParticle> particles, Float_t constrain_mass, Float_t constrain_error){
  
  //creating the vertex fitter
  KinematicParticleVertexFitter kpvFitter;
   
  //reconstructing a J/Psi decay
  RefCountedKinematicTree tree = kpvFitter.fit(particles);
  RefCountedKinematicParticle part; // = tree->currentParticle();
  RefCountedKinematicVertex vertex; // = tree->currentDecayVertex();

  if(!tree->isEmpty() && tree->isValid() && tree->isConsistent()){

    //creating the particle fitter
    KinematicParticleFitter csFitter;
    
    // creating the constraint

    if(constrain_mass!=-1){
      //      std::cout << "Constrained fit with mass = " << constrain_mass << " error = " <<  constrain_error << std::endl;
      KinematicConstraint* constraint = new MassKinematicConstraint(constrain_mass, constrain_error);
      //the constrained fit
      tree = csFitter.fit(constraint, tree);
    } //else{
      //      std::cout << "No mass constrained fit" << std::endl;
    //    }


    //getting the J/Psi KinematicParticle
    //    std::cout <<"check" <<  tree->isEmpty() << std::endl;
    tree->movePointerToTheTop();
    part = tree->currentParticle();

    if(part->currentState().isValid()){
    
      vertex = tree->currentDecayVertex();

      if(vertex->vertexIsValid()){
      
	if(TMath::Prob(vertex->chiSquared(), vertex->degreesOfFreedom()) > 0){

	  return std::forward_as_tuple(true, part, vertex, tree);

	}
      }
    }
  }

  
  return std::forward_as_tuple(false, part, vertex, tree);

}


bool helper::genInfo::accept(const reco::Candidate &c, const list<const reco::Candidate *> &skip) const {
  if (find(skip.begin(), skip.end(), &c) != skip.end())
    return false;
  return select(c);
}


bool helper::genInfo::accept(const reco::Candidate &c /*, std::vector<int>& status_*/) const {
  std::vector<int> status_ = {1, 2, 4}; // Put here status codes that one wants to have displayed in the decay tree 
  if (status_.empty())
    return true;
  return find(status_.begin(), status_.end(), c.status()) != status_.end();
}


bool helper::genInfo::select(const reco::Candidate &c) const { return (true || (c.status() == 2) || (c.status() == 1)); /*((c.status() > 70) && (c.status() < 90)); /*true; /*c.status() == 3;*/ }

bool helper::genInfo::hasValidDaughters(const reco::Candidate &c) const {
  size_t ndau = c.numberOfDaughters();
  for (size_t i = 0; i < ndau; ++i)
    if (select(*c.daughter(i)))
      return true;
  return false;
}

void helper::genInfo::printDecayRecursive(const reco::Candidate* p) 
{
  for (unsigned int i=0; i<p->numberOfDaughters(); i++) 
  {
    std::cout << p->daughter(i)->pdgId() << " (" << p->daughter(i)->status() << ") {";
    printDecayRecursive(p->daughter(i)); 
    std::cout << "} ";  
  }
}


std::string helper::genInfo::getGeneratedDecay(const edm::Handle<reco::GenParticleCollection > particles, const edm::ESHandle<ParticleDataTable> particleDataHandle) {
  std::stringstream outstream;
  //pdt_ = particleDataHandle;
  list<const reco::Candidate *> skip;
  vector<const reco::Candidate *> nodes, moms;
  std::vector<std::string> decaystrings; 
  for (reco::GenParticleCollection::const_iterator p = particles->begin(); p != particles->end(); ++p) {
    //std::cout << getParticleName(p->pdgId(), particleDataHandle) << " (" << p->status() << ")" << " "; 
    //std::cout << "{" << p->numberOfMothers() << "} "; 

    //skip.push_back(&*p); 
    //nodes.push_back(&*p); 

    //(std::cout << getParticleName(p->pdgId(), particleDataHandle) << std::endl; ; 
    if (accept(*p)) {
      if (p->mother() == nullptr) {
        if (p->status() == 4) 
        {
          decaystrings.push_back(printDecay(*p, "", particleDataHandle)); 
          //std::cout << "-- decay tree: --" << std::endl;
          //std::cout << printDecay(*p, "", particleDataHandle);
          //std::cout << "OneLineDecay: " << decay(*p, skip, particleDataHandle) << std::endl; // Almost working
          //moms.push_back(&*p); 
          //skip.remove(&*p); 
          //nodes.erase(std::remove(nodes.begin(), nodes.end(), &*p), nodes.end()); 
        }
      }
    }

    /*if (p->numberOfMothers() > 1) {
      //if (p->status()==4) 
      {
        skip.push_back(&*p);
        nodes.push_back(&*p);
        for (size_t j = 0; j < p->numberOfMothers(); ++j) {
          const reco::Candidate *mom = p->mother(j);
          const reco::Candidate *grandMom;
          while ((grandMom = mom->mother()) != nullptr)
            mom = grandMom;
          if (mom) {
            skip.remove(&*p); 
            nodes.erase(std::remove(nodes.begin(), nodes.end(), &*p), nodes.end()); 
            moms.push_back(mom);
          }
        }
      }
    }*/
    
    /*if (p->status()==73) 
    {
      std::cout << p->numberOfMothers() << " ("; 
      for (unsigned int i=0; i<p->numberOfMothers(); i++) {
        std::cout << p->mother(i)->pdgId() << ", " << p->mother(i)->status() << " "; 
      }
      std::cout << " ) "; 
      printDecayRecursive(&*p); 
    }
    skip.push_back(&*p);
    nodes.push_back(&*p);
    if (p->status()==4) 
    { 
      moms.push_back(&*p);
      
    }*/

    /*if (p->numberOfMothers() > 1) {
      std::cout << p->pdgId() << " (" << p->status() << ")" << " "; 
      //std::cout << p->numberOfMothers() << std::endl; 
      if (select(*p)) {
        std::cout << "() "; 
        skip.push_back(&*p);
        nodes.push_back(&*p);
        for (size_t j = 0; j < p->numberOfMothers(); ++j) {
          std::cout << "{" << p->numberOfMothers() << "} "; 
          const reco::Candidate *mom = p->mother(j);
          assert(mom); 
          const reco::Candidate *grandMom;
          while ((grandMom = mom->mother()) != nullptr)
            mom = grandMom;
          if (select(*mom)) {
            moms.push_back(mom);
          }
        }
      }
    }*/
  }
  // for (reco::GenParticleCollection::const_iterator p = particles->begin(); p != particles->end(); ++p) {
  //   //std::cout << p->pdgId() << " (" << p->status() << ")" << " "; 
  //   //std::cout << "{" << p->numberOfMothers() << "} "; 

  //   //(std::cout << getParticleName(p->pdgId(), particleDataHandle) << std::endl; ; 
  //   if (accept(*p)) {
  //     if (p->mother() == nullptr) {
  //       if (p->status() == 4) 
  //       {
  //         std::cout << "OneLineDecay: " << decay(*p, skip, particleDataHandle) << std::endl; 
  //       }
  //     }
  //   }
  // }
  //outstream << "-- decay: --" << std::endl;
  /*if (!moms.empty()) {
    if (moms.size() > 1)
      for (size_t m = 0; m < moms.size(); ++m) {
        std::string dec = decay(*moms[m], skip, particleDataHandle);
        if (!dec.empty())
          outstream << "{ " << dec << " } ";
      }
    else
      outstream << decay(*moms[0], skip, particleDataHandle);
  }
  //std::cout << outstream.str() << std::endl; 
  std::cout << moms.size() << std::endl; 
  if (!nodes.empty()) {
    outstream << "-> ";
    if (nodes.size() > 1) {
      for (size_t n = 0; n < nodes.size(); ++n) {
        skip.remove(nodes[n]);
        std::string dec = decay(*nodes[n], skip, particleDataHandle);
        if (!dec.empty()) {
          if (dec.find("->", 0) != std::string::npos)
            outstream << " ( " << dec << " )";
          else
            outstream << " " << dec;
        }
      }
    } else {
      skip.remove(nodes[0]);
      outstream << decay(*nodes[0], skip, particleDataHandle);
    }
  }
  outstream << std::endl;*/

  assert(decaystrings.size()==2); 
  //std::cout << decaystrings.at(0) << std::endl << decaystrings.at(1) << std::endl; 
  std::string finalstring; 
  if ((decaystrings.at(0).find(decaystrings.at(1)) != std::string::npos)) // The second string is contained in the first one 
  {
    finalstring = decaystrings.at(0); 
  }
  else if ((decaystrings.at(1).find(decaystrings.at(0)) != std::string::npos)) // The first string is contained in the second one 
  {
    finalstring = decaystrings.at(1); 
  }
  else // Probably not hard scrattering, each proton gives something different (or has different ISR)
  {
    finalstring = decaystrings.at(0)+"\n"+decaystrings.at(1)+"\n"; 
  }
  //std::cout << (decaystrings.at(0).empty() && decaystrings.at(1).empty()) << (decaystrings.at(0).find(decaystrings.at(1)) != std::string::npos) << (decaystrings.at(1).find(decaystrings.at(0)) != std::string::npos); 
  //assert((decaystrings.at(0).empty() && decaystrings.at(1).empty()) || (decaystrings.at(0).find(decaystrings.at(1)) != std::string::npos) || (decaystrings.at(1).find(decaystrings.at(0)) != std::string::npos)); 

  return finalstring; //outstream.str()
}

std::string helper::genInfo::printP4(const reco::Candidate &c) const { // not working 
  std::stringstream cout;
  if (printP4_)
    cout << " (" << c.px() << ", " << c.py() << ", " << c.pz() << "; " << c.energy() << ")";
  if (printPtEtaPhi_)
    cout << " [" << c.pt() << ": " << c.eta() << ", " << c.phi() << "]";
  if (printVertex_)
    cout << " {" << c.vx() << ", " << c.vy() << ", " << c.vz() << "}";
  return cout.str();
}


void helper::genInfo::printInfo(const reco::Candidate &c) const { // not working
  if (printP4_)
    cout << " (" << c.px() << ", " << c.py() << ", " << c.pz() << "; " << c.energy() << ")";
  if (printPtEtaPhi_)
    cout << " [" << c.pt() << ": " << c.eta() << ", " << c.phi() << "]";
  if (printVertex_)
    cout << " {" << c.vx() << ", " << c.vy() << ", " << c.vz() << "}";
  if (printStatus_)
    cout << "{status: " << c.status() << "}";
  /*if (printIndex_) {
    int idx = -1;
    vector<const reco::Candidate *>::const_iterator found = find(cands_.begin(), cands_.end(), &c);
    if (found != cands_.end()) {
      idx = found - cands_.begin();
      cout << " <idx: " << idx << ">";
    }
  }*/
}

std::string helper::genInfo::decay(const reco::Candidate &c, list<const reco::Candidate *> &skip, const edm::ESHandle<ParticleDataTable> particleDataHandle) const {
  std::string out;
  if (find(skip.begin(), skip.end(), &c) != skip.end())
    return out;
  skip.push_back(&c);

  int id = c.pdgId();
  out += getParticleName(id, particleDataHandle);

  size_t validDau = 0, ndau = c.numberOfDaughters();
  for (size_t i = 0; i < ndau; ++i)
    if (accept(*c.daughter(i)))
      ++validDau;
  if (validDau == 0)
    return out;

  out += " ->";

  for (size_t i = 0; i < ndau; ++i) {
    const reco::Candidate *d = c.daughter(i);
    //skip.remove(d);
    if (accept(*d, skip)) {
      string dec = decay(*d, skip, particleDataHandle);
      if (dec.find("->", 0) != string::npos)
        out += (" ( " + dec + " )");
      else
        out += (" " + dec);
    }
  }
  return out;
}


std::string helper::genInfo::getParticleName(int id, const edm::ESHandle<ParticleDataTable> particleDataHandle) { // Works
  const ParticleData *pd = particleDataHandle->particle(id);
  std::ostringstream ss;
  if (!pd) 
  { 
    ss << "P" << id;
  } 
  else
  {
    std::string name = pd->name(); 
    std::string output = (name.size()>0) ? name : std::to_string(id); 
    std::cout << output << std::endl; 
    ss << output;
  }
  return ss.str();
}


std::string helper::genInfo::printDecay(const reco::Candidate &c, const std::string &pre, const edm::ESHandle<ParticleDataTable> particleDataHandle) const {
  std::stringstream outstream;
  outstream << getParticleName(c.pdgId(), particleDataHandle);
  //printInfo(c);
  outstream << std::endl;

  size_t ndau = c.numberOfDaughters(), validDau = 0;
  for (size_t i = 0; i < ndau; ++i)
    if (accept(*c.daughter(i)))
      ++validDau;
  if (validDau == 0)
    return outstream.str();

  bool lastLevel = true;
  for (size_t i = 0; i < ndau; ++i) {
    if (hasValidDaughters(*c.daughter(i))) {
      lastLevel = false;
      break;
    }
  }

  if (lastLevel) {
    outstream << pre << "+-> ";
    size_t vd = 0;
    for (size_t i = 0; i < ndau; ++i) {
      const reco::Candidate *d = c.daughter(i);
      if (accept(*d)) {
        outstream << getParticleName(d->pdgId(), particleDataHandle);
        //printInfo(*d);
        if (vd != validDau - 1)
          outstream << " ";
        vd++;
      }
    }
    outstream << endl;
    return outstream.str();
  }

  for (size_t i = 0; i < ndau; ++i) {
    const reco::Candidate *d = c.daughter(i);
    assert(d != nullptr);
    if (accept(*d)) {
      outstream << pre << "+-> ";
      std::string prepre(pre);
      if (i == ndau - 1)
        prepre += "    ";
      else
        prepre += "|   ";
      outstream << printDecay(*d, prepre, particleDataHandle);
    }
  }
  return outstream.str(); 
}


bool helper::basicPFcut(pat::PackedCandidate pf){
  if(pf.pt() < 0.5) return false;
  if(!pf.hasTrackDetails()) return false;
  
  // use the PF candidates that come from closestVertex    
  //  Float_t precut_dz = pf.vz() - closestVertex.position().z();
  //  if(TMath::Abs(precut_dz) > c_dz) return false;
  
  Bool_t hpflag = pf.trackHighPurity();
  if(!hpflag) return false;
  if(pf.pseudoTrack().hitPattern().numberOfValidPixelHits() < 0) return false;
  if(pf.pseudoTrack().hitPattern().numberOfValidHits() < 3) return false;
  if(pf.pseudoTrack().normalizedChi2() > 100) return false;
  
  if(TMath::Abs(pf.pdgId())!=211) return false; 
  if(TMath::Abs(pf.eta()) > 2.5) return false; 

  return true;

}

