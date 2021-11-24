

#include "../interface/MyStruct.h"
#include "RecoVertex/KinematicFit/interface/KinematicParticleVertexFitter.h"
#include "RecoVertex/VertexTools/interface/VertexDistance3D.h"
#include "TrackingTools/IPTools/interface/IPTools.h"
#include "RecoVertex/VertexPrimitives/interface/ConvertToFromReco.h"



bool Candidate::calculateIPvariables(const AnalyticalImpactPointExtrapolator& extrapolator,
    const reco::Vertex& wrtVertex, CutFlow* cutflow) 
{

    TrajectoryStateOnSurface tsos = extrapolator.extrapolate(particle->currentState().freeTrajectoryState(), RecoVertex::convertPos(wrtVertex.position()));


    VertexDistance3D a3d;

    std::pair<bool,Measurement1D> currentZIp = IPTools::signedDecayLength3D(tsos, GlobalVector(0,0,1), wrtVertex); // TODO: is this along z direction
    std::pair<bool,Measurement1D> ZIP = IPTools::signedDecayLength3D(particle->refittedTransientTrack(), GlobalVector(0,0,1), wrtVertex); // does the same
    std::pair<bool,Measurement1D> cur3DIP = IPTools::absoluteImpactParameter(tsos, wrtVertex, a3d);
    std::pair<bool,Measurement1D> nominal3DIP = IPTools::absoluteImpactParameter3D(particle->refittedTransientTrack(), wrtVertex); // does the same 

    //std::cout << "Vertex stats candidate type: " << candidateType << std::endl; 

    bool ifail = false, pointErrorOdd = false, vertexErrorOdd = false; 

    if (cutflow) 
    {
        AlgebraicSymMatrix33 refPointErr = tsos.cartesianError().position().matrix(); //RecoVertex::convertError(tsos.cartesianError().position()).matrix()
        AlgebraicSymMatrix33 vertexPositionErr = vertex->vertexState().error().matrix(); //RecoVertex::convertError(vertex->vertexState().error()).matrix()

        pointErrorOdd = !refPointErr.InvertChol(); 
        vertexErrorOdd = !vertexPositionErr.InvertChol(); 

        AlgebraicSymMatrix33 error = refPointErr + vertexPositionErr;
        ifail = !error.InvertChol();

        cutflow->Increment("Total"); 
        std::cout << "Vertex stats: total" << std::endl; 
        if (ifail) {
            cutflow->Increment("comb err not pos def"); 
            std::cout << "Vertex stats: comb" << std::endl; 
        }
        if (vertexErrorOdd) cutflow->Increment("vertex err not pos def"); 
        if (pointErrorOdd) cutflow->Increment("point err not pos def"); 
    }

    // flight length
    fl3d = a3d.distance(wrtVertex, vertex->vertexState()).value(); // Why not static? 
    Float_t fl3de = a3d.distance(wrtVertex, vertex->vertexState()).error();

    if(fl3de!=0) fls3d = fl3d/fl3de;
    else fls3d = -999.; 

    // longitudinal impact parameters
    lip = currentZIp.second.value();

    if(currentZIp.second.error()!=0) lips = currentZIp.second.significance();
    else lips = -999.;

    // impact parameter to the PV
    pvip = cur3DIP.second.value();

    if(cur3DIP.second.error()!=0) pvips=cur3DIP.second.significance(); 
    else pvips=-999.; 

    // opening angle
    const TVector3 plab = TVector3(particle->currentState().globalMomentum().x(),
    particle->currentState().globalMomentum().y(),
    particle->currentState().globalMomentum().z());

    const TVector3 flightlength = TVector3(vertex->vertexState().position().x() - wrtVertex.position().x(),
        vertex->vertexState().position().y() - wrtVertex.position().y(),
        vertex->vertexState().position().z() - wrtVertex.position().z());

    if(plab.Mag() != 0. && flightlength.Mag()!=0)
    {
        alpha = plab.Dot(flightlength) / (plab.Mag() * flightlength.Mag());
    }
    else 
    {
        alpha = -999.; 
    }

    //cand = {lip, lips, pvip, pvips, fl3d, fls3d, alpha};

    return (ifail || pointErrorOdd || vertexErrorOdd); 

}

