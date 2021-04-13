

#include "../interface/MyStruct.h"
#include "RecoVertex/KinematicFit/interface/KinematicParticleVertexFitter.h"
#include "RecoVertex/VertexTools/interface/VertexDistance3D.h"
#include "TrackingTools/IPTools/interface/IPTools.h"
#include "RecoVertex/VertexPrimitives/interface/ConvertToFromReco.h"



void Candidate::calculateIPvariables(const AnalyticalImpactPointExtrapolator& extrapolator,
    const reco::Vertex& wrtVertex)
{

    TrajectoryStateOnSurface tsos = extrapolator.extrapolate(particle->currentState().freeTrajectoryState(), RecoVertex::convertPos(wrtVertex.position()));


    VertexDistance3D a3d;

    std::pair<bool,Measurement1D> currentIp = IPTools::signedDecayLength3D(tsos, GlobalVector(0,0,1), wrtVertex);
    std::pair<bool,Measurement1D> cur3DIP = IPTools::absoluteImpactParameter(tsos, wrtVertex, a3d);

    // flight length
    fl3d = a3d.distance(wrtVertex, vertex->vertexState()).value();
    Float_t fl3de = a3d.distance(wrtVertex, vertex->vertexState()).error();

    if(fl3de!=0) fls3d = fl3d/fl3de;
    else fls3d = -999.; 

    // longitudinal impact parameters
    lip = currentIp.second.value();
    Float_t lipe = currentIp.second.error();

    if(lipe!=0) lips = lip/lipe;
    else lips = -999.;

    // impact parameter to the PV
    pvip = cur3DIP.second.value();
    Float_t pvipe = cur3DIP.second.error();

    if(pvipe!=0) pvips=pvip/pvipe;
    else pvips=-999.;

    // opening angle
    const TVector3 plab = TVector3(particle->currentState().globalMomentum().x(),
    particle->currentState().globalMomentum().y(),
    particle->currentState().globalMomentum().z());

    const TVector3 tv3diff = TVector3(vertex->vertexState().position().x() - wrtVertex.position().x(),
        vertex->vertexState().position().y() - wrtVertex.position().y(),
        vertex->vertexState().position().z() - wrtVertex.position().z());

    if(plab.Mag() != 0. && tv3diff.Mag()!=0)
    {
        alpha = plab.Dot(tv3diff) / (plab.Mag() * tv3diff.Mag());
    }
    else 
    {
        alpha = -999.; 
    }

    //cand = {lip, lips, pvip, pvips, fl3d, fls3d, alpha};

}

