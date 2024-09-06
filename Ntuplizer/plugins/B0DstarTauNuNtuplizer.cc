
#include "../interface/B0DstarTauNuNtuplizer.h"
#include "PhysicsTools/HepMCCandAlgos/interface/GenParticlesHelper.h"
#include <typeinfo>
#include <fstream>


typedef ROOT::Math::PositionVector3D<ROOT::Math::Cartesian3D<double> > Point;


//===================================================================================================================
B0DstarTauNuNtuplizer::B0DstarTauNuNtuplizer(edm::EDGetTokenT<pat::MuonCollection> muonToken,
    edm::EDGetTokenT<reco::VertexCollection> verticeToken,
    edm::EDGetTokenT<reco::BeamSpot> bsToken,
    edm::EDGetTokenT<pat::PackedCandidateCollection> packedpfcandidatesToken,
    edm::EDGetTokenT<pat::PackedCandidateCollection> losttrackToken,
    edm::EDGetTokenT<pat::ElectronCollection> electronToken,
    edm::EDGetTokenT<edm::TriggerResults> triggertoken,
    edm::EDGetTokenT<pat::TriggerObjectStandAloneCollection> triggerobject,
    edm::EDGetTokenT<reco::GenParticleCollection> genptoken,
    edm::EDGetTokenT<pat::PackedGenParticleCollection> packedgenParticlesToken,
    edm::EDGetTokenT<std::vector<reco::GenJet>> genttoken,
    edm::ESGetToken<ParticleDataTable, edm::DefaultRecord> pdtToken,
    std::map<std::string,
    bool>& runFlags,
    std::map<std::string,
    double>& runValues,
    std::map<std::string,
    std::string>& runStrings,
    NtupleBranches* nBranches)
    : CandidateNtuplizer(nBranches)
    , muonToken_(muonToken)
    , verticeToken_(verticeToken)
    , bsToken_(bsToken)
    , packedpfcandidatesToken_(packedpfcandidatesToken)
    , losttrackToken_(losttrackToken)
    , electronToken_(electronToken)
    , HLTtriggersToken_(triggertoken)
    , triggerObjects_(triggerobject)
    , genParticlesToken_(genptoken)
    , packedgenParticlesToken_(packedgenParticlesToken)
    , genTauToken_(genttoken)
    , particleDataToken(pdtToken)
    , dzThres(runValues["dzcut"])
    , flightSigThres(runValues["fsigcut"])
    , c_vprob(runValues["vprobcut"])
    , flightSigThresTau(runValues["fsigThresTau"])
    , vprobThresTau(runValues["vprobThresTau"])
    , c_dnn(runValues["dnncut"])
    , D0MassWindow(runValues["D0MW"])
    , DstarMassWindow(runValues["DstarMW"])
    , fTauCharge(runValues["tauCharge"])
    , displayMCstats(true)
    , sample(runStrings["sample"])
    , isMC(runFlags["runOnMC"]) // Is set in Ntuplizer constructor according to sample
    , useDNN_(runFlags["useDNN"])
    , tauonly(runFlags["useGenDstar"])
    , wrongSign(runFlags["wrongSign"])
    , dnnfile_(runStrings["dnnfile"])
    , verbosity(runValues["verbosity"])
{

    std::cout << "UseDNN = " << useDNN_ << std::endl;
    std::cout << "DNN file =" << dnnfile_ << std::endl;
    std::cout << "Confirm (dzcut, fsigcut, vprobcut) = " << dzThres << " " << flightSigThres << " " << c_vprob << " " << c_dnn<< std::endl;

    debug = false; 

    // Empty file 
    std::ofstream outputfile; 
    outputfile.open(genmatchoutputname);
    outputfile.close(); 

    myGenInfo = new helper::genInfo(); 

    std::cout << "Wrong sign status: " << wrongSign << ", " << isMC << std::endl; 

    if(useDNN_)
    {
    //    std::string dnnfilepath = "EXOVVNtuplizerRunII/Ntuplizer/" + dnnfile_;
    //    //TFile * dnnfile = new TFile((TString)dnnfile_);
    //    std::cout << "dnn file input = " << edm::FileInPath(dnnfilepath).fullPath() << std::endl;
    //    TFile * dnnfile = new TFile((TString)edm::FileInPath(dnnfilepath).fullPath());
    //    TTree *tree = (TTree*) dnnfile->Get("tree");
    //
    //
    //    Float_t index[50];
    //    Float_t dnn[50];
    //    Float_t match[7];
    //
    //    tree->SetBranchAddress("idx",&index);
    //    tree->SetBranchAddress("DNN",&dnn);
    //    tree->SetBranchAddress("match",&match);
    //
    //
    //    for(int ii=0; ii < tree->GetEntries(); ii++){
    //
    //      Long64_t tentry = tree->LoadTree(ii);
    //      tree->GetEntry(tentry);
    //
    //      std::vector<Int_t> vecidx;
    //      std::vector<Float_t> vecval;
    //
    //      for(int jj=0; jj < 50; jj++){
    //
    //	if(index[jj]!=-99){
    //
    //	  if(dnn[jj] > c_dnn){
    //
    //	    vecidx.push_back((int)index[jj]);
    //	    vecval.push_back(dnn[jj]);
    //
    //	  }
    //
    //	}
    //      }
    //
    //      //      std::cout << "registered: " <<(Int_t)match[0] << " " << (Float_t)match[1] << " " << (Float_t)match[2] << " " << (Float_t)match[3] << " " << vecidx.size() << " " << vecval.size() << std::endl;
    //      DNNidx[std::make_tuple((Int_t)match[0], (Float_t)match[1], (Float_t)match[2], (Float_t)match[3])] = vecidx;
    //      DNNval[std::make_tuple((Int_t)match[0], (Float_t)match[1], (Float_t)match[2], (Float_t)match[3])] = vecval;
    //    }
    //
    //    std::cout << tree->GetEntries() << " events read from DNN files" << std::endl;
    //  }

    if (useDNN_) 
    {
        std::string dnnfilepath = edm::FileInPath("EXOVVNtuplizerRunII/Ntuplizer/" +  dnnfile_).fullPath(); 

        std::cout << "dnn file path = " << dnnfilepath << std::endl;
        //    std::replace(dnnfilepath.begin(), dnnfilepath.end(), "D", "");    

        std::string tbr = "DUMMY";  // to be replaced   

        auto pos = dnnfilepath.find(tbr);
        auto len = tbr.length();    

        if (pos != std::string::npos)
        {
          dnnfilepath.replace(pos, len, ""); // s == "a|b"
        }
        std::cout << "dnn file dir. = " << dnnfilepath << std::endl;    
    

        graphDef = tensorflow::loadMetaGraph(dnnfilepath);
        session = tensorflow::createSession(graphDef, dnnfilepath);
        //    graphDef = tensorflow::loadMetaGraph(edm::FileInPath(dnnfilepath).fullPath());
        //    session = tensorflow::createSession(graphDef, edm::FileInPath(dnnfilepath).fullPath());   

        data = tensorflow::Tensor(tensorflow::DT_FLOAT, { batchsize, numberofDNN, 13 }); // single batch of dimension 10
        label = tensorflow::Tensor(tensorflow::DT_INT32, { batchsize, numberofDNN});
        //add_global = tensorflow::Tensor(tensorflow::DT_FLOAT, { 1, 2 });
        isTraining = tensorflow::Tensor(tensorflow::DT_BOOL, tensorflow::TensorShape());
        norm = tensorflow::Tensor(tensorflow::DT_FLOAT, { 1, numberofDNN });    

        dnndebugfile.open("./dnndebug.txt"); 
        dnnresponsefile.open("./dnnresponse.txt"); 

        //  for (size_t i = 0; i < 10; i++) input.matrix<float>()(0, i) = float(i);

    }



  }

}

//===================================================================================================================
B0DstarTauNuNtuplizer::~B0DstarTauNuNtuplizer( void )
{
	if (useDNN_) 
    {
        tensorflow::closeSession(session); 
        delete graphDef; 
    }

    delete myGenInfo; 

    dnndebugfile.close(); 
    dnnresponsefile.close(); 

}


Int_t B0DstarTauNuNtuplizer::decaymode_id(std::string str)
{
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


TVector3 B0DstarTauNuNtuplizer::getVertex(const reco::GenParticle& part)
{
    return TVector3(part.vx(),part.vy(),part.vz());
}

float B0DstarTauNuNtuplizer::MuonPFIso(pat::Muon muon)
{
    float sumChargedHadronPt = muon.pfIsolationR04().sumChargedHadronPt;
    float sumNeutralHadronEt = muon.pfIsolationR04().sumNeutralHadronEt;
    float sumPhotonEt = muon.pfIsolationR04().sumPhotonEt;
    float sumPUPt = muon.pfIsolationR04().sumPUPt;
    float iso = (sumChargedHadronPt + std::max( 0. ,sumNeutralHadronEt + sumPhotonEt - 0.5 * sumPUPt));// / muon.pt()

    return iso;
}




Float_t B0DstarTauNuNtuplizer::getMaxDoca(std::vector<RefCountedKinematicParticle> &kinParticles)
{
    double maxDoca = -1.0;

    TwoTrackMinimumDistance md;
    std::vector<RefCountedKinematicParticle>::iterator in_it, out_it;

    for (out_it = kinParticles.begin(); out_it != kinParticles.end(); ++out_it)
    {
        for (in_it = out_it + 1; in_it != kinParticles.end(); ++in_it)
        {
            md.calculate((*out_it)->currentState().freeTrajectoryState(),(*in_it)->currentState().freeTrajectoryState());
            if (md.distance() > maxDoca) maxDoca = md.distance();
        }
    }

    return maxDoca;
}



Float_t B0DstarTauNuNtuplizer::getMinDoca(std::vector<RefCountedKinematicParticle> &kinParticles)
{
    double minDoca = 99999.9;

    TwoTrackMinimumDistance md;
    unsigned j,k,n;

    n = kinParticles.size();
    for (j = 0; j < n; j++)
    {
        for (k = j+1; k < n; k++)
        {
            md.calculate(kinParticles[j]->currentState().freeTrajectoryState(),kinParticles[k]->currentState().freeTrajectoryState());
            if (md.distance() < minDoca) minDoca = md.distance();
        }
    }

    return minDoca;
}




std::tuple<Float_t, TransientVertex> B0DstarTauNuNtuplizer::vertexProb( const std::vector<reco::TransientTrack>& tracks)
{
    Float_t vprob = -1;

    KalmanVertexFitter kalman_fitter;
    TransientVertex vertex;

    try
    {
        vertex = kalman_fitter.vertex(tracks);
    }
    catch(std::exception e)
    {
        if (verbosity >= verbosityLevel::exception) std::cout << "No vertex found ... return" << std::endl;
        return std::forward_as_tuple(-9, vertex);
    }

    if(vertex.isValid())
    {
        vprob =  TMath::Prob(vertex.totalChiSquared(), vertex.degreesOfFreedom());

    //    vx = vertex.position().x();
    //    vy = vertex.position().y();
    //    vz = vertex.position().z();

        return std::forward_as_tuple(vprob, vertex);

    }
    else
    {
        return std::forward_as_tuple(-9, vertex);
    }
}


//adapt absoluteImpactParameter functionality for RefCountedKinematicVertex
std::pair<bool, Measurement1D> B0DstarTauNuNtuplizer::absoluteImpactParameter(const TrajectoryStateOnSurface& tsos,
    const RefCountedKinematicVertex& vertex,
    VertexDistance& distanceComputer)
{
    if (!tsos.isValid())
    {
        return std::pair<bool, Measurement1D>(false, Measurement1D(0., 0.));
    }
    GlobalPoint refPoint = tsos.globalPosition();
    GlobalError refPointErr = tsos.cartesianError().position();
    GlobalPoint vertexPosition = vertex->vertexState().position();
    GlobalError vertexPositionErr = RecoVertex::convertError(vertex->vertexState().error());

    return std::pair<bool, Measurement1D>(true, distanceComputer.distance(VertexState(vertexPosition, vertexPositionErr), VertexState(refPoint, refPointErr)));
}




void B0DstarTauNuNtuplizer::calculateIPvariables(Candidate& cand, 
    const AnalyticalImpactPointExtrapolator& extrapolator,
    const reco::Vertex& wrtVertex)
{

    TrajectoryStateOnSurface tsos = extrapolator.extrapolate(cand.particle->currentState().freeTrajectoryState(), RecoVertex::convertPos(wrtVertex.position()));


    VertexDistance3D a3d;

    std::pair<bool,Measurement1D> currentIp = IPTools::signedDecayLength3D(tsos, GlobalVector(0,0,1), wrtVertex);
    std::pair<bool,Measurement1D> cur3DIP = IPTools::absoluteImpactParameter(tsos, wrtVertex, a3d);

    // flight length
    cand.setFL(a3d.distance(wrtVertex, cand.vertex->vertexState()).value());
    Float_t fl3de = a3d.distance(wrtVertex, cand.vertex->vertexState()).error();

    if(fl3de!=0) cand.setFLsig(cand.FL()/fl3de);
    else cand.setFLsig(-999.); 

    // longitudinal impact parameters
    cand.setLIP(currentIp.second.value());
    Float_t lipe = currentIp.second.error();

    if(lipe!=0) cand.setLIPsig(cand.LIP()/lipe);
    else cand.setLIPsig(-999.);

    // impact parameter to the PV
    cand.setPVIP(cur3DIP.second.value());
    Float_t pvipe = cur3DIP.second.error();

    if(pvipe!=0) cand.setPVIPsig(cand.PVIP()/pvipe);
    else cand.setPVIPsig(-999.);

    // opening angle
    const TVector3 plab = TVector3(cand.particle->currentState().globalMomentum().x(),
    cand.particle->currentState().globalMomentum().y(),
    cand.particle->currentState().globalMomentum().z());

    const TVector3 tv3diff = TVector3(cand.vertex->vertexState().position().x() - wrtVertex.position().x(),
        cand.vertex->vertexState().position().y() - wrtVertex.position().y(),
        cand.vertex->vertexState().position().z() - wrtVertex.position().z());

    if(plab.Mag2() != 0. && tv3diff.Mag2()!=0)
    {
        cand.setAlpha(plab.Dot(tv3diff) / (plab.Mag() * tv3diff.Mag()));
    }
    else 
    {
        cand.setAlpha(-999.); 
    }

    //cand = {lip, lips, pvip, pvips, fl3d, fls3d, alpha};

}


math::PtEtaPhiMLorentzVector B0DstarTauNuNtuplizer::daughter_p4(std::vector< RefCountedKinematicParticle > fitted_children, size_t i)
{
    const auto& state = fitted_children.at(i)->currentState();

    return math::PtEtaPhiMLorentzVector(
        state.globalMomentum().perp(),
        state.globalMomentum().eta(),
        state.globalMomentum().phi(),
        state.mass());
}

void atomicDbg(const std::string& message) 
{
    std::cout << "DBG: " << message << std::endl; 
}

void B0DstarTauNuNtuplizer::fillTauVariables(const std::vector<std::pair<TauCandidate, BCandidate> >& candidates, NtupleBranches& branches) 
{
    for (auto candidate : candidates) 
    {
        {   // Filling the tau vector branches
            auto obj = candidate.first; 

            #include "tauvfilling.gcf"
        }
        // And filling the B vector branches 
        {
            auto obj = candidate.second; 

            #include "Bvfilling.gcf"

        }
    }
}

void B0DstarTauNuNtuplizer::fillTauVariables(const TauCandidate& obj, NtupleBranches& branches) 
{
    #include "taufilling.gcf"
}

void B0DstarTauNuNtuplizer::fillBVariables(const BCandidate& obj, NtupleBranches& branches) 
{
    #include "Bfilling.gcf"
}

void B0DstarTauNuNtuplizer::fillD0Variables(const D0Candidate& obj, NtupleBranches& branches) 
{
    #include "D0filling.gcf"
}

void B0DstarTauNuNtuplizer::fillDstarVariables(const DstarCandidate& obj, NtupleBranches& branches) 
{
    fillD0Variables(obj.D0, branches); 

    #include "Dstarfilling.gcf"
}

bool B0DstarTauNuNtuplizer::checkTriggers(edm::Handle<edm::TriggerResults>& HLTtriggers, const edm::TriggerNames& trigNames, std::vector<std::string>& firedTriggerNames) 
{
    bool isTriggered = false;

    //    std::string finalTriggerFilterObjName="";

    for (unsigned int i = 0, n = HLTtriggers->size(); i < n; ++i) 
    {
        //if(trigNames.triggerName(i).find("HLT_DoubleMu4_JpsiTrk_Displaced_v")!= std::string::npos || trigNames.triggerName(i).find("HLT_Dimuon0_Jpsi3p5_Muon2_v")!= std::string::npos ){
   
    //     nBranches_->HLT_BPH_isFired[trigNames.triggerName(i)] = HLTtriggers->accept(i); // TODO: restore 
        if( //trigNames.triggerName(i).find("HLT_Mu8_IP3")!= std::string::npos || 
            //trigNames.triggerName(i).find("HLT_Mu8_IP5")!= std::string::npos || 
            //trigNames.triggerName(i).find("HLT_Mu8_IP6")!= std::string::npos || 
            //trigNames.triggerName(i).find("HLT_Mu8p5_IP3p5")!= std::string::npos || 
            //trigNames.triggerName(i).find("HLT_Mu9_IP4")!= std::string::npos || 
            //trigNames.triggerName(i).find("HLT_Mu9_IP5")!= std::string::npos || 
            trigNames.triggerName(i).find("HLT_Mu9_IP6")!= std::string::npos //|| 
            //trigNames.triggerName(i).find("HLT_Mu10p5_IP3p5")!= std::string::npos || 
            //trigNames.triggerName(i).find("HLT_Mu12_IP6")!= std::string::npos || 
            //trigNames.triggerName(i).find("HLT_Mu7_IP4")!= std::string::npos
            )
        {
            nBranches_->HLT_BPH_isFired[trigNames.triggerName(i)] = HLTtriggers->accept(i);

            if(HLTtriggers->accept(i))
            {
                isTriggered = true;
            //  std::cout << "This trigger is fired:" << trigNames.triggerName(i) << std::endl;
                firedTriggerNames.push_back(trigNames.triggerName(i));
            //  finalTriggerFilterObjName="hltJpsiTkVertexFilter";
            //  std::cout << "firedTriggerNames = "  << firedTriggerNames << std::endl;
            }
        }

    }

    return isTriggered; 
}


void B0DstarTauNuNtuplizer::resetGenDecay() 
{
    genB0.clear(); 
    genDstar.clear(); 
    genD0.clear(); 
    genTau.clear(); 
    genPis.clear(); 
    genK.clear(); 
    genPi.clear(); 
    genTauPis.clear(); 
    genTauPi0.clear(); 
    genNu.clear(); 
    genNuBar.clear(); 
}


void B0DstarTauNuNtuplizer::doGenMatching(edm::Event const & event) 
{
    event.getByToken(genParticlesToken_ , genParticles_); 
    // For tau visible pT 
    event.getByToken(genTauToken_, genTaus_);

    numGenSigPerEvent = 0; 

    resetGenDecay(); 


    TLorentzVector genvis;

    for(unsigned p=0; p < genParticles_->size(); ++p)
    {
        std::stringstream genoutput; 
        std::stringstream generror; 
        bool discard = false; 
        Int_t n3prongTaus = 0; 

        Int_t nB0=0, nDstar=0, nD0=0, nTaus=0, nPis=0, nPi=0, nK=0, nTauPis=0, nNu=0, nNubar=0; 

        // For intermediate storage (while might still get discarded)
        const reco::GenParticle* localDstar, *localD0, *localTau, *localPis, *localPi, *localK, *localNu, *localNuBar; 
        std::vector<const reco::GenParticle*> localTauPis, localPi0; 

        const reco::GenParticle& particle = (*genParticles_)[p]; 
        if(TMath::Abs((*genParticles_)[p].pdgId())!=511) continue; // Select the B0 
        if(TMath::Abs((*genParticles_)[p].status())!=2) continue; // TODO: Do we want it to have decayed? yes presumably 

        nB0++; 
        
        Int_t nBdaughters = particle.numberOfDaughters(); 

        if (displayMCstats) genoutput << "\tB0 found with " << nBdaughters << " daughters and with mother " << (*genParticles_)[p].mother(0)->pdgId() << " and daughters: "; 
        for (int p=0; p<nBdaughters; p++) 
        {
            genoutput << particle.daughter(p)->pdgId() << " "; 
        } 
        genoutput << std::endl;

        // Loop over daughters 
        for (int j=0; j<nBdaughters; j++) 
        {
            const reco::GenParticle& daughter = *(static_cast<const reco::GenParticle*>(particle.daughter(j))); 
            Int_t nGrandDaughters = daughter.numberOfDaughters(); 

            genvis += convertLorentzVector(daughter.p4()); 

            if (TMath::Abs(daughter.pdgId()) == 413) 
            {
                if (displayMCstats) genoutput << "\t\tDstar found as daughter of a B0, with " << nGrandDaughters << " daughters: "; 
                for (int p=0; p<nGrandDaughters; p++) 
                {
                    genoutput << daughter.daughter(p)->pdgId() << " "; 
                } 
                genoutput << std::endl; 
                localDstar = &daughter; 
                nDstar++; 

                if (daughter.status() != 2) generror << "WARNING: not decayed (status=2) ! " << std::endl; 

                for (int k=0; k<nGrandDaughters; k++) 
                {
                    const reco::GenParticle& gdaughter = *(static_cast<const reco::GenParticle*>(daughter.daughter(k))); 
                    Int_t nGreatGrandDaughters = gdaughter.numberOfDaughters(); 
                    if (TMath::Abs(gdaughter.pdgId()) == 421) 
                    {
                        // The D0 
                        genoutput << "\t\t\tD0 found as daughter of a Dstar, with " << nGreatGrandDaughters << " daughters: ";
                        for (int p=0; p<nGreatGrandDaughters; p++) 
                        {
                            genoutput << gdaughter.daughter(p)->pdgId() << " "; 
                        } 
                        genoutput << std::endl; 
                        localD0 = &gdaughter; 
                        nD0++; 

                        if (gdaughter.status() != 2) generror << "WARNING: not decayed (status=2) ! " << std::endl; 

                        for (int n=0; n<nGreatGrandDaughters; n++) 
                        {
                            const reco::GenParticle& ggdaughter = *(static_cast<const reco::GenParticle*>(gdaughter.daughter(n))); 
                            if (TMath::Abs(ggdaughter.pdgId()) == 321) 
                            {
                                // The K , should not happen as K have pdgid of pi 
                                genoutput << "\t\t\t\tK found as daughter of a D0, with " << ggdaughter.numberOfDaughters() << " daughters. " << std::endl; 
                                if (ggdaughter.status() != 1) generror << "WARNING: not final state particle! " << std::endl; 
                                localK = &ggdaughter; // Treated the same way as pi in the reco
                                nK++; 
                            }
                            else if (TMath::Abs(ggdaughter.pdgId()) == 211) 
                            {
                                // The pi 
                                genoutput << "\t\t\t\tpi found as daughter of a D0, with " << ggdaughter.numberOfDaughters() << " daughters. " << std::endl; 
                                if (ggdaughter.status() != 1) generror << "WARNING: not final state particle! " << std::endl; 
                                localPi = &ggdaughter;
                                nPi++; 
                            }
                            else 
                            {
                                // Additional decay products 
                                generror << "WARNING: found additional daughter of D0, with PDGID " << ggdaughter.pdgId() << " and " << ggdaughter.numberOfDaughters() << " daughters. " << std::endl; 
                                discard = true; 
                            }
                        }
                        if ((nK != 1) || (nPi != 1)) discard = true; 

                    }
                    else if (TMath::Abs(gdaughter.pdgId()) == 211) 
                    {
                        // The slow pi  
                        genoutput << "\t\t\tpi found as daughter of a Dstar, with " << gdaughter.numberOfDaughters() << " daughters. " << std::endl; 
                        if (gdaughter.status() != 1) generror << "WARNING: not final state particle! " << std::endl; 
                        localPis = &gdaughter; 
                        nPis++; 
                    }
                    else 
                    {
                        // Additional decay products 
                        generror << "WARNING: found additional daughter of Dstar, with PDGID " << gdaughter.pdgId() << " and " << gdaughter.numberOfDaughters() << " daughters. " << std::endl; 
                        discard = true; 
                    }
                }
            }
            else if (TMath::Abs(daughter.pdgId()) == 15) 
            {
                // The tau
                genoutput << "\t\ttau found as daughter of a B0, with " << nGrandDaughters << " daughters: "; 
                for (int p=0; p<nGrandDaughters; p++) 
                {
                    genoutput << daughter.daughter(p)->pdgId() << " "; 
                } 
                genoutput << std::endl; 
                localTau = &daughter; 
                nTaus++; 

                if (daughter.status() != 2) generror << "WARNING: not decayed (status=2) ! " << std::endl; 

                // Reset the counter
                Int_t nTauPions = 0; 

                for (int k=0; k<nGrandDaughters; k++) 
                {
                    const reco::GenParticle& gdaughter = *(static_cast<const reco::GenParticle*>(daughter.daughter(k))); 
                    if ((TMath::Abs(gdaughter.pdgId()) == 13) or (TMath::Abs(gdaughter.pdgId()) == 13)) 
                    {
                        // In case the tau decays muonically, abort and discard 
                        discard = true; 
                        break; 
                    }

                    if (TMath::Abs(gdaughter.pdgId()) == 211) 
                    {
                        // A pi 
                        genoutput << "\t\t\tpi found as daughter of a tau, with " << gdaughter.numberOfDaughters() << " daughters. " << std::endl; 
                        if (gdaughter.status() != 1) generror << "WARNING: not final state particle! " << std::endl; 
                        nTauPions++; 
                        localTauPis.push_back(&gdaughter); 
                        nBranches_->gen_pi_eta.push_back(gdaughter.eta()); 
                        nTauPis++; 
                    }
                    else if (TMath::Abs(gdaughter.pdgId()) == 111)  
                    {
                        // A pi0 
                        genoutput << "\t\t\tpi0 found as daughter of a tau, with " << gdaughter.numberOfDaughters() << " daughters. " << std::endl; 
                        localPi0.push_back(&gdaughter); 
                        // Increment a pi0 counter 
                    }
                    else if (TMath::Abs(gdaughter.pdgId()) == 16) 
                    {
                        // The neutrino 
                        genoutput << "\t\t\tnu_tau found as daughter of a tau, with " << gdaughter.numberOfDaughters() << " daughters. " << std::endl; 
                        localNuBar = &gdaughter; 
                        nNubar++; 
                    }
                    else 
                    {
                        // Additional decay products 
                        generror << "WARNING: found additional daughter of tau, with PDGID " << gdaughter.pdgId() << " and " << gdaughter.numberOfDaughters() << " daughters. " << std::endl; 
                        //discard = true; 
                    }

                    
                }
                if (nTauPions == 3) n3prongTaus++; // TODO: Do we also want more than 3 pions? 
            }
            else if (TMath::Abs(daughter.pdgId()) == 16) 
            {
                // The neutrino
                genoutput << "\t\tnu_tau found as daughter of a B0, with " << nGrandDaughters << " daughters. " << std::endl; 
                if (daughter.status() != 2) generror << "WARNING: not decayed (status=2) ! " << std::endl; 
                localNu = &daughter; 
                nNu++; 
            }
            else 
            {
                // Additional decay products 
                generror << "WARNING: found additional daughter of B0, with PDGID " << daughter.pdgId() << " and " << daughter.numberOfDaughters() << " daughters. " << std::endl; 
                discard = true; 
            }
        }

        // If we don't have a single 3-prong tau we discard 
        //if (n3prongTaus != 1) discard = true; // TODO: decide if we want one or more 
        if (!((nB0>=1) && (nDstar==1) && (nD0==1) && (nK==1) && (nPi==1) && (nTaus==1) && (nPis==1))) discard = true; // && (nTauPis==3) && (nNu==1) && (nNubar==1)

        nBranches_->mcContainsSignal->Fill(!discard); 

        genoutput << "N 3 prong taus found: " << n3prongTaus << std::endl; 

        // If the event is valid, print out
        if (not discard) 
        {
            if (displayMCstats) std::cout << genoutput.str(); 
            if (displayMCstats) std::cerr << generror.str(); 
            // Output the content to a file
            if (debug) 
            {
                std::ofstream genmatchoutput; 
                genmatchoutput.open(genmatchoutputname, ios::app); 
                genmatchoutput << genoutput.str(); 
                genmatchoutput << generror.str(); 
                genmatchoutput.close(); 
            }

            genB0.push_back(&particle); 
            genDstar.push_back(localDstar); 
            genD0.push_back(localD0); 
            genTau.push_back(localTau); 
            genPis.push_back(localPis); 
            //genTauPis.push_back(localTauPis); 
            genPi.push_back(localPi); 
            genK.push_back(localK); 
            genNu.push_back(localNu); 
            genNuBar.push_back(localNuBar); 
            genTauPi0.push_back(localPi0); 

            numGenSigPerEvent++; 
        }
        genoutput.str(std::string()); 

        if (verbosity >= verbosityLevel::info) std::cout << "Number of generated signal in event: " << numGenSigPerEvent << std::endl; //TODO: remove 
        nBranches_->numGeneratedSignal = numGenSigPerEvent; 

        if (numGenSigPerEvent > 0) nBranches_->numgen->Fill(numGenSigPerEvent); 


        // calculate visible pt ...

        //if(nprong==2) isgen3 += 1;

        //////////////////////////
        // check decay mod. To do this, take matching with tau-genjet.
        //////////////////////////
        Float_t min_gendr = 999;
        //Int_t taugendm = -999;

        for(size_t i = 0; i < genTaus_->size(); ++ i)
        {
            const reco::GenJet & TauCand = (*genTaus_)[i];

            reco::Particle::LorentzVector visibleP4 = ((*genTaus_)[i]).p4();

            TLorentzVector visp4;
            visp4.SetPtEtaPhiM(visibleP4.pt(), visibleP4.eta(), visibleP4.phi(), visibleP4.mass());

            Float_t dRgen = genvis.DeltaR(visp4);

            if(dRgen < min_gendr && dRgen < 0.1)
            {
                min_gendr = dRgen;
                //taugendm = decaymode_id(JetMCTagUtils::genTauDecayMode(TauCand));
            }
        }


    }

}


void B0DstarTauNuNtuplizer::alternativeGenUnpacking(const edm::Event& event, const TString& sample) 
{
    event.getByToken(genParticlesToken_ , genParticles_);   
    event.getByToken(packedgenParticlesToken_ , packedgenParticles_); 

    using namespace GenParticlesHelper;

    resetGenDecay(); 


    std::map<std::string, int> Bflavour = {{"Bs", 531}, {"B0", 511}, {"Bu", 521}, {"Sig", 511}}; // TODO: check what to do in case of mcpart

    //auto tokens = sample.Tokenize("to"); 
    //assert(tokens->GetSize() == 2); 
    std::vector<TString> tokens; 
    TString token; 
    Ssiz_t position = 0;
    while (sample.Tokenize(token, position, "to")) 
    {
        tokens.push_back(token); 
    }
    assert(tokens.size() > 0); 
    std::string whichB = tokens.at(0).Data(); 
    std::string decay; 
    if (tokens.size()==2) 
    {
        decay = tokens.at(1).Data();
    }


    // Find the B 
    reco::GenParticleRefVector B0s;  
    findParticles(*genParticles_, B0s, Bflavour[whichB], 2);

    if (verbosity >= verbosityLevel::milestone) std::cout << "[GEN UNPACKING] Number of B0s: " << B0s.size() << std::endl; 

    // Find the tau 
    //reco::GenParticleRefVector taus;  
    //findParticles(*genParticles_, taus, 15, 2);

    // Find the D0 
    //reco::GenParticleRefVector D0s;  
    //findParticles(*genParticles_, D0s, 421, 2);

    // Find the Dstar 
    //reco::GenParticleRefVector Dstars;  
    //findParticles(*genParticles_, Dstars, 413, 2);

    // Find the K 
    //reco::GenParticleRefVector Ks;  
    //findParticles(*genParticles_, Ks, 321, 1); // Final state particles

    // Find the pis 
    //reco::GenParticleRefVector pis;  
    //findParticles(*genParticles_, pis, 211, 1); // Final state particles


    bool foundGenDecay = false; 

    for (auto particle : B0s) 
    {
        if (verbosity >= verbosityLevel::milestone) std::cout << "[GEN UNPACKING] B with PDGID: " << (*particle).pdgId() << std::endl;
        //reco::GenParticleRefVector decayTree; 
        //findDescendents(particle, decayTree, 2); 

        //reco::GenParticleRefVector finalStates; 
        //findDescendents(particle, finalStates, 1); 

        //if (!(finalStates.size() > 7)) continue; 



        /*auto packedB = (*packedgenParticles_)[0]; 
        for(size_t j=0; j<packedgenParticles_->size();j++)
        {
            auto * bMeson = &(*particle);
            //get the pointer to the first survied ancestor of a given packed GenParticle in the prunedCollection 
            const reco::Candidate * motherInPrunedCollection = (*packedgenParticles_)[j].mother(0);
            if(motherInPrunedCollection != nullptr && helper::isAncestor( bMeson , motherInPrunedCollection))
            {
                std::cout << "     PdgID: " << (*packedgenParticles_)[j].pdgId() << " pt " << (*packedgenParticles_)[j].pt() << " eta: " << (*packedgenParticles_)[j].eta() << " phi: " << (*packedgenParticles_)[j].phi() << std::endl;
                packedB = (*packedgenParticles_)[j];
            }
        }*/

        /*auto packedB = helper::packedEquivalent(&(*particle), packedgenParticles_); 
        std::cout << "Packed B daughters: " << packedB->numberOfDaughters() << std::endl; 
        for (unsigned int i=0; i<(*particle).numberOfDaughters(); i++) 
        {
            std::cout << "Packed B daughter: " << (*particle).daughter(i)->pdgId() << std::endl; 
        }*/


        // Find the Dstar 
        reco::GenParticleRefVector Dstars;  
        findDescendents(particle, Dstars, 2, 413);

        //for (unsigned int i=0; i<particle->numberOfDaughters(); i++) 
        //{
        //    std::cout << "Found daughter of " << whichB << ": " << helper::genInfo::getParticleName(particle->daughter(i)->pdgId(), particleDataHandle) << " (" << particle->daughter(i)->pdgId() << ")" << std::endl; 
        //}

        if (!(Dstars.size() > 0)) continue; 

        auto Dstar = Dstars.at(0); // If more than 1 Dstar, not the signal decay... 

        std::vector<const pat::PackedGenParticle*> promptPacked; 

        // Find the tau 
        reco::GenParticleRefVector taus; // What plays the role of the tau 
        std::vector<const reco::GenParticle*> additionalparticles; 
        std::vector<reco::GenParticle> additionalneutrals;
        bool includePrompt = false; 
        bool includePacked = false;
        if (sample == "Sig") 
        {
            findDescendents(particle, taus, 2, 15);
            if (!(taus.size() > 0)) continue; // For signal case we want a strict matching
            includePacked = true; 
            for (auto item : taus) 
            {
                recoverPackedGen(item, Dstar, promptPacked); 
            }
        }
        else if (decay == "DstarDs") 
        {
            findDescendents(particle, taus, 2, 431);
            includePacked = true; 
            for (auto item : taus) 
            {
                recoverPackedGen(item, Dstar, promptPacked); 
            }
        }
        else if (decay == "DstarDsstar") // TODO: add also 435? 
        {
            findDescendents(particle, taus, 2, 433); 
            includePacked = true; 
            for (auto item : taus) 
            {
                recoverPackedGen(item, particle, Dstar, promptPacked); 
            }
        }
        else if (decay == "DstarDs1") 
        {
            findDescendents(particle, taus, 2, 20433);
        }
        else if (decay == "DstarDs0star") 
        {
            findDescendents(particle, taus, 2, 10431);
        }
        else if (decay == "DstarD") 
        {
            findDescendents(particle, taus, 2, 411);
            includePrompt = true; 
        }
        else if (decay == "DstarD0") 
        {
            findDescendents(particle, taus, 2, 421);
            includePrompt = true; 
        }
        else if (decay == "Dstara1")
        {
            findDescendents(particle, taus, 2, 20213); 
            includePrompt = true; 
            includePacked = true;
            for (auto item : taus) 
            {
                recoverPackedGen(item, particle, Dstar, promptPacked); 
                // for (unsigned int i=0; i<packedgenParticles_->size(); i++) 
                // {
                //     const pat::PackedGenParticle* part = &packedgenParticles_->at(i); 
                //     if (part->status() == 1 && ((abs(part->pdgId()) == 211) || (abs(part->pdgId() == 321)))) 
                //     {
                //         if(part != nullptr && (helper::isAncestor(static_cast<const reco::Candidate*>(&(*item)), part) || helper::isAncestor(static_cast<const reco::Candidate*>(&(*particle)), part)) && !helper::isAncestor(static_cast<const reco::Candidate*>(&(*Dstar)), part))
                //         {
                //             promptPacked.push_back(part);
                //             std::cout << "Particle matched" << std::endl;
                //         }
                //     }
                // }
            }
            std::cout << "Packed pion: " << promptPacked.size() << std::endl;
        }
        else if (decay == "Dstarrho0pi") 
        {
            findDescendents(particle, taus, 2, 113); 
            includePrompt = true; 
            includePacked = true;
            for (auto item : taus) 
            {
                recoverPackedGen(item, particle, Dstar, promptPacked); 
            }
        }
        else if (decay == "DstarKKstar") 
        {
            findDescendents(particle, taus, 2, 313); 
            includePrompt = true; 
            includePacked = true;
            for (auto item : taus) 
            {
                recoverPackedGen(item, particle, Dstar, promptPacked); 
            }
        }
        else if (decay == "DD") // TODO: order this from highest resonance
        {
            findDescendents(particle, taus, 2, 20433); // D_s1+/- (2460)
            findDescendents(particle, taus, 2, 10433); // D'_s1+/- (2536)
            findDescendents(particle, taus, 2, 10431); // D_s0*+/- (2317)
            findDescendents(particle, taus, 2, 415); // D_2*+/- (2460)
            findDescendents(particle, taus, 2, 433);
            findDescendents(particle, taus, 2, 431);
            findDescendents(particle, taus, 2, 411);
        }
        else if (decay == "Dstar3pi") 
        {
            findDescendents(particle, taus, 2, 20213); 
            findDescendents(particle, taus, 2, 113); 
            includePrompt = true; 
            //taus.push_back(particle); 
        }
        else 
        {
            //taus.push_back(particle)
            includePrompt = true; 
            //continue; // TODO: do better error handling
        }

        const reco::GenParticleRefVector& daughterRefs = particle->daughterRefVector(); 
        for (auto daughter = daughterRefs.begin(); daughter != daughterRefs.end(); ++daughter) 
        {
            if ((std::find(taus.begin(), taus.end(), *daughter) == taus.end()) && (std::find(Dstars.begin(), Dstars.end(), *daughter) == Dstars.end()))
            {
                if ((*daughter)->status() != 1) continue; // Final state
                if (abs((*daughter)->pdgId()) == 16) continue; // No neutrinos
                if (abs((*daughter)->pdgId()) == 14) continue; // No neutrinos
                if (abs((*daughter)->pdgId()) == 12) continue; // No neutrinos
                if (static_cast<int>(abs((*daughter)->pdgId()))/500 == 1) continue; // No B meson 
                //if (!(*daughter)->hasTrackDetails()) continue; 

                auto element = &(*(daughter->get())); 

                if ((*daughter)->charge() ==0) 
                {
                    additionalneutrals.push_back(*daughter->get()); 
                }
                else
                {
                    additionalparticles.push_back(element); // Find pions and kaons from other generations
                }
            }

        }

        reco::GenParticleRefVector prompts; 

        std::cout << "Numberof additional particles: " << additionalparticles.size() << std::endl; 
        for (auto item : additionalparticles){
            std::cout << item->pdgId() << std::endl; 
        }
        for (auto item : additionalneutrals){
            std::cout << "Neutral: " << item.pdgId() << std::endl; 
        }

        //for (auto element : taus) 
        //{
        //    std::cout << "Element: " << helper::genInfo::getParticleName(element->pdgId(), particleDataHandle) << std::endl; 
        //}

        // Find the D0 
        reco::GenParticleRefVector D0s;  
        findDescendents(particle, D0s, 2, 421);

        if (!(D0s.size() > 0)) continue; 

        // Find the K 
        reco::GenParticleRefVector Ks;  
        findDescendents(particle, Ks, 1, 321); // Final state particles

        if (!(Ks.size() > 0)) continue; 

        // Find the pis 
        reco::GenParticleRefVector pis;  
        findDescendents(particle, pis, 1, 211); // Final state particles

        //if (!(taus.size() > 0)) continue; 

        // TODO: also check size of pis?

        if (!(pis.size() >= 2)) continue; 


        // We assume we have only once each particle // No wrong! 
       
        edm::Ref<std::vector<reco::GenParticle> > localD0; 
        reco::GenParticle *localDstar; 
        reco::GenParticle *localTau; 
        edm::Ref<std::vector<reco::GenParticle> > localK; 
        std::vector<const reco::GenParticle*> localPi; 
        std::vector<const reco::GenParticle*> localPis; 
        std::vector<const reco::Candidate*> localTauPis; 


        std::cout << "sizes: " << Dstars.size() << ", " << taus.size() << std::endl; 
        // Todo: check directness of Dstar 
        int localD0Set = 0, localKSet = 0; 

        std::vector<const reco::GenParticle*> tauPis; 
        tauPis.reserve(3); 

        for (auto D0 : D0s) // in principle could use the first element... 
        {
            if (helper::isDescendantOf(D0, Dstar)) 
            {
                localD0 = D0; 
                localD0Set++; 
            }
            //else 
            //{
            //    continue; // We possibly have D0 as intermediate resonance of the tau 
            //}
        }

        if (!localD0Set) continue; 

        //bool hasTauCand = false; 
        reco::GenParticleRef *tau = nullptr; 
        if (taus.size()) 
        {
            //hasTauCand = true; 
            //tau = &(taus[0]); // Same for tau
            for (auto item : taus) {
                if ((item != Dstar) && (item != localD0)) // Avoid overlap with the Dstar or Do in case of backgrounds
                {
                    if (tau) delete tau; 
                    tau = new reco::GenParticleRef(item); 
                    break; 
                }
            }
        }

        for (auto K : Ks) 
        {    
            if (helper::isDescendantOf(K, localD0)) 
            {
                localK = K; 
                localKSet++; 
            }
            else if (tau) 
            {
                if (helper::isDescendantOf(K, *tau))
                {
                    if ((sample!="Sig") && (sample!="B0toDstar3pi") && (sample!="B0toDstarrho0pi") && (sample!="B0toDstara1")) localTauPis.push_back(&(*K)); ; // TODO: check for kaon in tau decay 
                }
            }
            else 
            {
                prompts.push_back(K); 
            }
        }

        for (auto pion : pis) 
        {
            if (tau && helper::isDescendantOf(pion, *tau)) 
            {
                localTauPis.push_back(&(*pion)); 
            }
            else if (helper::isDescendantOf(pion, localD0)) 
            {
                localPi.push_back(&(*pion)); 
            }
            else if (helper::isDescendantOf(pion, Dstar)) //  Checking after the pion from D0 
            {
                localPis.push_back(&(*pion)); 
            }
            else 
            {
                prompts.push_back(pion); 
            }
        }

        std::cout << "Gen unpacking results" << std::endl; 
        std::cout << "Tau pi size: " << localTauPis.size() << std::endl; 
        std::cout << "Prompt size: " << prompts.size() << std::endl; 
        std::cout << "pi size: " << localPi.size() << std::endl; 
        std::cout << "pis size: " << localPis.size() << std::endl; 
        std::cout << "D0 set: " << localD0Set << std::endl; 
        std::cout << "K set: " << localKSet << std::endl; 


        int nTauPions = 0;
        int nTauOthers = 0; 
        if (tau) 
        {
            const reco::GenParticleRefVector& tauDaughters = (*tau)->daughterRefVector(); 
            int nu; 
            for (auto daughter = tauDaughters.begin(); daughter != tauDaughters.end(); ++daughter) 
            {
                //if ((*daughter)->status() != 1) continue; // Final state
                //if (abs((*daughter)->pdgId()) == 16) continue; // No neutrinos

                auto element = &(*(daughter->get())); 

                if (abs((*daughter)->pdgId()) == 211) 
                {
                    nTauPions++; 
                }
                else if (abs((*daughter)->pdgId()) == 16) // The tau neutrino
                {
                    nu++;
                }
                else
                {
                    nTauOthers++;
                }

            }
        }

        bool pureSig = (nTauPions == 3) && (nTauOthers == 0); 


        std::cout << "Pion matching: " << localTauPis.size() << " " << prompts.size() << " " << promptPacked.size() << std::endl;

        if (localD0Set && localKSet && ((localTauPis.size() >= 3) || (((localTauPis.size() + prompts.size() + promptPacked.size()) >= 3) && includePrompt)) && (localPi.size() >= 1) && (localPis.size()  >= 1) && (((localTauPis.size() == 3) && (localPi.size() == 1) && (localPis.size()  == 1) && pureSig) || !(sample == "Sig"))) // TODO: maybe check that we have only one D0 respectively K candidate 
        {
            nBranches_->numgen->Fill(1); 
            foundGenDecay = true; 
        
            genB0.push_back(&(*particle)); 
            genD0.push_back(&(*localD0)); 
            genK.push_back(&(*localK)); 
            genPi.insert(genPi.end(), localPi.begin(), localPi.end()); 
            genDstar.push_back(&(*Dstar)); 
            genPis.insert(genPis.end(), localPis.begin(), localPis.end()); 
            if (tau) genTau.push_back(tau->get()); 
            additionals.push_back(additionalparticles); 
            std::cout << "Local tau pis size before: " << localTauPis.size() << std::endl; 
            if (includePrompt) 
            {
                for (auto item : prompts) 
                {
                    localTauPis.push_back(static_cast<const reco::Candidate*>(&(*item))); 
                }
            }
            if (includePacked) 
            {
                for (auto item : promptPacked) 
                {
                    auto cand = static_cast<const reco::Candidate*>(&(*item));
                    if (!checkOverlap(cand, prompts) && !checkOverlap(cand, localTauPis))
                    {
                        localTauPis.push_back(cand); 
                    }
                }
                //localTauPis.insert(localTauPis.end(), additionalparticles.begin(), additionalparticles.end()); 
            }
            std::cout << "Local tau pis size after: " << localTauPis.size() << std::endl; 
            genTauPis.push_back(localTauPis); 
            neutrals.push_back(additionalneutrals); 
        }

        delete tau; 

        

        

//        std::cout << "Number of Dstar, D0: " << Dstars.size() << " " << D0s.size() << std::endl; //

//        for (auto daughter : decayTree) 
//        {
//            std::cout << "[GEN UNPACKING] B daughter with PDGID: " << daughter->pdgId() << std::endl; 
//        }
//        for (auto daughter : finalStates) 
//        {
//            std::cout << "[GEN UNPACKING] B daughter (final state) with PDGID: " << daughter->pdgId() << std::endl; 
//        }//

//        for (auto pi : finalStates) 
//        {
//            bool isFromDecay = helper::isDescendantOf(pi, particle); //

//            std::cout << "[GEN UNPACKING] Pion is desccendant of the B: " << isFromDecay << std::endl; 
//        }
    }

    nBranches_->numMatchTau->Increment("Initial"); 
    if (foundGenDecay) nBranches_->numMatchTau->Increment("GEN tree full"); 


}


template <typename T>
bool B0DstarTauNuNtuplizer::checkOverlap(const reco::Candidate *cand, const T& collection) 
{
    for (auto item : collection) 
    {
        if (cand == static_cast<const reco::Candidate*>(&(*item))) 
        {
            return true; 
        }
    }
    return false;
}


void B0DstarTauNuNtuplizer::recoverPackedGen(const reco::GenParticleRef& directAncestor, const reco::GenParticleRef& initialAncestor, const reco::GenParticleRef& vetoedAncestor, std::vector<const pat::PackedGenParticle*>& collection) 
{
    for (unsigned int i=0; i<packedgenParticles_->size(); i++) 
    {
        const pat::PackedGenParticle* part = &packedgenParticles_->at(i); 
        if (part->status() == 1 && ((abs(part->pdgId()) == 211) || (abs(part->pdgId() == 321)))) 
        {
            if(part != nullptr && (helper::isAncestor(static_cast<const reco::Candidate*>(&(*directAncestor)), part) || helper::isAncestor(static_cast<const reco::Candidate*>(&(*initialAncestor)), part)) && !helper::isAncestor(static_cast<const reco::Candidate*>(&(*vetoedAncestor)), part))
            {
                collection.push_back(part);
                //std::cout << "Particle matched" << std::endl;
            }
        }
    }
    //std::cout << "Packed pion: " << collection.size() << std::endl;
}


void B0DstarTauNuNtuplizer::recoverPackedGen(const reco::GenParticleRef& directAncestor, const reco::GenParticleRef& vetoedAncestor, std::vector<const pat::PackedGenParticle*>& collection) 
{
    for (unsigned int i=0; i<packedgenParticles_->size(); i++) 
    {
        const pat::PackedGenParticle* part = &packedgenParticles_->at(i); 
        if (part->status() == 1 && ((abs(part->pdgId()) == 211) || (abs(part->pdgId() == 321)))) 
        {
            if(part != nullptr && helper::isAncestor(static_cast<const reco::Candidate*>(&(*directAncestor)), part) && !helper::isAncestor(static_cast<const reco::Candidate*>(&(*vetoedAncestor)), part))
            {
                collection.push_back(part);
                //std::cout << "Particle matched" << std::endl;
            }
        }
    }
    //std::cout << "Packed pion: " << collection.size() << std::endl;
}


void B0DstarTauNuNtuplizer::genMatchTracks(const edm::Handle<std::vector<pat::PackedCandidate> >& pfCollection) // TODO: also use lost track collection to increase efficiency 
{
    int numMatchK = 0, numMatchPi = 0, numMatchPis = 0, numMatchPi1 = 0, numMatchPi2 = 0, numMatchPi3 = 0; 

    if (genB0.size()<1) 
    {
        return; 
    }
    //assert(genB0.size() == 1); // TODO: fix this

    // Loop over the collection 
    for (unsigned int i=0; i<pfCollection->size(); i++) 
    {
        const auto pf = pfCollection->at(i); 


        TLorentzVector candK; 
        candK.SetPtEtaPhiM(pf.pt(), pf.eta(), pf.phi(), mass_kaon);

        TLorentzVector cand; 
        cand.SetPtEtaPhiM(pf.pt(), pf.eta(), pf.phi(), mass_pion);


        TLorentzVector K = getGenKinematics(genK.at(0)); 
        TLorentzVector pi = getGenKinematics(genPi.at(0)); 
        TLorentzVector pis = getGenKinematics(genPis.at(0)); 
        TLorentzVector pi1 = getKinematics(genTauPis.at(0).at(0), genTauPis.at(0).at(0)->mass()); 
        TLorentzVector pi2 = getKinematics(genTauPis.at(0).at(1), genTauPis.at(0).at(1)->mass()); 
        TLorentzVector pi3 = getKinematics(genTauPis.at(0).at(2), genTauPis.at(0).at(2)->mass()); 
        
        // Check which gen particle the pf candidate matches 
        bool isMatchedK = false, isMatchedPi = false, isMatchedPis = false, isMatchedPi1 = false, isMatchedPi2 = false, isMatchedPi3 = false; 
        int numMatch = 0; 

        if ((candK.DeltaR(K) < fGenMatchDrThres) && (candK.Pt()/K.Pt() < fGenMatchPtRmax) && (candK.Pt()/K.Pt() > fGenMatchPtRmin)) 
        {
            isMatchedK = true; 
            numMatch++; 
            numMatchK++; 
        }

        if ((cand.DeltaR(pi) < fGenMatchDrThres) && (cand.Pt()/pi.Pt() < fGenMatchPtRmax) && (cand.Pt()/pi.Pt() > fGenMatchPtRmin)) 
        {
            isMatchedPi = true; 
            numMatch++; 
            numMatchPi++; 
        }

        if ((cand.DeltaR(pis) < fGenMatchDrThres) && (cand.Pt()/pis.Pt() < fGenMatchPtRmax) && (cand.Pt()/pis.Pt() > fGenMatchPtRmin)) 
        {
            isMatchedPis = true; 
            numMatch++; 
            numMatchPis++; 
        }

        if ((cand.DeltaR(pi1) < fGenMatchDrThres) && (cand.Pt()/pi1.Pt() < fGenMatchPtRmax) && (cand.Pt()/pi1.Pt() > fGenMatchPtRmin)) 
        {
            isMatchedPi1 = true; 
            numMatch++; 
            numMatchPi1++; 
        }

        if ((cand.DeltaR(pi2) < fGenMatchDrThres) && (cand.Pt()/pi2.Pt() < fGenMatchPtRmax) && (cand.Pt()/pi2.Pt() > fGenMatchPtRmin)) 
        {
            isMatchedPi2 = true; 
            numMatch++; 
            numMatchPi2++; 
        }

        if ((cand.DeltaR(pi3) < fGenMatchDrThres) && (cand.Pt()/pi3.Pt() < fGenMatchPtRmax) && (cand.Pt()/pi3.Pt() > fGenMatchPtRmin)) 
        {
            isMatchedPi3 = true; 
            numMatch++; 
            numMatchPi3++; 
        }
        
        bool isMatched = (isMatchedK || isMatchedPi || isMatchedPis || isMatchedPi1 || isMatchedPi2 || isMatchedPi3); 


        // Filling histiograms with matching information 
        nBranches_->numMatchPerPF->Fill(numMatch); 

    }

    // Computing some other flags 
    bool allMatched = numMatchPi1 && numMatchPi2 && numMatchPi3;

    bool twoMatched = (numMatchPi1 && numMatchPi2) || (numMatchPi2 && numMatchPi3) || (numMatchPi1 && numMatchPi3); 

    bool oneMatched = numMatchPi1 || numMatchPi2 || numMatchPi3; 

    bool D0matched = numMatchK && numMatchPi; 

    bool DstarMatched = D0matched && numMatchPis; 


    // Filling cutflow plot 

    if (numMatchK == 1) nBranches_->numMatchTau->Increment("K matched"); 

    if (numMatchK > 1) nBranches_->numMatchTau->Increment("K multiple match"); 

    if (numMatchPi == 1) nBranches_->numMatchTau->Increment("pi matched"); 

    if (numMatchPi > 1) nBranches_->numMatchTau->Increment("pi multiple match"); 

    if (numMatchPis == 1) nBranches_->numMatchTau->Increment("pis matched"); 

    if (numMatchPis > 1) nBranches_->numMatchTau->Increment("pis multiple match"); 

    if (D0matched) nBranches_->numMatchTau->Increment("D0 matched"); 

    if (DstarMatched) nBranches_->numMatchTau->Increment("Dstar matched"); 

    if (allMatched) nBranches_->numMatchTau->Increment("tau matched"); 

    if (twoMatched) nBranches_->numMatchTau->Increment("tau 2 pions match"); 

    if (oneMatched) nBranches_->numMatchTau->Increment("tau 1 pion match"); 

    if (numMatchPi1 == 1) nBranches_->numMatchTau->Increment("pi1 matched"); 

    if (numMatchPi1 > 1) nBranches_->numMatchTau->Increment("pi1 multiple match"); 

    if (numMatchPi2 == 1) nBranches_->numMatchTau->Increment("pi2 matched"); 

    if (numMatchPi2 > 1) nBranches_->numMatchTau->Increment("pi2 multiple match"); 

    if (numMatchPi3 == 1) nBranches_->numMatchTau->Increment("pi3 matched"); 

    if (numMatchPi3 > 1) nBranches_->numMatchTau->Increment("pi3 multiple match"); 

}


TLorentzVector B0DstarTauNuNtuplizer::getGenKinematics(const reco::GenParticle* genCand) 
{
    // Extract the lorentz vector from the candidate 
    TLorentzVector vec; 
    vec.SetPtEtaPhiM(genCand->pt(), genCand->eta(), genCand->phi(), genCand->mass()); 
    return vec; 
}


TLorentzVector B0DstarTauNuNtuplizer::getKinematics(const reco::Candidate* cand, double mass) 
{
    // Extract the lorentz vector from the candidate 
    TLorentzVector vec; 
    double massHypothesis = mass; 
    if (mass < 0) massHypothesis = cand->mass(); 

    vec.SetPtEtaPhiM(cand->pt(), cand->eta(), cand->phi(), massHypothesis); 
    return vec; 
}


void B0DstarTauNuNtuplizer::genMatchTracks(const PFtrackCollection& trackCandidateCollection) 
{
    // Loop over the collection 
    for (auto trkCand : trackCandidateCollection) 
    {
        const pat::PackedCandidate pf = *(trkCand.first); 
    }
}


int B0DstarTauNuNtuplizer::matchTrack(const pat::PackedCandidate& track) 
{
    int result = 0; 
    int multiMatch = 0; 

    if (genB0.size()>0) 
    {
        int match = 0; 
        const reco::Candidate* pion = static_cast<const reco::Candidate*>(&track); 
    
        TLorentzVector pi = getKinematics(pion); 
        int i = 4; 
        for (auto genPi : genTauPis.at(0)) 
        {
            // Check which matches 
            auto genPiVec = getKinematics(genPi); 
            if (isGenMatch(pi, genPiVec)) 
            {
                result = i; 
                match++; 
            } 
            i++;
        }
        if (isGenMatch(pi, getGenKinematics(genPis.at(0))))
        {
            result = 3; 
            match++; 
        } 
        if (isGenMatch(pi, getGenKinematics(genPi.at(0))))
        {
            result = 2; 
            match++; 
        } 
        if (isGenMatch(getKinematics(pion, kaon_mass), getGenKinematics(genK.at(0)))) 
        {
            result = 1; 
            match++; 
        }
        if (match > 1) std::cout << "Warning: multiple matches for track: " << match << std::endl; 
        if (match) multiMatch++; 
    }
    if (multiMatch > 1) std::cout << "Warning: track matched between multiple gen decays!" << std::endl; 
        
    return result; 
}


bool B0DstarTauNuNtuplizer::verifyGenMatching(const DstarCandidate& Dstarcand, const taucand& Taucand, const pat::PackedCandidate *pf1, const pat::PackedCandidate *pf2, const pat::PackedCandidate *pf3, MatchCheck& matched) 
{
    bool allmatched = false; 

    if (genB0.size()<1) return allmatched; 

    const auto pis = (&(*Dstarcand.sPion)); 
    auto K = Dstarcand.D0.Kaon; 
    auto pi = Dstarcand.D0.Pion; 

    TLorentzVector pisVec = getKinematics(pis); 
    std::cout << "Slow pion Lorentz vector: " << pisVec.Pt() << std::endl; 
    //pisVec.SetPtEtaPhiM(pis->pt(), pis->eta(), pis->phi(), pion_mass); 

    TLorentzVector KVec; 
    KVec.SetPtEtaPhiM(K->pt(), K->eta(), K->phi(), kaon_mass); 
    TLorentzVector piVec; 
    piVec.SetPtEtaPhiM(pi->pt(), pi->eta(), pi->phi(), pion_mass); 

    bool D0Matched = isGenMatch(KVec, getGenKinematics(genK.at(0))) && isGenMatch(piVec, getGenKinematics(genPi.at(0))); 

    if (not isGenMatch(KVec, getGenKinematics(genK.at(0)))) nBranches_->genMatchDetails->Increment("K false match"); 

    if (not isGenMatch(piVec, getGenKinematics(genPi.at(0)))) nBranches_->genMatchDetails->Increment("pi false match"); 

    if (not isGenMatch(pisVec, getGenKinematics(genPis.at(0)))) nBranches_->genMatchDetails->Increment("pis false match"); 

    if (not D0Matched) nBranches_->genMatchDetails->Increment("D0 false match"); 

    bool DStarMatched = isGenMatch(pisVec, getGenKinematics(genPis.at(0))) && D0Matched; 

    TLorentzVector pi1Vec, pi2Vec, pi3Vec; 
    pi1Vec.SetPtEtaPhiM(pf1->pt(), pf1->eta(), pf1->phi(), pion_mass); 
    pi2Vec.SetPtEtaPhiM(pf2->pt(), pf2->eta(), pf2->phi(), pion_mass); 
    pi3Vec.SetPtEtaPhiM(pf3->pt(), pf3->eta(), pf3->phi(), pion_mass); 

    int match1 = 0, match2 = 0, match3 = 0; 
    for (auto genPi : genTauPis.at(0)) 
    {
        // Check which matches 
        auto genPiVec = getKinematics(genPi); 
        if (isGenMatch(pi1Vec, genPiVec)) match1++; 
        if (isGenMatch(pi2Vec, genPiVec)) match2++; 
        if (isGenMatch(pi3Vec, genPiVec)) match3++; 
    }

    if (not match1) nBranches_->genMatchDetails->Increment("pi 1 false match"); 

    if (not match2) nBranches_->genMatchDetails->Increment("pi 2 false match"); 

    if (not match3) nBranches_->genMatchDetails->Increment("pi 3 false match"); 

    bool tauMatched = ((match1 == 1) && (match2 == 1) && (match3 == 1)); 

    if (not DStarMatched) nBranches_->genMatchDetails->Increment("Dstar false match"); 

    if (not tauMatched) nBranches_->genMatchDetails->Increment("tau false match"); 

    allmatched = (DStarMatched && tauMatched); 

    // Update matching info
    matched.pi = isGenMatch(piVec, getGenKinematics(genPi.at(0))); 
    matched.K = isGenMatch(KVec, getGenKinematics(genK.at(0))); 
    matched.pis = isGenMatch(pisVec, getGenKinematics(genPis.at(0))); 
    matched.pi1 = match1; 
    matched.pi2 = match2; 
    matched.pi3 = match3; 

    return allmatched;     
}


bool B0DstarTauNuNtuplizer::isGenMatch(const TLorentzVector& candVector, const TLorentzVector& genVector) 
{
    return ((candVector.DeltaR(genVector) < fGenMatchDrThres) && (candVector.Pt()/genVector.Pt() < fGenMatchPtRmax) && (candVector.Pt()/genVector.Pt() > fGenMatchPtRmin));  
}


void B0DstarTauNuNtuplizer::finaliseTau(TauCandidate& tau) 
{
    // Compute rhomasses
    std::vector<double> rhomasses, phimasses, KKpimasses, Kpipimass, Kpipimasses;

    rhomasses.reserve(2); 
    phimasses.reserve(2); 
    KKpimasses.reserve(2); 

    TLorentzVector pi1;
    TLorentzVector pi2;
    TLorentzVector pi3;
    TLorentzVector Kaon1;
    TLorentzVector Kaon2;
    TLorentzVector Kaon3;

    TLorentzVector rho, phi, KKpitau, Kpipitau; 

    pi1.SetPtEtaPhiM(tau.pi1pt, tau.pi1eta, tau.pi1phi, tau.pi1m); // TODO: use method to get P4
    pi2.SetPtEtaPhiM(tau.pi2pt, tau.pi2eta, tau.pi2phi, tau.pi2m);
    pi3.SetPtEtaPhiM(tau.pi3pt, tau.pi3eta, tau.pi3phi, tau.pi3m);

    Kaon1.SetPtEtaPhiM(tau.pi1pt, tau.pi1eta, tau.pi1phi, kaon_mass); // TODO: use method to get P4
    Kaon2.SetPtEtaPhiM(tau.pi2pt, tau.pi2eta, tau.pi2phi, kaon_mass);
    Kaon3.SetPtEtaPhiM(tau.pi3pt, tau.pi3eta, tau.pi3phi, kaon_mass);

    bool oppositeCharge = false; 

    if(tau.pi1q*tau.pi2q == -1)
    {
        rho = pi1 + pi2;
        rhomasses.push_back(rho.M());
        oppositeCharge = true; 
        phi = Kaon1 + Kaon2; 
        phimasses.push_back(phi.M()); 
        KKpitau = phi + pi3; 
        KKpimasses.push_back(KKpitau.M()); 
        Kpipitau = rho + Kaon3; 
        Kpipimasses.push_back(Kpipitau.M());
    }

    if(tau.pi1q*tau.pi3q == -1)
    {
        rho = pi1 + pi3;
        rhomasses.push_back(rho.M());
        oppositeCharge = true; 
        phi = Kaon1 + Kaon3; 
        phimasses.push_back(phi.M()); 
        KKpitau = phi + pi2; 
        KKpimasses.push_back(KKpitau.M()); 
        Kpipitau = rho + Kaon2; 
        Kpipimasses.push_back(Kpipitau.M());
    }

    if(tau.pi2q*tau.pi3q == -1)
    {
        rho = pi2 + pi3;
        rhomasses.push_back(rho.M());
        oppositeCharge = true; 
        phi = Kaon2 + Kaon3; 
        phimasses.push_back(phi.M()); 
        KKpitau = phi + pi1; 
        KKpimasses.push_back(KKpitau.M()); 
        Kpipitau = rho + Kaon1; 
        Kpipimasses.push_back(Kpipitau.M());
    }
    if(tau.pi1q*tau.pi2q == 1)
    {
        Kpipimass.push_back((pi1 + pi2 + Kaon3).M()); 
    }
    if(tau.pi1q*tau.pi3q == 1)
    {
        Kpipimass.push_back((pi1 + pi3 + Kaon2).M()); 
    }
    if(tau.pi2q*tau.pi3q == 1)
    {
        Kpipimass.push_back((pi3 + pi2 + Kaon1).M()); 
    }

    //std::sort(rhomasses.begin(), rhomasses.end(), std::greater<double>()); // Also sort them by pT for opposit  sign

    if (!oppositeCharge) // All charges are the same, tau WS sample
    {
        rhomasses.reserve(3);
        phimasses.reserve(3);
        KKpimasses.reserve(3);
        rhomasses.push_back((pi1 + pi2).M());
        rhomasses.push_back((pi1 + pi3).M());
        rhomasses.push_back((pi2 + pi3).M());
        phimasses.push_back((Kaon1 + Kaon2).M());
        phimasses.push_back((Kaon1 + Kaon3).M());
        phimasses.push_back((Kaon2 + Kaon3).M());
        KKpimasses.push_back(((Kaon1 + Kaon2) + pi3).M());
        KKpimasses.push_back(((Kaon1 + Kaon3) + pi2).M());
        KKpimasses.push_back(((Kaon2 + Kaon3) + pi1).M());
        //std::sort(rhomasses.begin(), rhomasses.end(), std::greater<double>()); // We order them according the rhomass in descending order
        for (auto element : rhomasses) 
        {
            std::cout << "Rhomasses in tau finaliseTau: " << element << std::endl; 
        }
        rhomasses.erase(rhomasses.end()-1); 
        phimasses.erase(phimasses.end()-1); 
        KKpimasses.erase(KKpimasses.end()-1); 
        Kpipimasses = std::vector<double>(Kpipimass.begin()+1, Kpipimass.end());
        Kpipimass.resize(1); 
        std::cout << rhomasses.size() << std::endl; 
        //std::transform(rhomasses.begin(), rhomasses.end(), rhomass.begin(), [](double x) { return static_cast<Float_t>(x); } );
    } 
    assert(rhomasses.size()==2); 
    assert(phimasses.size()==2); 
    assert(KKpimasses.size()==2); 
    assert(Kpipimass.size() == 1); 
    assert(Kpipimasses.size() == 2); 
    if (oppositeCharge) assert(abs(tau.q) == 1); // TODO: remove
    else assert(abs(tau.q) == 3); 
    tau.rhomass1 = rhomasses[0]; 
    tau.rhomass2 = rhomasses[1]; 

    tau.phimass1 = phimasses[0]; 
    tau.phimass2 = phimasses[1]; 

    tau.m_KKpi1 = KKpimasses[0]; 
    tau.m_KKpi2 = KKpimasses[1]; 

    tau.m_Kpipi = Kpipimass[0]; 

    tau.m_Kpipi1 = Kpipimasses[0]; 
    tau.m_Kpipi2 = Kpipimasses[1]; 

    tau.match = (tau.match1 && tau.match2 && tau.match3); 

    tau.vtx4trkDeltaChi2 = (tau.vtx4trkChi2 - tau.vChi2); 
    tau.vtx4trkDeltaChi2Ndof = tau.vtx4trkChi2ndof - tau.vChi2Ndof; 

    tau.drFit = reco::deltaR(tau.prefit_eta, tau.prefit_phi, tau.eta, tau.phi); 
    tau.drFitB = reco::deltaR(tau.prefit_eta, tau.prefit_phi, tau.fitB_eta, tau.fitB_phi); 
    tau.deltaPtFit = tau.pt - tau.prefit_pt; 
    tau.deltaPtFitB = tau.fitB_pt - tau.prefit_pt; 
}


void B0DstarTauNuNtuplizer::finaliseBCandidate(BCandidate& theB, const DstarCandidate& Dstarcand, const TauCandidate& tauCand) 
{
    TLorentzVector B;
    TLorentzVector Dstar;
    TLorentzVector tau;

    B.SetPtEtaPhiM(theB.pt, theB.eta, theB.phi, theB.m);

    Dstar.SetPtEtaPhiM(Dstarcand.particle->currentState().globalMomentum().perp(),
        Dstarcand.particle->currentState().globalMomentum().eta(),
        Dstarcand.particle->currentState().globalMomentum().phi(),
        Dstarcand.particle->currentState().mass());


    tau.SetPtEtaPhiM(tauCand.pt, tauCand.eta, tauCand.phi, tauCand.m);

    TLorentzVector K; 
    TLorentzVector pi; 
    TLorentzVector D0; 
    TLorentzVector pis; 

    K.SetPtEtaPhiM(Dstarcand.D0.Kaon->pt(), Dstarcand.D0.Kaon->eta(), Dstarcand.D0.Kaon->phi(), Dstarcand.D0.Kaon->mass()); 
    pi.SetPtEtaPhiM(Dstarcand.D0.Pion->pt(), Dstarcand.D0.Pion->eta(), Dstarcand.D0.Pion->phi(), Dstarcand.D0.Pion->mass()); 

    D0.SetPtEtaPhiM(Dstarcand.D0.particle->currentState().globalMomentum().perp(), 
            Dstarcand.D0.particle->currentState().globalMomentum().eta(), 
            Dstarcand.D0.particle->currentState().globalMomentum().phi(), 
            Dstarcand.D0.particle->currentState().mass()); 

    pis.SetPtEtaPhiM(Dstarcand.sPion->pt(), Dstarcand.sPion->eta(), Dstarcand.sPion->phi(), Dstarcand.sPion->mass()); 


    // Making B candidates with different mass hypotheses
    TLorentzVector tauKKpi1; 
    tauKKpi1.SetVectM(tau.Vect(), tauCand.m_KKpi1); 
    TLorentzVector BKKpi1 = Dstar + tauKKpi1; 
    theB.m_KKpi1 = BKKpi1.M(); 

    TLorentzVector tauKKpi2; 
    tauKKpi2.SetVectM(tau.Vect(), tauCand.m_KKpi2); 
    TLorentzVector BKKpi2 = Dstar + tauKKpi2; 
    theB.m_KKpi2 = BKKpi2.M(); 

    TLorentzVector tauKpipi; 
    tauKpipi.SetVectM(tau.Vect(), tauCand.m_Kpipi); 
    TLorentzVector BKpipi = Dstar + tauKpipi; 
    theB.m_Kpipi = BKpipi.M(); 

    TLorentzVector tauKpipi1; 
    tauKpipi1.SetVectM(tau.Vect(), tauCand.m_Kpipi1); 
    TLorentzVector BKpipi1 = Dstar + tauKpipi1; 
    theB.m_Kpipi1 = BKpipi1.M(); 

    TLorentzVector tauKpipi2; 
    tauKpipi2.SetVectM(tau.Vect(), tauCand.m_Kpipi2); 
    TLorentzVector BKpipi2 = Dstar + tauKpipi2; 
    theB.m_Kpipi2 = BKpipi2.M(); 

    TLorentzVector BframeD0(D0); 

    TLorentzVector originalTau(tau); 

    K.Boost(-D0.BoostVector()); 
    pi.Boost(-D0.BoostVector()); 

    D0.Boost(-Dstar.BoostVector()); 

    D0Candidate& modifiableD0 = const_cast<D0Candidate&>(Dstarcand.D0); 
    DstarCandidate& modifiableDstar = const_cast<DstarCandidate&>(Dstarcand); 

    if(K.Vect().Mag2() != 0. && D0.Vect().Mag2()!=0)
    {
        modifiableD0.proper_alpha_K_pis = -K.Vect().Dot(D0.Vect())/(K.Vect().Mag()*D0.Vect().Mag()); 
    }

    if(K.Vect().Mag2() != 0. && pi.Vect().Mag2()!=0)
    {
        modifiableD0.proper_alpha_K_pi = K.Vect().Dot(pi.Vect())/(K.Vect().Mag()*pi.Vect().Mag()); 
    }

    pis.Boost(-Dstar.BoostVector()); 

    if(pis.Vect().Mag2() != 0. && D0.Vect().Mag2()!=0)
    {
        modifiableDstar.proper_alpha_D0_pis = pis.Vect().Dot(D0.Vect())/(pis.Vect().Mag()*D0.Vect().Mag()); 
    }


    theB.q2_uncorrected = (B - Dstar).M2();

    // Correcting B0 mass 
    B *= (mass_B0/B.M()); 
    theB.mcorr_pt = B.Pt();
    theB.mcorr_eta = B.Eta(); 
    theB.mcorr_phi = B.Phi(); 

    theB.q = Dstarcand.sPion->charge()+tauCand.q; 

    theB.q2 = (B - Dstar).M2();
    theB.mm2 = (B - Dstar - tau).M2();
    //    std::cout << "check:" << (B - Dstar - tau).M() << " " << mm2 << std::endl;

    //    std::cout << "before:" << tau.Px() << " " << tau.Py() << " " << tau.Pz() << " " << tau.M() << " " << tau.E() << std::endl;
    tau.Boost(-B.BoostVector());
    Dstar.Boost(-B.BoostVector()); 
    //    std::cout << "after:" << tau.Px() << " " << tau.Py() << " " << tau.Pz() << " " << tau.M() << " " << tau.E()<< std::endl;

    theB.proper_tau_E = tau.E();

    if(tau.Vect().Mag() != 0. && Dstar.Vect().Mag()!=0)
    {
        theB.proper_alpha_Dstar_tau = Dstar.Vect().Dot(tau.Vect())/(Dstar.Vect().Mag()*tau.Vect().Mag()); 
    }

    TLorentzVector pi1;
    TLorentzVector pi2;
    TLorentzVector pi3;
    TLorentzVector Kaon1;
    TLorentzVector Kaon2;
    TLorentzVector Kaon3;

    //TLorentzVector rho, phi; 
    std::vector<std::pair<double, TLorentzVector> > rhos; 
    std::vector<std::pair<double, TLorentzVector> > phis; 

    pi1.SetPtEtaPhiM(tauCand.pi1pt, tauCand.pi1eta, tauCand.pi1phi, tauCand.pi1m); // TODO: use method to get P4
    pi2.SetPtEtaPhiM(tauCand.pi2pt, tauCand.pi2eta, tauCand.pi2phi, tauCand.pi2m);
    pi3.SetPtEtaPhiM(tauCand.pi3pt, tauCand.pi3eta, tauCand.pi3phi, tauCand.pi3m);

    Kaon1.SetPtEtaPhiM(tauCand.pi1pt, tauCand.pi1eta, tauCand.pi1phi, kaon_mass); // TODO: use method to get P4
    Kaon2.SetPtEtaPhiM(tauCand.pi2pt, tauCand.pi2eta, tauCand.pi2phi, kaon_mass);
    Kaon3.SetPtEtaPhiM(tauCand.pi3pt, tauCand.pi3eta, tauCand.pi3phi, kaon_mass);

    bool oppositeCharge = false; 

    TLorentzVector rho12 = pi1 + pi2;
    TLorentzVector rho13 = pi1 + pi3;
    TLorentzVector rho23 = pi2 + pi3;
    TLorentzVector phi12 = Kaon1 + Kaon2; 
    TLorentzVector phi13 = Kaon1 + Kaon3; 
    TLorentzVector phi23 = Kaon2 + Kaon3; 

    // Boosting into the tau ref frame 
    TLorentzVector tauFrameRho12(rho12); 
    TLorentzVector tauFrameRho13(rho13); 
    TLorentzVector tauFrameRho23(rho23); 
    tauFrameRho12.Boost(-originalTau.BoostVector()); 
    tauFrameRho13.Boost(-originalTau.BoostVector()); 
    tauFrameRho23.Boost(-originalTau.BoostVector()); 

    pi1.Boost(-originalTau.BoostVector()); 
    pi2.Boost(-originalTau.BoostVector()); 
    pi2.Boost(-originalTau.BoostVector()); 

    std::vector<std::pair<double, double> > rhoProperAngles, rhoTheta; 

    if(tauCand.pi1q*tauCand.pi2q == -1)
    {
        rhos.push_back(std::make_pair(rho12.M(), rho12));
        oppositeCharge = true; 
        phis.push_back(std::make_pair(phi12.M(), phi12)); 
        if(tauFrameRho12.Vect().Mag2() != 0. && pi3.Vect().Mag2()!=0.)
        {
             rhoProperAngles.push_back(std::make_pair(rho12.M(), tauFrameRho12.Vect().Dot(pi3.Vect())/(tauFrameRho12.Vect().Mag()*pi3.Vect().Mag()))); 
        }
        if(tauFrameRho12.Vect().Mag2() != 0. && tau.Vect().Mag2()!=0.)
        {
             rhoTheta.push_back(std::make_pair(rho12.M(), -tauFrameRho12.Vect().Dot(tau.Vect())/(tauFrameRho12.Vect().Mag()*tau.Vect().Mag()))); 
        }
    }

    if(tauCand.pi1q*tauCand.pi3q == -1)
    {
        rhos.push_back(std::make_pair(rho13.M(), rho13));
        oppositeCharge = true;  
        phis.push_back(std::make_pair(phi13.M(), phi13)); 
        if(tauFrameRho13.Vect().Mag2() != 0. && pi2.Vect().Mag2()!=0.)
        {
             rhoProperAngles.push_back(std::make_pair(rho13.M(), tauFrameRho13.Vect().Dot(pi2.Vect())/(tauFrameRho13.Vect().Mag()*pi2.Vect().Mag()))); 
        }
        if(tauFrameRho13.Vect().Mag2() != 0. && tau.Vect().Mag2()!=0.)
        {
             rhoTheta.push_back(std::make_pair(rho13.M(), -tauFrameRho13.Vect().Dot(tau.Vect())/(tauFrameRho13.Vect().Mag()*tau.Vect().Mag()))); 
        }
    }

    if(tauCand.pi2q*tauCand.pi3q == -1)
    {
        rhos.push_back(std::make_pair(rho23.M(), rho23));
        oppositeCharge = true; 
        phis.push_back(std::make_pair(phi23.M(), phi23)); 
        if(tauFrameRho23.Vect().Mag2() != 0. && pi1.Vect().Mag2()!=0.)
        {
             rhoProperAngles.push_back(std::make_pair(rho23.M(), tauFrameRho23.Vect().Dot(pi1.Vect())/(tauFrameRho23.Vect().Mag()*pi1.Vect().Mag()))); 
        }
        if(tauFrameRho23.Vect().Mag2() != 0. && tau.Vect().Mag2()!=0.)
        {
             rhoTheta.push_back(std::make_pair(rho23.M(), -tauFrameRho23.Vect().Dot(tau.Vect())/(tauFrameRho23.Vect().Mag()*tau.Vect().Mag()))); 
        }
    }

    if (!oppositeCharge) // All charges are the same, tau WS sample
    {
        rhos.push_back(std::make_pair(rho12.M(), rho12));
        rhos.push_back(std::make_pair(rho13.M(), rho13));
        rhos.push_back(std::make_pair(rho23.M(), rho23));
        phis.push_back(std::make_pair(phi12.M(), phi12));
        phis.push_back(std::make_pair(phi13.M(), phi13));
        phis.push_back(std::make_pair(phi23.M(), phi23));
        if(tauFrameRho12.Vect().Mag2() != 0. && pi3.Vect().Mag2()!=0.)
        {
             rhoProperAngles.push_back(std::make_pair(rho12.M(), -tauFrameRho12.Vect().Dot(pi3.Vect())/(tauFrameRho12.Vect().Mag()*pi3.Vect().Mag()))); 
        }
        if(tauFrameRho13.Vect().Mag2() != 0. && pi2.Vect().Mag2()!=0.)
        {
             rhoProperAngles.push_back(std::make_pair(rho13.M(), -tauFrameRho13.Vect().Dot(pi2.Vect())/(tauFrameRho13.Vect().Mag()*pi2.Vect().Mag()))); 
        }
        if(tauFrameRho23.Vect().Mag2() != 0. && pi1.Vect().Mag2()!=0.)
        {
             rhoProperAngles.push_back(std::make_pair(rho23.M(), -tauFrameRho23.Vect().Dot(pi1.Vect())/(tauFrameRho23.Vect().Mag()*pi1.Vect().Mag()))); 
        }
        if(tauFrameRho12.Vect().Mag2() != 0. && tau.Vect().Mag2()!=0.)
        {
             rhoTheta.push_back(std::make_pair(rho12.M(), -tauFrameRho12.Vect().Dot(tau.Vect())/(tauFrameRho12.Vect().Mag()*tau.Vect().Mag()))); 
        }
        if(tauFrameRho13.Vect().Mag2() != 0. && tau.Vect().Mag2()!=0.)
        {
             rhoTheta.push_back(std::make_pair(rho13.M(), -tauFrameRho13.Vect().Dot(tau.Vect())/(tauFrameRho13.Vect().Mag()*tau.Vect().Mag()))); 
        }
        if(tauFrameRho23.Vect().Mag2() != 0. && tau.Vect().Mag2()!=0.)
        {
             rhoTheta.push_back(std::make_pair(rho23.M(), -tauFrameRho23.Vect().Dot(tau.Vect())/(tauFrameRho23.Vect().Mag()*tau.Vect().Mag()))); 
        }

        rhos.erase(rhos.end()-1); 
        phis.erase(phis.end()-1); 
        rhoProperAngles.resize(2); 
        rhoTheta.resize(2); 
        std::cout << rhos.size() << std::endl; 
        //std::transform(rhomasses.begin(), rhomasses.end(), rhomass.begin(), [](double x) { return static_cast<Float_t>(x); } );
    } 

    TLorentzVector BframeResonance; 

    BframeD0.Boost(-B.BoostVector()); 

    std::vector<std::pair<double, double> > rhoAngles, phiAngles; 
    rhoAngles.reserve(2); 
    phiAngles.reserve(2); 
    

    if((tau.Vect().Mag2() != 0.) && (Dstar.Vect().Mag2()!=0) && (BframeD0.Vect().Mag2()!=0))
    {
        for (auto rho : rhos) 
        {
            BframeResonance = rho.second; 
            BframeResonance.Boost(-B.BoostVector()); 

            if (BframeResonance.Vect().Mag2() != 0) 
            {
                auto BframeD0perp = BframeD0.Vect() - (Dstar.Vect().Dot(BframeD0.Vect())/Dstar.Vect().Mag2())*Dstar.Vect(); 
                auto BframeResonancePerp = BframeResonance.Vect() - (tau.Vect().Dot(BframeResonance.Vect())/tau.Vect().Mag2())*tau.Vect(); 
                rhoAngles.push_back(std::make_pair(rho.first, BframeD0perp.Dot(BframeResonancePerp)/(BframeD0perp.Mag()*BframeResonancePerp.Mag()))); 
                
            }
        }
        for (auto phi : phis) 
        {
            BframeResonance = phi.second; 
            BframeResonance.Boost(-B.BoostVector()); 

            if (BframeResonance.Vect().Mag2() != 0) 
            {
                auto BframeD0perp = BframeD0.Vect() - (Dstar.Vect().Dot(BframeD0.Vect())/Dstar.Vect().Mag2())*Dstar.Vect(); 
                auto BframeResonancePerp = BframeResonance.Vect() - (tau.Vect().Dot(BframeResonance.Vect())/tau.Vect().Mag2())*tau.Vect(); 
                phiAngles.push_back(std::make_pair(phi.first, BframeD0perp.Dot(BframeResonancePerp)/(BframeD0perp.Mag()*BframeResonancePerp.Mag()))); 
                
            }
        }
    }

    assert(rhoAngles.size() == 2); // TODO: implement WS behaviour

    theB.proper_xi_rho1 = rhoAngles.at(0).second; 
    theB.proper_xi_rho2 = rhoAngles.at(1).second; 

    std::sort(rhoAngles.rbegin(), rhoAngles.rend());

    theB.proper_xi_rho_max = rhoAngles.at(0).second; 
    theB.proper_xi_rho_min = rhoAngles.at(1).second; 

    theB.proper_xi_phi1 = phiAngles.at(0).second; // TODO: remove? similar to rho?
    theB.proper_xi_phi2 = phiAngles.at(1).second; 

    std::sort(phiAngles.rbegin(), phiAngles.rend());

    theB.proper_xi_phi_max = phiAngles.at(0).second; 
    theB.proper_xi_phi_min = phiAngles.at(1).second; 

    

    TauCandidate& modifiableTau = const_cast<TauCandidate&>(tauCand); 

    assert(rhoProperAngles.size() == 2); 
    modifiableTau.proper_alpha_rho1_pi = rhoProperAngles.at(0).second; 
    modifiableTau.proper_alpha_rho2_pi = rhoProperAngles.at(1).second; 

    std::sort(rhoProperAngles.rbegin(), rhoProperAngles.rend());

    modifiableTau.proper_alpha_rho_max = rhoProperAngles.at(0).second; 
    modifiableTau.proper_alpha_rho_min = rhoProperAngles.at(1).second; 

    modifiableTau.proper_theta_rho1 = rhoTheta.at(0).second; 
    modifiableTau.proper_theta_rho2 = rhoTheta.at(1).second; 

    std::sort(rhoTheta.rbegin(), rhoTheta.rend());

    modifiableTau.proper_theta_rho_max = rhoTheta.at(0).second; 
    modifiableTau.proper_theta_rho_min = rhoTheta.at(1).second; 

    TVector2 Dstaretaphi(Dstarcand.eta, Dstarcand.phi);
    TVector2 tauetaphi(tauCand.eta, tauCand.phi); 
    TVector2 Betaphi(theB.eta, theB.phi); 
    Dstaretaphi = Dstaretaphi - Betaphi; 
    tauetaphi = tauetaphi - Betaphi;
    theB.alpha_etaphi_Dstar_tau = Dstaretaphi*tauetaphi/(Dstaretaphi.Mod()*tauetaphi.Mod());


    theB.match = Dstarcand.match && tauCand.match; 

    theB.maxdz = max(max(abs(Dstarcand.D0.dzK), abs(Dstarcand.D0.dzpi)), max(abs(Dstarcand.dzpi), tauCand.maxdz)); 
    
}


void B0DstarTauNuNtuplizer::finaliseD0Candidate(D0Candidate& D0) // Run after Dstar fit 
{
    //D0.pt = D0.particle->currentState().globalMomentum().perp(); 
    //D0.eta = D0.particle->currentState().globalMomentum().eta(); 
    //D0.phi = D0.particle->currentState().globalMomentum().phi();
    D0.m = D0.particle->currentState().mass();
    //Do not update here (after B fit)

    D0.prefit_kpt = D0.Kaon->pt(); 
    D0.prefit_keta = D0.Kaon->eta(); 
    D0.prefit_kphi = D0.Kaon->phi(); 
    D0.prefit_km = D0.Kaon->mass(); 
    //D0.prefit_kq=D0.Kaon->charge(); 
    D0.prefit_pipt = D0.Pion->pt(); 
    D0.prefit_pieta = D0.Pion->eta(); 
    D0.prefit_piphi = D0.Pion->phi(); 
    D0.prefit_pim = D0.Pion->mass(); 
    //D0.prefit_piq=D0.Pion->charge(); 

    D0.prefit_pt = D0.vector.Pt();
    D0.prefit_eta = D0.vector.Eta();
    D0.prefit_phi = D0.vector.Phi();
    D0.prefit_m = D0.vector.M();
    D0.ptfrac = D0.pt/ptsum;

    D0.vx = D0.vertex->vertexState().position().x();
    D0.vy = D0.vertex->vertexState().position().y();
    D0.vz = D0.vertex->vertexState().position().z();

    D0.vChi2 = D0.vertex->chiSquared(); 
    D0.vChi2Ndof = D0.vChi2/D0.vertex->degreesOfFreedom(); 


    D0.drFit = reco::deltaR(D0.prefit_eta, D0.prefit_phi, D0.eta, D0.phi); 
    D0.deltaPtFit = D0.pt - D0.prefit_pt; 
    D0.dr = reco::deltaR(D0.prefit_keta, D0.prefit_kphi, D0.prefit_pieta, D0.prefit_piphi);

    if (genD0.size() > 0) 
    {
        D0.gen_pt = genD0.at(0)->pt(); 
        D0.gen_eta = genD0.at(0)->eta(); 
    }
    
}


void B0DstarTauNuNtuplizer::finaliseDstarCandidate(DstarCandidate& Dstar) 
{
    finaliseD0Candidate(Dstar.D0); 

    //Dstar.pt = Dstar.particle->currentState().globalMomentum().perp(); 
    //Dstar.eta = Dstar.particle->currentState().globalMomentum().eta(); 
    //Dstar.phi = Dstar.particle->currentState().globalMomentum().phi();
    Dstar.m = Dstar.particle->currentState().mass();
    assert(Dstar.D0.q == 0); 
    Dstar.q = Dstar.pisq; 

    Dstar.prefit_pispt = Dstar.sPion->pt(); 
    Dstar.prefit_piseta = Dstar.sPion->eta(); 
    Dstar.prefit_pisphi = Dstar.sPion->phi(); 
    Dstar.prefit_pism = Dstar.sPion->mass(); 
    //Dstar.prefit_pisq=Dstar.sPion->charge(); 

    Dstar.prefit_pt = Dstar.vector.Pt();
    Dstar.prefit_eta = Dstar.vector.Eta();
    Dstar.prefit_phi = Dstar.vector.Phi();
    Dstar.prefit_m = Dstar.vector.M();
    Dstar.ptfrac = Dstar.pt/ptsum;

    Dstar.vx = Dstar.vertex->vertexState().position().x();
    Dstar.vy = Dstar.vertex->vertexState().position().y();
    Dstar.vz = Dstar.vertex->vertexState().position().z();

    Dstar.vChi2 = Dstar.vertex->chiSquared(); 
    Dstar.vChi2Ndof = Dstar.vChi2/Dstar.vertex->degreesOfFreedom(); 


    Dstar.drFit = reco::deltaR(Dstar.prefit_eta, Dstar.prefit_phi, Dstar.eta, Dstar.phi); 
    Dstar.deltaPtFit = Dstar.pt - Dstar.prefit_pt; 
    double dr1 = reco::deltaR(Dstar.D0.prefit_keta, Dstar.D0.prefit_kphi, Dstar.prefit_piseta, Dstar.prefit_pisphi);
    double dr2 = reco::deltaR(Dstar.D0.prefit_pieta, Dstar.D0.prefit_piphi, Dstar.prefit_piseta, Dstar.prefit_pisphi);
    Dstar.dr = max(max(static_cast<double>(Dstar.D0.dr), dr1), dr2);

    std::cout << "Neutrals size: " << neutrals.size() << std::endl; 
    if (neutrals.size() > 0) 
    {
        Dstar.gen_numneutrals = neutrals.at(0).size(); 
        for (auto item : neutrals.at(0)) // TODO: move this to a dedicated class
        {
            Dstar.gen_neutrals = item.pdgId(); 
        }
    }

    if (genDstar.size()>0) 
    {
        Dstar.gen_pt = genDstar.at(0)->pt(); 
        Dstar.gen_eta = genDstar.at(0)->eta(); 
    }
    
}


std::vector<D0Candidate> B0DstarTauNuNtuplizer::reconstructD0Candidate(edm::Event const & event, const PFtrackCollection& tracksprefiltered, const AnalyticalImpactPointExtrapolator& extrapolator, std::unordered_map<std::string, TLorentzVector>& genVectorsMatched,  const pat::Muon& muon) 
{
    // Constructing the D0 candidate


    //  std::cout << "Starts to build D* meson out of " << numCand << " pion candidates" << std::endl;
    Int_t numCand = static_cast<size_t>(tracksprefiltered.size()); 

    std::vector<D0Candidate> myCands; 


    bool countInitial = true, countGenmatched = false, countMasswindow = false, countVertex = false, countFlightsig = false; 
    bool trackPt = false, trackEta = false, trackDetails = false, trackPid = false, trackDeltaz = false, trackPurity = false, trackNumhits = false, trackChi2 = false; 

    // Unpacking the gen particles
    TLorentzVector genKP4; 
    std::vector<TLorentzVector> genPiP4; 
    bool validGenP4 = 0; 
    if (isMC) 
    {
        if ((genPi.size() > 0) && (genK.size() > 0)) 
        {
            for (auto localGenPi : genPi) 
            {
            //const reco::GenParticle* localGenPi = genPi.at(0); 
                assert(TMath::Abs(localGenPi->pdgId()) == 211); 
                TLorentzVector P4; 
                P4.SetPtEtaPhiM(localGenPi->pt(), localGenPi->eta(), localGenPi->phi(), localGenPi->mass());
                genPiP4.push_back(P4); 
            }
            const reco::GenParticle* localGenK = genK.at(0); 
            assert(TMath::Abs(localGenK->pdgId()) == 321); 
            genKP4.SetPtEtaPhiM(localGenK->pt(), localGenK->eta(), localGenK->phi(), localGenK->mass()); 
            validGenP4 = true; 
        }   

        //if (verbosity >= verbosityLevel::debug) std::cout << "Genmatch gen D0 kaon (pt, eta, phi): " << genKP4.Pt() << ", " << genKP4.Eta() << ", " << genKP4.Phi() << std::endl; 
        //if (verbosity >= verbosityLevel::debug) std::cout << "Genmatch gen D0 pion (pt, eta, phi): " << genPiP4.Pt() << ", " << genPiP4.Eta() << ", " << genPiP4.Phi() << std::endl; 
    }


    std:vector<std::pair<double, bool> > matchtable; 

    for(int iii = 0; iii < numCand; iii ++)
    {
        const pat::PackedCandidate pf1 = *(tracksprefiltered.at(iii).first);
    //    const reco::Track pf1_track = pf1.pseudoTrack();

        /*bool oneIsK = false, oneIsPi = false; 

        TLorentzVector cand1; 
        cand1.SetPtEtaPhiM(pf1.pt(), pf1.eta(), pf1.phi(), mass_kaon);
        if (isMC) 
        {
            if (validGenP4 && (cand1.DeltaR(genKP4) < fGenMatchDrThres) && (cand1.Pt()/genKP4.Pt() < fGenMatchPtRmax) && (cand1.Pt()/genKP4.Pt() > fGenMatchPtRmin)) 
            {
                //if (verbosity >= verbosityLevel::debug) std::cout << "Genmatch \tmatched track 1 to kaon (pt, eta, phi): " << pf1.pt() << ", " << pf1.eta() << ", " << pf1.phi() << std::endl; 
                oneIsK = true; 
            }
            if (validGenP4 && (cand1.DeltaR(genPiP4) < fGenMatchDrThres) && (cand1.Pt()/genPiP4.Pt() < fGenMatchPtRmax) && (cand1.Pt()/genPiP4.Pt() > fGenMatchPtRmin)) 
            {
                //if (verbosity >= verbosityLevel::debug) std::cout << "Genmatch \tmatched track 1 to pion (pt, eta, phi): " << pf1.pt() << ", " << pf1.eta() << ", " << pf1.phi() << std::endl; 
                oneIsPi = true; 
            }
            //if (!(oneIsK || oneIsPi)) continue;     

            assert(!(oneIsK && oneIsPi));
        }*/

        bool filldz = true; 


        for(int jjj = iii+1; jjj < numCand; jjj ++)
        {
            const pat::PackedCandidate pf2 = *(tracksprefiltered.at(jjj).first);
            //std::cout << "pf pt: " << pf2.pt() << std::endl; 
      //      const reco::Track pf2_track = pf2.pseudoTrack();

            /*bool twoIsK = false, twoIsPi = false; 

            TLorentzVector cand2; 
            cand2.SetPtEtaPhiM(pf2.pt(), pf2.eta(), pf2.phi(), mass_pion);
            if (isMC) 
            {
                if (validGenP4 && (cand2.DeltaR(genKP4) < fGenMatchDrThres) && (cand2.Pt()/genKP4.Pt() < fGenMatchPtRmax) && (cand2.Pt()/genKP4.Pt() > fGenMatchPtRmin)) 
                {
                  	//if (verbosity >= verbosityLevel::debug)  std::cout << "Genmatch \tmatched track 2 to kaon (pt, eta, phi): " << pf2.pt() << ", " << pf2.eta() << ", " << pf2.phi() << std::endl; 
                    twoIsK = true; 
                }
                if (validGenP4 && (cand2.DeltaR(genPiP4) < fGenMatchDrThres) && (cand2.Pt()/genPiP4.Pt() < fGenMatchPtRmax) && (cand2.Pt()/genPiP4.Pt() > fGenMatchPtRmin)) 
                {
                    //if (verbosity >= verbosityLevel::debug) std::cout << "Genmatch \tmatched track 2 to pion (pt, eta, phi): " << pf2.pt() << ", " << pf2.eta() << ", " << pf2.phi() << std::endl; 
                    twoIsPi = true; 
                }
                //if (!(twoIsK || twoIsPi)) continue;     

                //assert(!(twoIsK && twoIsPi)); 

                //if (verbosity >= verbosityLevel::debug) std::cout << "cand1: " << cand1.DeltaR(genKP4) << ", " << (cand1.Pt()/genKP4.Pt()) << ", " << cand1.Pt()/genKP4.Pt() << ", " << cand1.DeltaR(genPiP4) << ", " << cand1.Pt()/genPiP4.Pt() << ", " << cand1.Pt()/genPiP4.Pt() << std::endl; 
                //if (verbosity >= verbosityLevel::debug) std::cout << "cand2: " << cand2.DeltaR(genPiP4) << ", " << cand2.Pt()/genPiP4.Pt() << ", " << cand2.Pt()/genPiP4.Pt() << ", " << cand2.DeltaR(genKP4) << ", " << cand2.Pt()/genKP4.Pt() << ", " << cand2.Pt()/genKP4.Pt() << std::endl;     

                //if (verbosity >= verbosityLevel::debug) std::cout << "Genmatch \tcontrol flags (oneIsK, oneIsPi, twoIsK, twoIsPi): " << oneIsK << ", " << oneIsPi << ", " << twoIsK << ", " << twoIsPi << std::endl;    

                //if ((oneIsK && twoIsK) && (verbosity >= verbosityLevel::warning)) std::cout << "WARNING! Two reco particles matching the same gen kaon! " << std::endl; 
                //assert(!(oneIsK && twoIsK));  

                //if ((oneIsPi && twoIsPi) && (verbosity >= verbosityLevel::warning)) std::cout << "WARNING! Two reco particles matching the same gen pion! " << std::endl; 
                //assert(!(oneIsPi && twoIsPi)); 

            }*/

            //std::cout << "Kinematics of pion (pt, eta, phi): (" << cand1.Pt() << ", " << cand1.Eta() << ", " << cand1.Phi() <<") " << std::endl; 
            //std::cout << "Kinematics of kaon (pt, eta, phi): (" << cand2.Pt() << ", " << cand2.Eta() << ", " << cand2.Phi() <<") " << std::endl; 

            /*
            if (oneIsK) 
            {      
                assert(((cand2.DeltaR(genPiP4) < fGenMatchDrThres) && (cand2.Pt()/genPiP4.Pt() < fGenMatchPtRmax) && (cand2.Pt()/genPiP4.Pt() > fGenMatchPtRmin))); 
            }
            if (twoIsK) 
            {
                assert((cand1.DeltaR(genPiP4) < fGenMatchDrThres) && (cand1.Pt()/genPiP4.Pt() < fGenMatchPtRmax) && (cand1.Pt()/genPiP4.Pt() > fGenMatchPtRmin)); 
            }
            */


            bool tracksMatch1 = ((trackMatching.at(iii) == 1) && (trackMatching.at(jjj) == 2));
            bool tracksMatch2 = ((trackMatching.at(iii) == 2) && (trackMatching.at(jjj) == 1));
            bool tracksMatch = tracksMatch1 || tracksMatch2;

            if (tracksMatch) nBranches_->D0cutflow->Increment("Initial"); // , 2

            Int_t charge = pf1.charge() + pf2.charge();

            if(TMath::Abs(charge)!=0) continue;

            if (tracksMatch) nBranches_->D0cutflow->Increment("Charge matching"); //nBranches_->D0cutflow->Increment("Charge matching", 2); 

      //      bool massflag = false;

            for(int kp=0; kp<2; kp++)
            {
                D0Candidate D0cand;

                TLorentzVector tlv_kaon;
                TLorentzVector tlv_pion;

                std::vector<RefCountedKinematicParticle> D0Particles;

                double kz=-999., piz=-999.;

                if(kp==0)
                {
                    D0Particles.push_back(pFactory.particle(tracksprefiltered.at(iii).second, kaon_mass, chi, ndf, kaon_sigma)); 
                    D0Particles.push_back(pFactory.particle(tracksprefiltered.at(jjj).second, pion_mass, chi, ndf, pion_sigma));

                    tlv_kaon.SetPtEtaPhiM(pf1.pt(), pf1.eta(), pf1.phi(), mass_kaon);
                    tlv_pion.SetPtEtaPhiM(pf2.pt(), pf2.eta(), pf2.phi(), mass_pion);
                    kz = pf1.vz();
                    piz = pf2.vz();

                }
                else
                {
                    D0Particles.push_back(pFactory.particle(tracksprefiltered.at(jjj).second, kaon_mass, chi, ndf, kaon_sigma));
                    D0Particles.push_back(pFactory.particle(tracksprefiltered.at(iii).second, pion_mass, chi, ndf, pion_sigma));

                    tlv_pion.SetPtEtaPhiM(pf1.pt(), pf1.eta(), pf1.phi(), mass_pion);
                    tlv_kaon.SetPtEtaPhiM(pf2.pt(), pf2.eta(), pf2.phi(), mass_kaon);
                    kz = pf2.vz();
                    piz = pf1.vz();
                }

                D0cand.vector = tlv_kaon + tlv_pion;
                //  Float_t D0_mass = D0_part->currentState().mass();
                Float_t D0_mass = D0cand.vector.M();

                /*if (((kp == 0) && oneIsK) || ((kp == 1) && twoIsK)) //if (((kp == 0) && oneIsK && twoIsPi) || ((kp == 1) && twoIsK && oneIsPi)) // The daughters were genmatched
                {
                    countGenmatched = true; 
                    //if (verbosity >= verbosityLevel::debug) std::cout << "D0 mass: " << D0_mass << std::endl; 
                }*/

                // Dedicated track prefiltering for D0
                if(pf1.pt() < 0.5) continue; // TODO: move cuts to outer loop? 
                if(pf2.pt() < 0.5) continue; 
                trackPt = true;     

                if(TMath::Abs(pf1.eta()) > 2.5) continue; 
                if(TMath::Abs(pf2.eta()) > 2.5) continue; 
                trackEta = true;    

                if(!pf1.hasTrackDetails()) continue; 
                if(!pf2.hasTrackDetails()) continue;  
                trackDetails = true;    

                // PID cut 
                if(TMath::Abs(pf1.pdgId())!=211) continue;  
                if(TMath::Abs(pf2.pdgId())!=211) continue;  
                trackPid = true;    

                // Require tracks within a dz windows of the trigger muon vertex 
                Float_t precut_dz = pf1.vz() - muonVertex.position().z();
                if (filldz) nBranches_->dzDistribution->Fill(precut_dz); 
                if (filldz) filldz = false; 
                if(TMath::Abs(precut_dz) > dzThres) continue;   
                if(TMath::Abs(pf2.vz() - muonVertex.position().z()) > dzThres) continue; 
                trackDeltaz = true;     

                // Track quality cuts 
                Bool_t hpflag = pf1.trackHighPurity();
                if(!hpflag) continue;
                if (!(pf2.trackHighPurity())) continue; 
                trackPurity = true;     

                if(pf1.pseudoTrack().hitPattern().numberOfValidPixelHits() < 0) continue;
                if(pf1.pseudoTrack().hitPattern().numberOfValidHits() < 3) continue;
                if(pf2.pseudoTrack().hitPattern().numberOfValidPixelHits() < 0) continue;
                if(pf2.pseudoTrack().hitPattern().numberOfValidHits() < 3) continue;
                trackNumhits = true;    

                if(pf1.pseudoTrack().normalizedChi2() > 100) continue;
                if(pf2.pseudoTrack().normalizedChi2() > 100) continue;
                trackChi2 = true; 

               //   std::cout << "D0 mass = "<< D0_mass << std::endl;
                if(!(D0_mass < (mass_D0 + D0MassWindow) && D0_mass > (mass_D0 - D0MassWindow))) continue;

                bool matchCorrectMass = ((kp == 0) && tracksMatch1) || ((kp == 1) && tracksMatch2); 

                if (matchCorrectMass) nBranches_->D0cutflow->Increment("D0 mass window"); 

                countMasswindow = true; 


                //reconstructing a J/Psi decay
                RefCountedKinematicTree D0Tree = kpvFitter.fit(D0Particles);

                if(D0Tree->isEmpty() || !D0Tree->isValid() || !D0Tree->isConsistent()) continue;

                if (matchCorrectMass) nBranches_->D0cutflow->Increment("D0 kinematic fit"); 

                //creating the particle fitter
                KinematicParticleFitter csFitter;

                // creating the constraint
                KinematicConstraint* D0_constraint = new MassKinematicConstraint(d0_mass, d0_sigma);    // TODO: put outside function 
                //the constrained fit
                D0Tree = csFitter.fit(D0_constraint, D0Tree);

                //getting the J/Psi KinematicParticle
                D0Tree->movePointerToTheTop();
                D0cand.particle = D0Tree->currentParticle();
                if(!D0cand.particle->currentState().isValid()) continue;

                if (matchCorrectMass) nBranches_->D0cutflow->Increment("D0 kinematic fit w. mass constraint"); 

                D0cand.vertex = D0Tree->currentDecayVertex();
                if(!D0cand.vertex->vertexIsValid()) continue;

                if (matchCorrectMass) nBranches_->D0cutflow->Increment("D0 valid vertex "); 

                countVertex = true; 

                D0cand.vprob = TMath::Prob(D0cand.vertex->chiSquared(), D0cand.vertex->degreesOfFreedom()); 
                if(D0cand.vprob < 0.1) continue;

                if (matchCorrectMass) nBranches_->D0cutflow->Increment("D0 verteex probability"); 

                //nBranches_->D0cutflowGenmatch->Increment("Vertex prob"); 

                
                helper::calculateIPvariables(extrapolator, D0cand.particle, D0cand.vertex, muonVertex, D0cand); //D0cand.calculateIPvariables(extrapolator, muonVertex); //calculateIPvariables(D0cand, extrapolator, muonVertex); 

                //    if(Taucand.fls3d < 3) continue;

                //if ((((kp == 0) && oneIsK) || ((kp == 1) && twoIsK)) && (verbosity >= verbosityLevel::debug)) std::cout << "D0 flsig: " << D0cand.fsig << std::endl; 

                nBranches_->histoD0Flsig->Fill(D0cand.fsig); 

                // 6.1.2020 commented out
                if(D0cand.fsig < 2) continue;

                if (matchCorrectMass) nBranches_->D0cutflow->Increment("D0 flight significance"); 

                countFlightsig = true; 

                D0cand.pt = D0cand.particle->currentState().globalMomentum().perp();

                D0cand.eta = D0cand.particle->currentState().globalMomentum().eta(); 
                D0cand.phi = D0cand.particle->currentState().globalMomentum().phi();

                D0cand.drFit = reco::deltaR(D0cand.vector.Eta(), D0cand.vector.Phi(), D0cand.eta, D0cand.phi); 

                D0cand.mu_alpha = reco::deltaR(muon.eta(), muon.phi(), D0cand.particle->currentState().globalMomentum().eta(), D0cand.particle->currentState().globalMomentum().phi()); 

                D0cand.q = charge; 


                D0cand.legacyMaxdr = reco::deltaR(tlv_kaon.Eta(), tlv_kaon.Phi(), tlv_pion.Eta(), tlv_pion.Phi()); 

                D0cand.r = max(reco::deltaR(D0cand.particle->currentState().globalMomentum().eta(), D0cand.particle->currentState().globalMomentum().phi(), tlv_kaon.Eta(), tlv_kaon.Phi()), reco::deltaR(D0cand.particle->currentState().globalMomentum().eta(), D0cand.particle->currentState().globalMomentum().phi(), tlv_pion.Eta(), tlv_pion.Phi()));

                if (isMC) 
                {
                    int matchK = 0, matchpi = 0; 
                    for(unsigned int i=0; i < genParticles_->size(); i++)
                    {
                        const reco::GenParticle* currentGen = &(genParticles_->at(i)); 
    
                        if(reco::deltaR(tlv_kaon.Eta(), tlv_kaon.Phi(), currentGen->eta(), currentGen->phi()) < fGenMatchDrThres &&
                            tlv_kaon.Pt()/currentGen->pt() > fGenMatchPtRmin &&
                            tlv_kaon.Pt()/currentGen->pt() < fGenMatchPtRmax)
                        {
                             matchK++;
                             D0cand.genkstr = helper::genInfo::getParticleName(currentGen->pdgId(), particleDataHandle);
                             auto currentNode = currentGen; 
                             while(currentNode->mother() != nullptr) 
                             {
                                currentNode = static_cast<const reco::GenParticle*>(currentNode->mother());
                                D0cand.genkstr = helper::genInfo::getParticleName(currentNode->pdgId(), particleDataHandle) + " -> " + D0cand.genkstr;  
                             }
                                
                        }

                        if(reco::deltaR(tlv_pion.Eta(), tlv_pion.Phi(), currentGen->eta(), currentGen->phi()) < fGenMatchDrThres &&
                            tlv_pion.Pt()/currentGen->pt() > fGenMatchPtRmin &&
                            tlv_pion.Pt()/currentGen->pt() < fGenMatchPtRmax)
                        {
                            matchpi++;
                            D0cand.genpistr = helper::genInfo::getParticleName(currentGen->pdgId(), particleDataHandle);
                            auto currentNode = currentGen; 
                             while(currentNode->mother() != nullptr) 
                             {
                                currentNode = static_cast<const reco::GenParticle*>(currentNode->mother()); 
                                D0cand.genpistr = helper::genInfo::getParticleName(currentNode->pdgId(), particleDataHandle) + " -> " + D0cand.genpistr; 
                             }
                        }
                    }
                }


                D0cand.dzK = kz - muon.vz();
                D0cand.dzpi = piz - muon.vz();


                std::vector< RefCountedKinematicParticle > children = D0Tree->finalStateParticles();
                //
                math::PtEtaPhiMLorentzVector fitKaon = daughter_p4(children, 0);
                math::PtEtaPhiMLorentzVector fitPi = daughter_p4(children, 1);
                //
                //  math::PtEtaPhiMLorentzVector tlv_D0 = part1 + part2;

                D0cand.kpt = fitKaon.Pt();
                D0cand.keta = fitKaon.Eta();
                D0cand.kphi = fitKaon.Phi();
                D0cand.pipt = fitPi.Pt();
                D0cand.pieta = fitPi.Eta();
                D0cand.piphi = fitPi.Phi();



                //if(myCand.pt < D0cand.pt)   // TODO: save all candidates 
                //{
                D0cand.kidx = (kp==0 ? iii : jjj);
                D0cand.pidx = (kp==0 ? jjj : iii);
                D0cand.Kaon = (kp==0 ? tracksprefiltered.at(iii).first : tracksprefiltered.at(jjj).first); 
                D0cand.Pion = (kp==0 ? tracksprefiltered.at(jjj).first : tracksprefiltered.at(iii).first); 
                //      D0_vprob_highest = TMath::Prob(D0_vertex->chiSquared(), D0_vertex->degreesOfFreedom());
                D0cand.kq = (kp==0 ? pf1.charge() : pf2.charge());
                D0cand.piq = (kp==0 ? pf2.charge() : pf1.charge());

                // Genmatching
                TLorentzVector matchedPiP4; 
                if (validGenP4) 
                {
                    if ((tlv_kaon.DeltaR(genKP4) < fGenMatchDrThres) && (tlv_kaon.Pt()/genKP4.Pt() < fGenMatchPtRmax) && (tlv_kaon.Pt()/genKP4.Pt() > fGenMatchPtRmin)) D0cand.matchk = true; 
                    for (auto genP4 : genPiP4) 
                    {
                        if ((tlv_pion.DeltaR(genP4) < fGenMatchDrThres) && (tlv_pion.Pt()/genP4.Pt() < fGenMatchPtRmax) && (tlv_pion.Pt()/genP4.Pt() > fGenMatchPtRmin)) 
                        {
                            D0cand.matchpi = true; 
                            matchedPiP4 = genP4; 
                        }
                    }
                    D0cand.match = (D0cand.matchk && D0cand.matchpi); 
                    matchtable.push_back(std::pair<double, bool>(D0cand.pt, D0cand.match)); 
                }

                if (D0cand.match) // Filling the vector of matched gen particles 
                {
                    genVectorsMatched.insert(std::make_pair("K", genKP4)); 
                    genVectorsMatched.insert(std::make_pair("pi", matchedPiP4)); 
                    countGenmatched = true; 
                    //assert(matchCorrectMass); 
                }


                /*if (isMC) {
                    matchtable.push_back(std::pair<double, bool>(D0cand.pt, D0cand.match)); 
                    //D0cand.genmatched = genmatched; 
                }*/

                //if (genmatched or !isMC) myCands.push_back(D0cand); 
                if (D0cand.mu_alpha > 1.) myCands.push_back(D0cand); 
                //}

                delete D0_constraint; 


            }

            //for (auto pion : genD0Pis.at(0)) 
            //{
               // Double_t dr = reco::deltaR(pf2.eta(), pf2.phi(), pion->eta(), pion->phi()); 
            //}
        }
    }

    //if (myCands.size()>0) nBranches_->GenMatchCutflow->Increment("D0 reco"); 

    if (validGenP4) 
    {
  	  // Sort the table according to pT 
	    sort(matchtable.rbegin(), matchtable.rend()); // works 
        std::cout << "D0 collection size: " << std::endl; 
	    for (unsigned int i=0; i<matchtable.size(); i++) 
	    {
            std::cout << "matched : " << matchtable.at(i).second << std::endl; 
	        if (matchtable.at(i).second) 
            {
                nBranches_->D0GenmatchedPtRank = i;
                //nBranches_->GenMatchCutflow->Increment("D0 gen matched"); 
            }
	    }
	}

    // Filling the cutflow
    if (countInitial) 
    {
        nBranches_->D0cutflowGenmatch->Increment("Initial"); 
    }
    if (countGenmatched) 
    {
        nBranches_->D0cutflowGenmatch->Increment("Genmatched"); 
        if (tracksmatched) nBranches_->GenMatchCutflow->Increment("D0 genmatched"); 
    }
    if (trackPt) 
    {
        nBranches_->D0cutflowGenmatch->Increment("track pT"); 
        if (tracksmatched) nBranches_->GenMatchCutflow->Increment("D0 track pT"); 
    }
    if (trackEta) 
    {
        nBranches_->D0cutflowGenmatch->Increment("track eta"); 
        if (tracksmatched) nBranches_->GenMatchCutflow->Increment("D0 track eta"); 
    }
    if (trackDetails) 
    {
        nBranches_->D0cutflowGenmatch->Increment("track details"); 
        if (tracksmatched) nBranches_->GenMatchCutflow->Increment("D0 track details"); 
    }
    if (trackPid) 
    {
        nBranches_->D0cutflowGenmatch->Increment("track PID"); 
        if (tracksmatched) nBranches_->GenMatchCutflow->Increment("D0 track PID"); 
    }
    if (trackDeltaz) 
    {
        nBranches_->D0cutflowGenmatch->Increment("track dz"); 
        if (tracksmatched) nBranches_->GenMatchCutflow->Increment("D0 track dz"); 
    }
    if (trackPurity) 
    {
        nBranches_->D0cutflowGenmatch->Increment("track purity"); 
        if (tracksmatched) nBranches_->GenMatchCutflow->Increment("D0 track purity"); 
    }
    if (trackNumhits) 
    {
        nBranches_->D0cutflowGenmatch->Increment("track num hits"); 
        if (tracksmatched) nBranches_->GenMatchCutflow->Increment("D0 track num hits"); 
    }
    if (trackChi2) 
    {
        nBranches_->D0cutflowGenmatch->Increment("track Chi2"); 
        if (tracksmatched) nBranches_->GenMatchCutflow->Increment("D0 track Chi2"); 
    }
    if (countMasswindow) 
    {
        nBranches_->D0cutflowGenmatch->Increment("Mass window"); 
        if (tracksmatched) nBranches_->GenMatchCutflow->Increment("D0 mass window"); 
    }
    if (countVertex) 
    {
        nBranches_->D0cutflowGenmatch->Increment("Vertex fit"); 
        if (tracksmatched) nBranches_->GenMatchCutflow->Increment("D0 vertex fit"); 
    }
    if (countFlightsig) 
    {
        nBranches_->D0cutflowGenmatch->Increment("Flight significance"); 
        if (tracksmatched) nBranches_->GenMatchCutflow->Increment("D0 flight significance"); 
    }

    
    return myCands; 
}


std::vector<DstarCandidate> B0DstarTauNuNtuplizer::reconstructDstarCandidate(const PFtrackCollection& tracksprefiltered, const std::vector<D0Candidate>& D0cands, const AnalyticalImpactPointExtrapolator& extrapolator, std::unordered_map<std::string, TLorentzVector>& genVectorsMatched, const pat::Muon& muon) 
{
    DstarCandidate myCand; 
    std::vector<DstarCandidate> cands;

    // Unpacking the gen particles
    std::vector<TLorentzVector> genPisP4; 
    int validGenP4 = 0; 
    if (isMC) {
        if (genPis.size() > 0) 
        {
            for (auto genparticle : genPis) 
            {
                //const reco::GenParticle* genparticle = genPis.at(0); 
                assert(genparticle != nullptr); 
                if (TMath::Abs(genparticle->pdgId()) == 211) 
                {
                    TLorentzVector P4; 
                    P4.SetPtEtaPhiM(genparticle->pt(), genparticle->eta(), genparticle->phi(), genparticle->mass());
                    genPisP4.push_back(P4); 
                    validGenP4 +=10; 
                }
                else 
                {
                    std::cerr << "ERROR: Additional decay product of D0 with PDGID: " << genparticle->pdgId() << " remaining after filtering. " << std::endl; 
                    validGenP4 = -9999; 
                }
            //assert(validGenP4 == 10); 
            }
        }
    }

    std:vector<std::pair<double, bool> > matchtable; 

    bool countGenmatched = false, countMasswindow = false, countVertex = false, countFlightsig = false, countDstarcharge = false; 
    bool trackPt = false, trackEta = false, trackDetails = false, trackPid = false, trackDeltaz = false, trackPurity = false, trackNumhits = false, trackChi2 = false; 

    //if (verbosity >= verbosityLevel::debug) std::cout << "Genmatch gen slowPion (pt, eta, phi): " << genPisP4.Pt() << ", " << genPisP4.Eta() << ", " << genPisP4.Phi() << std::endl; 

    if (verbosity >= verbosityLevel::info) std::cout << "Num D0 candidates: " << D0cands.size() << std::endl; 
    //assert(D0cands.size() == 1); 

    for (auto D0cand : D0cands) 
    { 
        for(int kkk = 0; kkk < static_cast<int>(tracksprefiltered.size()); kkk ++)
        {
            const pat::PackedCandidate* pf = &(*(tracksprefiltered.at(kkk).first));    

            TLorentzVector cand; 
            cand.SetPtEtaPhiM(pf->pt(), pf->eta(), pf->phi(), mass_pion);
            //if (isMC) 
            //{
            //    if (!(validGenP4 && (cand.DeltaR(genPisP4) < fGenMatchDrThres) && (cand.Pt()/genPisP4.Pt() < fGenMatchPtRmax) && (cand.Pt()/genPisP4.Pt() > fGenMatchPtRmin))) continue;    

            //    if (verbosity >= verbosityLevel::debug) std::cout << "Genmatch \tmatched track (pt, eta, phi): " << pf->pt() << ", " << pf->eta() << ", " << pf->phi() << std::endl;    

            //    countGenmatched = true; 
            //}

            // Dedicated track prefiltering for D0
            if(pf->pt() < 0.5) continue;  
            trackPt = true;     

            if(TMath::Abs(pf->eta()) > 2.5) continue; 
            trackEta = true;    

            if(!pf->hasTrackDetails()) continue;   
            trackDetails = true;    

            // PID cut 
            if(TMath::Abs(pf->pdgId())!=211) continue;    
            trackPid = true;    

            // Require tracks within a dz windows of the trigger muon vertex 
            Float_t precut_dz = pf->vz() - muonVertex.position().z();
            nBranches_->dzDistributionSlowPi->Fill(precut_dz);
            if(TMath::Abs(precut_dz) > dzThres) continue;        

            trackDeltaz = true;
            // Track quality cuts 
            Bool_t hpflag = pf->trackHighPurity();
            if(!hpflag) continue;
            trackPurity = true;     

            if(pf->pseudoTrack().hitPattern().numberOfValidPixelHits() < 0) continue;
            if(pf->pseudoTrack().hitPattern().numberOfValidHits() < 3) continue;
            trackNumhits = true;    

            if(pf->pseudoTrack().normalizedChi2() > 100) continue;
            trackChi2 = true; 

            //std::cout << "Kinematics of slow pion (pt, eta, phi): (" << cand.Pt() << ", " << cand.Eta() << ", " << cand.Phi() <<") " << std::endl; 

            bool particleMatch = (trackMatching.at(kkk) == 3) && D0cand.match; // && !alreadyMatched

            if (particleMatch) nBranches_->Dstarcutflow->Increment("Initial"); 

            if(kkk==D0cand.kidx || kkk == D0cand.pidx) continue;    

            if (particleMatch) nBranches_->Dstarcutflow->Increment("No overlap with D0"); 

            if(pf->charge()!=D0cand.piq) continue;    

            if (particleMatch) nBranches_->Dstarcutflow->Increment("Dstar charge"); 

            countDstarcharge = true; 

            DstarCandidate Dstarcand;  

            bool genmatched = false;  

            std::vector<RefCountedKinematicParticle> DstarParticles;    

        //    DstarParticles.push_back(pFactory.particle(tracks[kidx], kaon_mass, chi, ndf, kaon_sigma));
        //    DstarParticles.push_back(pFactory.particle(tracks[pidx], pion_mass, chi, ndf, pion_sigma));
            DstarParticles.push_back(pFactory.particle(tracksprefiltered.at(kkk).second, pion_mass, chi, ndf, pion_sigma));
            DstarParticles.push_back(D0cand.particle);  
    

        //    TLorentzVector tlv_D0;
            TLorentzVector tlv_spion;
        //    tlv_D0.SetPtEtaPhiM(Dstarcand.D0.particle->currentState().globalMomentum().perp(),
        //          Dstarcand.D0.particle->currentState().globalMomentum().eta(),
        //          Dstarcand.D0.particle->currentState().globalMomentum().phi(),
        //          Dstarcand.D0.particle->currentState().mass());    
    

            tlv_spion.SetPtEtaPhiM(pf->pt(), pf->eta(), pf->phi(), pion_mass);
        //    TLorentzVector tlv_Ds = tlv_D0 + tlv_spion;
            Dstarcand.vector = D0cand.vector + tlv_spion;
            Float_t Ds_mass = Dstarcand.mass();     

        //    Float_t Dsmass = Ds_part->currentState().mass();
        //    std::cout << "Ds mass = " << Ds_mass << std::endl;
            if(!(Ds_mass < (mass_Dstar + DstarMassWindow) && Ds_mass > (mass_Dstar - DstarMassWindow))) continue; 

           if (particleMatch) nBranches_->Dstarcutflow->Increment("Dstar mass window"); 

            countMasswindow = true; 

            //reconstructing a J/Psi decay
            RefCountedKinematicTree DsTree = kpvFitter.fit(DstarParticles); 

            if(DsTree->isEmpty() || !DsTree->isValid() || !DsTree->isConsistent()) continue;    

            if (particleMatch) nBranches_->Dstarcutflow->Increment("Dstar kinematic fit"); 

            //creating the particle fitter
            KinematicParticleFitter csFitter;   

            // creating the constraint
            KinematicConstraint* Ds_constraint = new MassKinematicConstraint(ds_mass, ds_sigma);
            //the constrained fit
            DsTree = csFitter.fit(Ds_constraint, DsTree);   

            //getting the J/Psi KinematicParticle
            DsTree->movePointerToTheTop();
            Dstarcand.particle = DsTree->currentParticle();
            if(!Dstarcand.particle->currentState().isValid()) continue; 

            if (particleMatch) nBranches_->Dstarcutflow->Increment("Dstar kinematic fit w. mass constraint"); 

            Dstarcand.vertex = DsTree->currentDecayVertex();
            if(!Dstarcand.vertex->vertexIsValid()) continue;    

            if (particleMatch) nBranches_->Dstarcutflow->Increment("Dstar valid vertex "); 

            Dstarcand.vprob = TMath::Prob(Dstarcand.vertex->chiSquared(), Dstarcand.vertex->degreesOfFreedom());
            if(Dstarcand.vprob < 0.1) continue; 

            nBranches_->histoDstarVProb->Fill(Dstarcand.vprob); 

            if (particleMatch) nBranches_->Dstarcutflow->Increment("Dstar vertex probability"); 

            countVertex = true; 

            //bool vertexFitError = Dstarcand.calculateIPvariables(extrapolator, muonVertex, nBranches_->vertexFitStats); //calculateIPvariables(Dstarcand, extrapolator, muonVertex); 
            helper::calculateIPvariables(extrapolator, Dstarcand.particle, Dstarcand.vertex, muonVertex, Dstarcand);
            // if (vertexFitError) 
            // {
            //     // Fill some histograms
            //     nBranches_->histDstarVtxPisPt->Fill(pf->pt()); // TODO: make these quantities a branch 
            //     nBranches_->histDstarVtxPisEta->Fill(pf->eta()); 
            //     nBranches_->histDstarVtxPisPhi->Fill(pf->phi()); 
            //     nBranches_->histDstarVtxPisDz->Fill(precut_dz); 
            //     nBranches_->histDstarVtxDstarFl->Fill(Dstarcand.fl3d); 
            //     nBranches_->histDstarVtxKaonPt->Fill(D0cand.Kaon->pt()); 
            //     nBranches_->histDstarVtxKaonEta->Fill(D0cand.Kaon->eta()); 
            //     nBranches_->histDstarVtxKaonPhi->Fill(D0cand.Kaon->phi()); 
            //     nBranches_->histDstarVtxKaonDz->Fill(D0cand.Kaon->vz() - muonVertex.position().z()); 
            //     nBranches_->histDstarVtxD0Fl->Fill(D0cand.fl3d); 
            //     nBranches_->histDstarVtxPionPt->Fill(D0cand.Pion->pt()); 
            //     nBranches_->histDstarVtxPionEta->Fill(D0cand.Pion->eta()); 
            //     nBranches_->histDstarVtxPionPhi->Fill(D0cand.Pion->phi()); 
            //     nBranches_->histDstarVtxPionDz->Fill(D0cand.Pion->vz() - muonVertex.position().z()); 
            // }

            nBranches_->histoDstarFlsig->Fill(Dstarcand.fsig);  

            //    if(Taucand.fls3d < 3) continue;   

            // 6.1.2020 commented out
            if(Dstarcand.fsig < 2) continue;   

            if (particleMatch) nBranches_->Dstarcutflow->Increment("Dstar flight significance"); 

            countFlightsig = true; 

            Dstarcand.pt = Dstarcand.particle->currentState().globalMomentum().perp();  

            Dstarcand.eta = Dstarcand.particle->currentState().globalMomentum().eta(); 
            Dstarcand.phi = Dstarcand.particle->currentState().globalMomentum().phi();

            Dstarcand.mu_alpha = reco::deltaR(muon.eta(), muon.phi(), Dstarcand.particle->currentState().globalMomentum().eta(), Dstarcand.particle->currentState().globalMomentum().phi()); 


            std::vector< RefCountedKinematicParticle > children = DsTree->finalStateParticles();

            assert(children.size() == 2);
            math::PtEtaPhiMLorentzVector finalState1 = daughter_p4(children, 0); // Here it has only 2 candidates
            math::PtEtaPhiMLorentzVector finalState2 = daughter_p4(children, 1);
            //math::PtEtaPhiMLorentzVector finalState3 = daughter_p4(children, 2);

            Dstarcand.legacyMaxdr = reco::deltaR(finalState1.eta(), finalState1.phi(), finalState2.eta(), finalState2.phi()); // We fill this here, as we don't want to have one refit value per B candidate 
            //double dR_13 = reco::deltaR(finalState1.eta(), finalState1.phi(), finalState3.eta(), finalState3.phi()); 
            //double dR_23 = reco::deltaR(finalState2.eta(), finalState2.phi(), finalState3.eta(), finalState3.phi()); 

            Dstarcand.pispt = finalState1.Pt(); 
            Dstarcand.piseta = finalState1.Eta(); 
            Dstarcand.pisphi = finalState1.Phi();

            Dstarcand.r = max(reco::deltaR(D0cand.particle->currentState().globalMomentum().eta(), D0cand.particle->currentState().globalMomentum().phi(), finalState1.Eta(), finalState1.Phi()), reco::deltaR(D0cand.particle->currentState().globalMomentum().eta(), D0cand.particle->currentState().globalMomentum().phi(), finalState2.Eta(), finalState2.Phi()));
    

            //    std::vector< RefCountedKinematicParticle > children = DsTree->finalStateParticles();  

            //    std::cout << "# of sizes for Dstar (should be 2) = " << children.size() << std::endl; 

            //    math::PtEtaPhiMLorentzVector part1 = daughter_p4(children, 0);
            //math::PtEtaPhiMLorentzVector part2 = daughter_p4(children, 1);    

            //    math::PtEtaPhiMLorentzVector tlv_Ds = part1 + part2;  

            TLorentzVector matchedP4; 
            for (auto genP4 : genPisP4) 
            {
                if (validGenP4 && (tlv_spion.DeltaR(genP4) < fGenMatchDrThres) && (tlv_spion.Pt()/genP4.Pt() < fGenMatchPtRmax) && (tlv_spion.Pt()/genP4.Pt() > fGenMatchPtRmin)) 
                {
                    genmatched = true; 
                    matchedP4 = genP4; 
                }
            }

            if (isMC) 
            {
                matchtable.push_back(std::pair<double, bool>(Dstarcand.pt, D0cand.match && genmatched)); 

                int matchpi = 0; 
                for(unsigned int i=0; i < genParticles_->size(); i++)
                {
                    const reco::GenParticle* currentGen = &(genParticles_->at(i)); 

                    if(reco::deltaR(tlv_spion.Eta(), tlv_spion.Phi(), currentGen->eta(), currentGen->phi()) < fGenMatchDrThres &&
                        tlv_spion.Pt()/currentGen->pt() > fGenMatchPtRmin &&
                        tlv_spion.Pt()/currentGen->pt() < fGenMatchPtRmax)
                    {
                        matchpi++;
                        Dstarcand.genpistr = helper::genInfo::getParticleName(currentGen->pdgId(), particleDataHandle);
                        auto currentNode = currentGen; 
                         while(currentNode->mother() != nullptr) 
                         {
                            currentNode = static_cast<const reco::GenParticle*>(currentNode->mother()); 
                            Dstarcand.genpistr = helper::genInfo::getParticleName(currentNode->pdgId(), particleDataHandle) + " -> " + Dstarcand.genpistr; 
                         }
                    }
                }
            }

            //if(isMC) // myCand.pt < Dstarcand.pt // TODO: see what to do in case of signal 
            //{
            //    if (genmatched) 
            //    {
            ////      Ds_vprob_highest = TMath::Prob(Ds_vertex->chiSquared(), Ds_vertex->degreesOfFreedom());
            //    //sidx = kkk;
            //        Dstarcand.qsp = pf.charge(); 
            //        Dstarcand.D0 = D0cand;  

            //        myCand = Dstarcand; 
            //    }
            //}
            //else 
            Dstarcand.pisq = pf->charge(); 
            Dstarcand.D0 = D0cand;  
            Dstarcand.spidx = kkk; 
            Dstarcand.sPion = tracksprefiltered.at(kkk).first; 
            Dstarcand.match = (D0cand.match && genmatched); 

            Dstarcand.dzpi = pf->vz() - muon.vz();

            if (Dstarcand.match) 
            {
                genVectorsMatched.insert(std::make_pair("pis", matchedP4)); 
                countGenmatched = true; 
            }

                    //myCand = Dstarcand; 

            if (Dstarcand.mu_alpha > 1.) cands.push_back(Dstarcand); // Fill all candidates
        }

    }

    //if (myCand.pt != -1.) nBranches_->GenMatchCutflow->Increment("Dstar reco"); 

    if (isMC && (!tauonly)) // TODO: fix this 
    {
    	// Sort the table according to pT 
	    sort(matchtable.rbegin(), matchtable.rend()); // works 
	    for (unsigned int i=0; i<matchtable.size(); i++) 
	    {
	        if (matchtable.at(i).second) 
            {
                nBranches_->DstarGenmatchedPtRank = i;
                //nBranches_->GenMatchCutflow->Increment("pis gen matched"); 
            }
	    }
	}

    if (countGenmatched && tracksmatched) 
    {
        nBranches_->GenMatchCutflow->Increment("Dstar genmatched"); 
        if (trackPt) nBranches_->GenMatchCutflow->Increment("Dstar track pt"); 
        if (trackEta) nBranches_->GenMatchCutflow->Increment("Dstar track eta"); 
        if (trackDetails) nBranches_->GenMatchCutflow->Increment("Dstar track details"); 
        if (trackPid) nBranches_->GenMatchCutflow->Increment("Dstar track PID"); 
        if (trackDeltaz) nBranches_->GenMatchCutflow->Increment("Dstar track dz"); 
        if (trackPurity) nBranches_->GenMatchCutflow->Increment("Dstar tracl purity"); 
        if (trackNumhits) nBranches_->GenMatchCutflow->Increment("Dstar track num hits"); 
        if (trackChi2) nBranches_->GenMatchCutflow->Increment("Dstar track #{Chi}2"); 
        if (countDstarcharge) nBranches_->GenMatchCutflow->Increment("Dstar charge"); 
        if (countMasswindow) nBranches_->GenMatchCutflow->Increment("Dstar mass window"); 
        if (countVertex) nBranches_->GenMatchCutflow->Increment("Dstar vertex fit"); 
        if (countFlightsig) nBranches_->GenMatchCutflow->Increment("Dstar flight significance"); 
    }

    sort(cands.begin(), cands.end(), std::greater<DstarCandidate>()); // Sorting the candidates according to pT 

    return cands; // TODO: maybe also put out a vector here to avoid problems 
}

void B0DstarTauNuNtuplizer::filterPFcandidatesDNN(std::vector<PiTrackCandidate>& trackcollection, const DstarCandidate& DstarCand) 
{
    std::vector<pfcand> pfcands;
    std::vector<PiTrackCandidate> mycands; 

    //      std::vector<pat::PackedCandidate> pfmuon;


   std::vector<Float_t> mydnn_1prong;
   std::vector<Float_t> mydnn_otherB;
   std::vector<Float_t> mydnn_pu;
  //  std::vector<Float_t> mydnn_old;

    
  //  Int_t npf_before_dnn = 0;
  //  Int_t npf_qr = 0;


    Int_t count_dnn = 0;
    //    Int_t count_dnn_v2 = 0;
    Int_t count_dnn_muon = 0;
    
    //for(size_t imu = 0; imu < muoncollection_selected.size(); imu++){
      
      // Hack: using the D0 daughters instead of the J/Psi muons 
      data.tensor<float, 3>()(0, 0, 0) = DstarCand.particle->currentState().globalMomentum().eta();
      data.tensor<float, 3>()(0, 0, 1) = DstarCand.particle->currentState().globalMomentum().phi();
      data.tensor<float, 3>()(0, 0, 2) = TMath::Log(DstarCand.particle->currentState().globalMomentum().perp());
      data.tensor<float, 3>()(0, 0, 3) = DstarCand.pisq;
      data.tensor<float, 3>()(0, 0, 4) = 0;
      data.tensor<float, 3>()(0, 0, 5) = 0;
      data.tensor<float, 3>()(0, 0, 6) = 0;
      data.tensor<float, 3>()(0, 0, 7) = 0;
      data.tensor<float, 3>()(0, 0, 8) = 0;
      data.tensor<float, 3>()(0, 0, 9) = 0;
      data.tensor<float, 3>()(0, 0, 10) = 0;
      data.tensor<float, 3>()(0, 0, 11) = 0;
      data.tensor<float, 3>()(0, 0, 12) = 1;

      //data.tensor<float, 3>()(0, 1, 0) = DstarCand.D0.Pion->eta();
      //data.tensor<float, 3>()(0, 1, 1) = DstarCand.D0.Pion->phi();
      //data.tensor<float, 3>()(0, 1, 2) = TMath::Log(DstarCand.D0.Pion->pt());
      //data.tensor<float, 3>()(0, 1, 3) = DstarCand.D0.Pion->charge();
      //data.tensor<float, 3>()(0, 1, 4) = 0;
      //data.tensor<float, 3>()(0, 1, 5) = 0;
      //data.tensor<float, 3>()(0, 1, 6) = 0;
      //data.tensor<float, 3>()(0, 1, 7) = 0;
      //data.tensor<float, 3>()(0, 1, 8) = 0;
      //data.tensor<float, 3>()(0, 1, 9) = 0;
      //data.tensor<float, 3>()(0, 1, 10) = 0;
      //data.tensor<float, 3>()(0, 1, 11) = 0;
      //data.tensor<float, 3>()(0, 1, 12) = 1;
      
//      data_v2.tensor<float, 3>()(0, count_dnn_v2, 0) = muoncollection_selected[imu].eta();
//      data_v2.tensor<float, 3>()(0, count_dnn_v2, 1) = muoncollection_selected[imu].phi();
//      data_v2.tensor<float, 3>()(0, count_dnn_v2, 2) = TMath::Log(muoncollection_selected[imu].pt());
//      data_v2.tensor<float, 3>()(0, count_dnn_v2, 3) = muoncollection_selected[imu].charge();
//      data_v2.tensor<float, 3>()(0, count_dnn_v2, 4) = 0;
//      data_v2.tensor<float, 3>()(0, count_dnn_v2, 5) = 0;
//      data_v2.tensor<float, 3>()(0, count_dnn_v2, 6) = 0;
//      data_v2.tensor<float, 3>()(0, count_dnn_v2, 7) = 0;
//      data_v2.tensor<float, 3>()(0, count_dnn_v2, 8) = 0;
//      data_v2.tensor<float, 3>()(0, count_dnn_v2, 9) = 0;
//      data_v2.tensor<float, 3>()(0, count_dnn_v2, 10) = 0;
//      data_v2.tensor<float, 3>()(0, count_dnn_v2, 11) = 0;
//      data_v2.tensor<float, 3>()(0, count_dnn_v2, 12) = 0;
//      data_v2.tensor<float, 3>()(0, count_dnn_v2, 13) = 0;
//      data_v2.tensor<float, 3>()(0, count_dnn_v2, 14) = 0;
//      data_v2.tensor<float, 3>()(0, count_dnn_v2, 15) = 0;
//      data_v2.tensor<float, 3>()(0, count_dnn_v2, 16) = 1;
      

      //      label.matrix<int>()(0, count_dnn) = 0;
      //      label_perEVT.matrix<int>()(0, count_dnn) = 0;
      label.matrix<int>()(0, count_dnn) = 0;
      //      label_v2.matrix<int>()(0, count_dnn) = 0;
      
      //count_dnn_muon++;
      //count_dnn++;
      count_dnn+=1; 
      count_dnn_muon+=1; 
      //      count_dnn_v2++;
      
    //}




    //    std::cout << "step1 " << count_dnn_muon << " " << count_dnn << std::endl;
/////    for( size_t ii = 0; ii < packedpfcandidates_->size(); ++ii ){   
/////   
/////      pat::PackedCandidate pf = (*packedpfcandidates_)[ii];
/////   
/////   
/////      if(!pf.hasTrackDetails()) continue;
/////      Float_t precut_dz = pf.vz() - closestVertex.position().z();
/////      if(TMath::Abs(precut_dz) > c_dz) continue;
/////      //      if(pf.vertexRef()->z()!=closestVertex.position().z()) continue;
/////
/////      npf_qr++;
/////   
/////      if(pf.pt() < 0.5) continue;
/////   
/////      Bool_t hpflag = pf.trackHighPurity();
/////      if(!hpflag) continue;
/////      if(pf.pseudoTrack().hitPattern().numberOfValidPixelHits() < 0) continue;
/////      if(pf.pseudoTrack().hitPattern().numberOfValidHits() < 3) continue;
/////      if(pf.pseudoTrack().normalizedChi2() > 100) continue;
/////   
/////      if(TMath::Abs(pf.pdgId())!=211) continue; 
/////      if(TMath::Abs(pf.eta()) > 2.5) continue; 
/////
/////
/////
/////
/////      ////////// prefiltering by the distance between J/psi and the tau candidate
/////
/////
////////      reco::TransientTrack  _track = (*builder).build(pf.pseudoTrack());
////////      TrajectoryStateOnSurface _tsos_pf = extrapolator.extrapolate(_track.impactPointState(), jpsi_vertex->position());
////////    
////////      //      VertexDistance3D _a3d_pf;  
////////      
////////      std::pair<bool,Measurement1D> _cur3DIP_pf = aux.absoluteImpactParameter3D(_tsos_pf, jpsi_vertex);
////////      
////////      Float_t _pvip_pf = _cur3DIP_pf.second.value();
////////    
////////      
////////      if(_pvip_pf > 0.03) continue;
/////
/////
/////      npf_efore_dnn++; 
/////
/////      ////////// prefiltering ////////////////////////////////////////////////////////
/////
/////
/////      pfcand _cand_ = {
/////   (Int_t)ii,
/////   (Float_t) _pvip_pf,
/////   (Float_t) abs(precut_dz)
/////      };
/////     
/////      pfcands.push_back(_cand_);
/////    }
/////
/////    //    if(pfcands.size()>30) return false;
/////
/////
/////    //sorting by distance to the vertex
/////    sort(pfcands.begin(), pfcands.end());

      const int numPFtoConsider = min(static_cast<int>(trackcollection.size()), numberofDNN - count_dnn_muon); // TODO: adjust max here 

    for(int ic = 0; ic < numPFtoConsider; ic++){
      //      Int_t idx = pfcands[ic].cand_idx;


      const pat::PackedCandidate &pf = *trackcollection.at(ic).pf(); //(*packedpfcandidates_)[idx];
      const PiTrackCandidate& cand = trackcollection.at(ic); 

      //      std::cout << ic << " " << pf.pt() << std::endl;

      //      if(pfcands[ii].pfaux.doca3d < -0.04 || pfcands[ii].pfaux.doca3d > 0.06) continue;
      //      if(pfcands[ii].pfaux.dr_jpsi > 1.) continue;

      //      if(attr.doca3d < -0.04 || attr.doca3d > 0.06) continue;
      //if(attr.dr_jpsi > 1.) continue;

      if(count_dnn < numberofDNN){
    data.tensor<float, 3>()(0, count_dnn, 0) = pf.eta();
    data.tensor<float, 3>()(0, count_dnn, 1) = pf.phi();
    data.tensor<float, 3>()(0, count_dnn, 2) = TMath::Log(pf.pt());
    data.tensor<float, 3>()(0, count_dnn, 3) = pf.charge();
    data.tensor<float, 3>()(0, count_dnn, 4) = pf.pvAssociationQuality(); 
    data.tensor<float, 3>()(0, count_dnn, 5) = cand.IPvars.at("Dstarvtx").doca();
    data.tensor<float, 3>()(0, count_dnn, 6) = cand.IPvars.at("Dstarvtx").doca2D();
    data.tensor<float, 3>()(0, count_dnn, 7) = cand.IPvars.at("Dstarvtx").docaError();
    data.tensor<float, 3>()(0, count_dnn, 8) = cand.IPvars.at("Dstarvtx").doca2DError();
    data.tensor<float, 3>()(0, count_dnn, 9) = cand.dzToPV;
    data.tensor<float, 3>()(0, count_dnn, 10) = cand.dzToClosestVtx;
    data.tensor<float, 3>()(0, count_dnn, 11) = cand.dzToClosestVtx; //cand.near_dz;
    data.tensor<float, 3>()(0, count_dnn, 12) = 0;
    
    label.matrix<int>()(0, count_dnn) = 0;

    dnndebugfile << TMath::Log(pf.pt()) << ", " << pf.eta() << ", " << pf.phi() << ", " << pf.charge() << ", " << pf.pvAssociationQuality() << ", " << cand.IPvars.at("Dstarvtx").doca() << ", " << cand.IPvars.at("Dstarvtx").doca2D() << ", " << cand.IPvars.at("Dstarvtx").docaError() << ", " << cand.IPvars.at("Dstarvtx").doca2DError() << ", " << cand.dzToPV << ", " << cand.pvAssociationQuality << ", " << cand.dzToClosestVtx << std::endl; 

//  label.matrix<int>()(0, count_dnn) = 0;
    //  label_perEVT.matrix<int>()(0, count_dnn) = 0;
    //  norm.matrix<float>()(0, count_dnn) = float(1);
    //count_dnn_muon++;
    count_dnn++;

    //  std::cout << "step2 " << count_dnn  << "/" << numberofDNN << std::endl;


    
    //  pfcollection.push_back(pf);
    //  pfcollection_id.push_back(idx);
    //  reco::TransientTrack  tt_track = (*builder).build(pf.pseudoTrack());
    //  d.push_back(tt_track);
    //  mypvassociation.push_back(pf.pvAssociationQuality());
    //  mydoca.push_back(pfcands[ic].doca);
      }
    }
    
    //    std::cout << "step3 " << count_dnn  << "/" << numberofDNN << std::endl;
      
    for(int ic=count_dnn; ic < numberofDNN; ic++){
      
      data.tensor<float, 3>()(0, ic, 0) = 0;
      data.tensor<float, 3>()(0, ic, 1) = 0;
      data.tensor<float, 3>()(0, ic, 2) = 0;
      data.tensor<float, 3>()(0, ic, 3) = 0;
      data.tensor<float, 3>()(0, ic, 4) = 0;
      data.tensor<float, 3>()(0, ic, 5) = 0;
      data.tensor<float, 3>()(0, ic, 6) = 0;
      data.tensor<float, 3>()(0, ic, 7) = 0;
      data.tensor<float, 3>()(0, ic, 8) = 0;
      data.tensor<float, 3>()(0, ic, 9) = 0;
      data.tensor<float, 3>()(0, ic, 10) = 0;
      data.tensor<float, 3>()(0, ic, 11) = 0;
      data.tensor<float, 3>()(0, ic, 12) = 0;
    

      label.matrix<int>()(0, ic) = 0;
      //      label.matrix<int>()(0, ic) = 0;
      //      label_perEVT.matrix<int>()(0, ic) = 0;
      //      std::cout << "step4 " << ic  << "/" << numberofDNN << std::endl;
    }

    for (int ibatch = 1; ibatch < batchsize; ibatch++) 
    {
        for(int ic=0; ic < numberofDNN; ic++)
        {   
            data.tensor<float, 3>()(ibatch, ic, 0) = 0;
            data.tensor<float, 3>()(ibatch, ic, 1) = 0;
            data.tensor<float, 3>()(ibatch, ic, 2) = 0;
            data.tensor<float, 3>()(ibatch, ic, 3) = 0;
            data.tensor<float, 3>()(ibatch, ic, 4) = 0;
            data.tensor<float, 3>()(ibatch, ic, 5) = 0;
            data.tensor<float, 3>()(ibatch, ic, 6) = 0;
            data.tensor<float, 3>()(ibatch, ic, 7) = 0;
            data.tensor<float, 3>()(ibatch, ic, 8) = 0;
            data.tensor<float, 3>()(ibatch, ic, 9) = 0;
            data.tensor<float, 3>()(ibatch, ic, 10) = 0;
            data.tensor<float, 3>()(ibatch, ic, 11) = 0;
            data.tensor<float, 3>()(ibatch, ic, 12) = 0;
            

            label.matrix<int>()(ibatch, ic) = 0;
        }
    }


    isTraining.scalar<bool>()() = false;

    std::vector<tensorflow::Tensor> outputs_perPF;
    //std::vector<tensorflow::Tensor> outputs_perEVT_mc;
    //std::vector<tensorflow::Tensor> outputs_perEVT_data;

    if (verbosity >= verbosityLevel::debug) std::cout << "Data shape: " << data.DebugString() << std::endl; 
    if (verbosity >= verbosityLevel::debug) std::cout << "Label shape: " << label.DebugString() << std::endl; 

    tensorflow::run(session, {  { "Placeholder:0", data },  { "Placeholder_1:0", label }, { "Placeholder_2:0", isTraining}} , { "Softmax_2:0" }, &outputs_perPF);
    //tensorflow::run(session_perEVT_mc, {  { "Placeholder:0", data },  { "Placeholder_1:0", label }, { "Placeholder_2:0", isTraining}} , { "Softmax_2:0" }, &outputs_perEVT_mc);
    //tensorflow::run(session_perEVT_data, {  { "Placeholder:0", data },  { "Placeholder_1:0", label }, { "Placeholder_2:0", isTraining}} , { "Softmax_2:0" }, &outputs_perEVT_data);

    if (verbosity >= verbosityLevel::debug) std::cout << "DNN: After running" << std::endl; 

    if (verbosity >= verbosityLevel::debug) std::cout << outputs_perPF.at(0).DebugString() << std::endl;
    //    std::cout << outputs_perEVT_mc[0].DebugString() << std::endl;
    //    std::cout << outputs_perEVT_data[0].DebugString() << std::endl;
      
    auto finalOutputTensor_perPF = outputs_perPF.at(0).tensor<float, 3>();
    std::cout << "Result shape: " << outputs_perPF.at(0).DebugString() << std::endl; 
    //auto finalOutputTensor_perEVT_mc = outputs_perEVT_mc[0].tensor<float, 2>();
    //auto finalOutputTensor_perEVT_data = outputs_perEVT_data[0].tensor<float, 2>();

    if (verbosity >= verbosityLevel::debug) std::cout << "DNN: After result assignment" << std::endl; 

    if (verbosity >= verbosityLevel::info) std::cout << "TrackCollection sizes: " << trackcollection.size() << ", " << count_dnn << std::endl; 


    for(int i=0; i < numPFtoConsider; i++)
    {
      int ic = count_dnn_muon + i; 
      std::cout << "Index values: " << i << ", " << ic << std::endl; 
      assert(i <= min(static_cast<int>(trackcollection.size()), numberofDNN - count_dnn_muon)); 
      assert(i >= 0); 
      assert(ic == i+1); 

      PiTrackCandidate& modifiablecand = trackcollection[i]; 
      //      std::cout << "check: " << ic << " " <<finalOutputTensor_perPF(0, ic, 1) << std::endl;
      std::cout << "Tensor components: " << finalOutputTensor_perPF(0, ic, 0) << ", " << finalOutputTensor_perPF(0, ic, 1) << ", " << finalOutputTensor_perPF(0, ic, 2) << ", " << finalOutputTensor_perPF(0, ic, 3) << std::endl;
      //std::cout << "Result shape: " << finalOutputTensor_perPF.DebugString() << std::endl; 
      if (verbosity >= verbosityLevel::debug) std::cout << "TF data type: " << typeid(finalOutputTensor_perPF(0, ic, 1)).name() << std::endl; 

      modifiablecand.dnn = static_cast<Float_t>(finalOutputTensor_perPF(0, ic, 1));
      modifiablecand.dnn_1prong = static_cast<Float_t>(finalOutputTensor_perPF(0, ic, 2));
      //modifiablecand.dnn_otherB = static_cast<Float_t>(finalOutputTensor_perPF(0, ic, 3));
      //modifiablecand.dnn_pu = static_cast<Float_t>(finalOutputTensor_perPF(0, ic, 4));

      dnnresponsefile << finalOutputTensor_perPF(0, ic, 0) << ", " << finalOutputTensor_perPF(0, ic, 1) << ", " << finalOutputTensor_perPF(0, ic, 2) << std::endl;

      if (modifiablecand.matched) {
        nBranches_->DNNResponseMatch->Fill(static_cast<Float_t>(finalOutputTensor_perPF(0, ic, 1))); 
        nBranches_->DNNResponseBackground->Fill(static_cast<Float_t>(finalOutputTensor_perPF(0, ic, 0))); 
        std::cout << "Matched" << std::endl; 
      }

    }

    return; 

}

bool B0DstarTauNuNtuplizer::genMatchTrack(const pat::PackedCandidate& pf, const TLorentzVector& genParticleP4, Double_t dR) 
{
    dR = reco::deltaR(genParticleP4.Eta(), genParticleP4.Phi(), pf.eta(), pf.phi());
    return ((dR < fGenMatchDrThres) && (pf.pt()/genParticleP4.Pt() < fGenMatchPtRmax) && (pf.pt()/genParticleP4.Pt() > fGenMatchPtRmin)); 
}

TLorentzVector B0DstarTauNuNtuplizer::convertLorentzVector(const math::XYZTLorentzVectorD& myLorentzVector) 
{
    TLorentzVector convertedLorentzVector = TLorentzVector(); 
    convertedLorentzVector.SetPtEtaPhiM(myLorentzVector.Pt(), myLorentzVector.Eta(), myLorentzVector.Phi(), myLorentzVector.M()); 
    return convertedLorentzVector; 
}


std::vector<std::pair<TauCandidate, BCandidate> > B0DstarTauNuNtuplizer::reconstructTauCandidate(edm::Event const & event, std::vector<PiTrackCandidate>& trackcandidates, const DstarCandidate& DstarCand, const std::vector<Float_t>& mydnn, const AnalyticalImpactPointExtrapolator& extrapolator, const pat::Muon& triggerMuon, const PFtrackCollection& preselectedtracks) 
{
    gps.clear(); 

    std::vector<std::pair<TauCandidate, BCandidate> > taus; 

    const int mult = trackcandidates.size(); 
    const int mult3 = mult*mult*mult; 
    nBranches_->Taucutflow->Increment("Initial", mult3); 

    if (trackcandidates.size() < 3) 
    {
    	if (verbosity >= verbosityLevel::warning) std::cerr << "WARNING: less than 3 tracks provided to reconstructTauCandidate to build tau candidate. Returns empty collection. " << std::endl; 
    	return taus; 
    }

    nBranches_->Taucutflow->Increment("Number of tracks", mult3); 

    //Int_t npf_before_dnn = 0;

    Int_t kidx = DstarCand.D0.kidx; // TODO: fix this 
    Int_t pidx = DstarCand.D0.pidx; 
    Int_t sidx = DstarCand.spidx; 

    // Common code for DNN and not 

    // retrieve gen. information
    //Int_t numCand = (size_t)pfcollection_pre.size();
    Int_t numOfch = static_cast<Int_t>(trackcandidates.size()); 


    //std::vector<std::vector<TLorentzVector>> gps;
    std::vector<Int_t> ppdgId;
    std::vector<Int_t> vec_gentaudm;
    std::vector<Int_t> vec_ppdgId;
    std::vector<TLorentzVector> vec_gentaup4;
    std::vector<TLorentzVector> vec_gentau3pp4; 

    // First do genmatch unpacking 
    if(isMC)
    {
        event.getByToken(genParticlesToken_ , genParticles_);
        event.getByToken(genTauToken_, genTaus_);

        TLorentzVector pi1, pi2, pi3; 
        bool pi1set=0, pi2set=0, pi3set=0; 
        int validGenP4 = 0; 
        if (genTauPis.size() > 0) 
        {
            //assert(genTauPis.at(0).size() == 3); 
            std::vector<TLorentzVector> gp; 
            for (size_t m=0; m<genTauPis.at(0).size(); m++) 
            {
                const reco::Candidate* genparticle = genTauPis.at(0).at(m); 
                
                if (TMath::Abs(genparticle->pdgId()) == 211) 
                {
                    if (!pi1set) 
                    {
                        pi1.SetPtEtaPhiM(genparticle->pt(), genparticle->eta(), genparticle->phi(), genparticle->mass()); 
                        pi1set = true; 
                        validGenP4+=1; 
                        gp.push_back(pi1); // TODO: clean this implementation 
                    }
                    else if (!pi2set) 
                    {
                        pi2.SetPtEtaPhiM(genparticle->pt(), genparticle->eta(), genparticle->phi(), genparticle->mass()); 
                        pi2set = true; 
                        validGenP4+=10; 
                        gp.push_back(pi2); 
                    }
                    else if (!pi3set) 
                    {
                        pi3.SetPtEtaPhiM(genparticle->pt(), genparticle->eta(), genparticle->phi(), genparticle->mass()); 
                        pi3set = true; 
                        validGenP4+=100; 
                        gp.push_back(pi3); 
                    }
                    else 
                    {
                        std::cerr << "ERROR: Additional pion daughter of tau with PDGID: " << genparticle->pdgId() << std::endl; 
                        validGenP4 = -9999; 
                    }
                }
                else 
                {
                    std::cerr << "ERROR: Additional decay product of tau with PDGID: " << genparticle->pdgId() << " remaining after filtering. " << std::endl; 
                    validGenP4 = -9999; 
                }
            }
            //assert(validGenP4 == 111); 
            gps.push_back(gp); 
            isgen3 = true; 

        }

        TLorentzVector genvis = pi1 + pi2 + pi3; 

        //////////////////////////
        // check decay mod. To do this, take matching with tau-genjet.
        //////////////////////////
        if (genTau.size() > 0) // TODO: check if this still works 
        {
            Float_t min_gendr = 999;
            Int_t taugendm = -999;

            for(size_t i = 0; i < genTaus_->size(); ++ i)
            {
                const reco::GenJet & TauCand = (*genTaus_)[i];

                reco::Particle::LorentzVector visibleP4 = ((*genTaus_)[i]).p4();

                TLorentzVector visp4;
                visp4.SetPtEtaPhiM(visibleP4.pt(), visibleP4.eta(), visibleP4.phi(), visibleP4.mass());

                Float_t dRgen = genvis.DeltaR(visp4);

                if(dRgen < min_gendr && dRgen < 0.1)
                {
                    min_gendr = dRgen;
                    taugendm = decaymode_id(JetMCTagUtils::genTauDecayMode(TauCand));
                }
            }

            vec_ppdgId.push_back(genTau.at(0)->mother(0)->pdgId());
            vec_gentaudm.push_back(taugendm);
            vec_gentaup4.push_back(genvis); // Would have been for any number of tau daughters

        }

        vec_gentau3pp4.push_back(genvis); // For 3 prong taus (identical to above)


        // Here we will genmatch the tracks of the tau candidates 
        Float_t lastDR1 = 9999., lastDR2 = 9999., lastDR3 = 9999.; 
        bool matched1 = false, matched2 = false, matched3 = false, matched = false; 
        Int_t nMatched1 = 0, nMatched2 = 0, nMatched3 = 0; 

        const pat::PackedCandidate *match1 = nullptr, *match2 = nullptr, *match3 = nullptr; // The candidates that match best the genparticles 

        for (size_t i=0; i<trackcandidates.size(); i++) 
        {
            Int_t idx = i; 
            if (trackcandidates.at(i).pf() == DstarCand.D0.Kaon || trackcandidates.at(i).pf() == DstarCand.D0.Pion || trackcandidates.at(i).pf() == DstarCand.sPion) continue; 
            const pat::PackedCandidate *pf = trackcandidates.at(i).pf().get(); 
            const reco::TransientTrack& track = trackcandidates.at(i).track();
            Float_t dR1 = reco::deltaR(pi1.Eta(), pi1.Phi(), pf->eta(), pf->phi());
            Float_t dR2 = reco::deltaR(pi1.Eta(), pi2.Phi(), pf->eta(), pf->phi());
            Float_t dR3 = reco::deltaR(pi3.Eta(), pi3.Phi(), pf->eta(), pf->phi());

            matched = false; 

            if (genMatchTrack(*pf, pi1)) 
            {
                matched1 = true; 
                nMatched1++; 
                if (dR1 < lastDR1) 
                {
                    lastDR1 = dR1; 
                    match1 = pf; 
                }
                matched = true; 
            }

            if (genMatchTrack(*pf, pi2)) 
            {
                matched2 = true; 
                nMatched2++; 
                if (dR2 < lastDR2) 
                {
                    lastDR2 = dR2; 
                    match2 = pf; 
                }
                matched = true; 
            }
            if (genMatchTrack(*pf, pi3)) 
            {
                matched3 = true; 
                nMatched3++; 
                if (dR3 < lastDR3) 
                {
                    lastDR3 = dR3; 
                    match3 = pf; 
                }
                matched = true; 
            }

            if (matched) // All pf candidates that pass the matching criteria 
            {
                trackcandidates[i].matched = true; // TODO: make a method 
                RefCountedKinematicVertex DstarVertex = DstarCand.vertex; 
                TrajectoryStateOnSurface tsos = extrapolator.extrapolate(trackcandidates.at(i).track().impactPointState(), DstarVertex->position()); 
                std::pair<bool, Measurement1D> _cur3DIP_pf = helper::signedImpactParameter3D(tsos, DstarVertex, muonVertex);
                //VertexDistance3D distanceComputer;
                std::pair<bool, Measurement1D> ip2D = helper::signedTransverseImpactParameter(tsos, DstarVertex, muonVertex);                             
                Float_t dRDstarPiTrack = reco::deltaR(DstarCand.vector.Eta(), DstarCand.vector.Phi(), pf->eta(), pf->phi());                  

                Bool_t isAssociate = static_cast<bool>(pf->vertexRef()->z() == muonVertex.position().z());
                Float_t deltaZtoPV = pf->vz() - muonVertex.position().z();

                nBranches_->track_genmatched_doca.push_back(_cur3DIP_pf.second.value()); 
                nBranches_->track_genmatched_docaerror.push_back(_cur3DIP_pf.second.error()); 
                nBranches_->track_genmatched_docasigma.push_back(_cur3DIP_pf.second.significance()); 
                nBranches_->track_genmatched_dR_Dstar.push_back(dRDstarPiTrack); 
                nBranches_->track_genmatched_doca2D.push_back(ip2D.second.value()); 
                nBranches_->track_genmatched_doca2Derror.push_back(ip2D.second.error()); 
                nBranches_->track_genmatched_docasigma.push_back(ip2D.second.significance()); 
                nBranches_->track_genmatched_eta.push_back(pf->eta()); 
                nBranches_->track_genmatched_pt.push_back(pf->pt()); 
                nBranches_->track_genmatched_phi.push_back(pf->phi()); 
                nBranches_->track_genmatched_charge.push_back(pf->charge()); 
                nBranches_->track_genmatched_isAssociatedToPV.push_back(isAssociate); 
                nBranches_->track_genmatched_dzToPV.push_back(deltaZtoPV); 
                nBranches_->track_genmatched_pvAssociationQuality.push_back(pf->pvAssociationQuality());             

                nBranches_->track_genmatched_chi2.push_back(track.chi2());
		nBranches_->track_genmatched_ndof.push_back(track.ndof());   
                nBranches_->track_genmatched_qoverp.push_back(track.track().qoverp());
                nBranches_->track_genmatched_lambda.push_back(track.track().lambda());
                nBranches_->track_genmatched_phi_orig.push_back(track.track().phi());
                nBranches_->track_genmatched_theta.push_back(track.track().theta());
                nBranches_->track_genmatched_dxy.push_back(track.track().dxy());
                nBranches_->track_genmatched_dsz.push_back(track.track().dsz());
                nBranches_->track_genmatched_dz.push_back(track.track().dz());
         	nBranches_->track_genmatched_vx.push_back(track.track().vx());
                nBranches_->track_genmatched_vy.push_back(track.track().vy());
                nBranches_->track_genmatched_vz.push_back(track.track().vz());
                nBranches_->track_genmatched_beta.push_back(track.track().beta());
                nBranches_->track_genmatched_px.push_back(track.track().px());
                nBranches_->track_genmatched_py.push_back(track.track().py());
                nBranches_->track_genmatched_pz.push_back(track.track().pz());


            }


        }

        if(matched) isgen3matched += 1;

        if (match1 || match2 || match3 || matched1 || matched2 || matched3) {} // Hack for unused variable


        if (verbosity >= verbosityLevel::info) std::cout << "Number of times gen tau pions were matched (pi1, pi2, pi3): (" << nMatched1 << ", " << nMatched2 << ", " << nMatched3 << ")" << std::endl; 
        //assert((nMatched1 == 1) && (nMatched2 == 1) && (nMatched3 == 1)); 
           

        // gp is now genTauPis and gps is genTaus 

        
    }
    // end if isMC 


    // Start the tau reconstruction so to say 
    //std::vector<std::pair<TauCandidate&, bool>> cands; 
    //Float_t dnn1 = -1, dnn2 = -1, dnn3 = -1; 

    if (verbosity >= verbosityLevel::debug) std::cout << "DNN: Before tau loop" << std::endl; 

    for(int iii = 0; iii < numOfch; iii ++)
    {
        if(iii==kidx || iii==pidx || iii==sidx) continue;

        nBranches_->Taucutflow->Increment("No overlap with Dstar tk 1", mult*mult); 

        const pat::PackedCandidate &pf1 = *(trackcandidates.at(iii).pf());

        //if(useDNN_==true && trackcandidates.at(iii).dnn < c_dnn) continue;
        //if (useDNN_==true) dnn1 = trackcandidates.at(iii).dnn; 
        npf_after_dnn++;

        nBranches_->Taucutflow->Increment("Pass DNN cut tk 1", mult*mult); 

        //      const reco::Track pf1_track = pf1.pseudoTrack();

        for(int jjj = iii+1; jjj < numOfch; jjj ++)
        {
        	if (verbosity >= verbosityLevel::debug) std::cout << "DNN: Inside second tau loop" << std::endl; 

            if(jjj==kidx || jjj==pidx || jjj==sidx) continue;

            nBranches_->Taucutflow->Increment("No overlap with Dstar tk 2", mult); 

            const pat::PackedCandidate &pf2 = *(trackcandidates.at(jjj).pf());
            //if(useDNN_==true && trackcandidates.at(jjj).dnn < c_dnn) continue;
            //if (useDNN_==true) dnn2 = trackcandidates.at(jjj).dnn; 
            //  const reco::Track pf2_track = pf2.pseudoTrack();

            nBranches_->Taucutflow->Increment("Pass DNN cut tk 2", mult); 

            for(int kkk = jjj+1; kkk < numOfch; kkk ++)
            {
            	if (verbosity >= verbosityLevel::debug) std::cout << "DNN: Inside third tau loop" << std::endl; 

                if(kkk==kidx || kkk==pidx || kkk==sidx) continue;

                nBranches_->Taucutflow->Increment("No overlap with Dstar tk 3"); 

                const pat::PackedCandidate &pf3 = *(trackcandidates.at(kkk).pf());
                //if(useDNN_==true && trackcandidates.at(kkk).dnn < c_dnn) continue;
                //if (useDNN_==true) dnn3 = trackcandidates.at(kkk).dnn; 

                nBranches_->Taucutflow->Increment("Pass DNN cut tk 3"); 

                bool combinationMatched = (trackcandidates.at(iii).matching > 3) && (trackcandidates.at(jjj).matching > 3) && (trackcandidates.at(kkk).matching > 3); 
                if (combinationMatched) nBranches_->TaucutflowNew->Increment("Initial"); 

           //     const reco::Track pf3_track = pf3.pseudoTrack();

                TauCandidate currentTau; 

                currentTau.idx1 = iii; 
                currentTau.idx2 = jjj; 
                currentTau.idx3 = kkk; 

                currentTau.q = pf1.charge() + pf2.charge() + pf3.charge();
                float tau_charge = currentTau.q; // TODO: remove 

                if ((!wrongSign) && (TMath::Abs(currentTau.q)!=fTauCharge)) continue; 

                std::cout << "Charge debugging: " << wrongSign << ", " << DstarCand.pisq << ", " << currentTau.q << std::endl; 

                std::cout << "Charge combination kept " << std::endl; 

                nBranches_->Taucutflow->Increment("Tau charge"); 
                if (combinationMatched) nBranches_->TaucutflowNew->Increment("Tau charge");


                TLorentzVector tlv_pion1;
                TLorentzVector tlv_pion2;
                TLorentzVector tlv_pion3;

                //nBranches_->o_tau.push_back(currentTau); 

                tlv_pion1.SetPtEtaPhiM(pf1.pt(), pf1.eta(), pf1.phi(), pf1.mass());
                tlv_pion2.SetPtEtaPhiM(pf2.pt(), pf2.eta(), pf2.phi(), pf2.mass());
                tlv_pion3.SetPtEtaPhiM(pf3.pt(), pf3.eta(), pf3.phi(), pf3.mass());

                TLorentzVector tlv_tau_pre = tlv_pion1 + tlv_pion2 + tlv_pion3;
                if(tlv_tau_pre.Pt() < 2.) continue;


                currentTau.prefit_pt = tlv_tau_pre.Pt(); 
                currentTau.prefit_eta = tlv_tau_pre.Eta();
                currentTau.prefit_phi = tlv_tau_pre.Phi(); 

                nBranches_->Taucutflow->Increment("Tau pt"); 
                if (combinationMatched) nBranches_->TaucutflowNew->Increment("Tau prefit pt");

                //if (tlv_tau_pre.M() > 1.7) continue; 

                //  Float_t taumass = tlv_tau_pre.M();
                //  if(!(taumass > 0.2 && taumass < 1.5)) continue;

                std::vector<RefCountedKinematicParticle> tauParticles;

                tauParticles.push_back(pFactory.particle(trackcandidates.at(iii).track(), pion_mass, chi, ndf, pion_sigma));
                tauParticles.push_back(pFactory.particle(trackcandidates.at(jjj).track(), pion_mass, chi, ndf, pion_sigma));
                tauParticles.push_back(pFactory.particle(trackcandidates.at(kkk).track(), pion_mass, chi, ndf, pion_sigma));


                //reconstructing a tau decay
                RefCountedKinematicTree tauTree = kpvFitter.fit(tauParticles);


                if(tauTree->isEmpty() || !tauTree->isValid() || !tauTree->isConsistent()) continue;

                nBranches_->Taucutflow->Increment("Kinematic fit"); 
                if (combinationMatched) nBranches_->TaucutflowNew->Increment("Kinematic fit");

                //creating the particle fitter
                //    KinematicParticleFitter csFitter;

                // creating the constraint
                //    KinematicConstraint* tau_constraint = new MassKinematicConstraint(tau_mass, tau_m_sigma);

                //    //the constrained fit
                //    tauTree = csFitter.fit(jpsi_constraint, tauTree);

                //getting the J/Psi KinematicParticle
                tauTree->movePointerToTheTop();


                RefCountedKinematicParticle tau_part = tauTree->currentParticle();
                if(!tau_part->currentState().isValid()) continue;
                RefCountedKinematicVertex tau_vertex = tauTree->currentDecayVertex();
                if(!tau_vertex->vertexIsValid()) continue;

                nBranches_->Taucutflow->Increment("Vertex"); 
                if (combinationMatched) nBranches_->TaucutflowNew->Increment("Vertex");

                currentTau.pt = tau_part->currentState().globalMomentum().perp(); 
                currentTau.eta = tau_part->currentState().globalMomentum().eta();
                currentTau.phi = tau_part->currentState().globalMomentum().phi(); 
                currentTau.m = tau_part->currentState().mass(); 

                if(currentTau.pt < 3.) continue;

                nBranches_->Taucutflow->Increment("tau pt");
                if (combinationMatched) nBranches_->TaucutflowNew->Increment("Tau pt");

                //if (tau_part->currentState().mass() > 1.7) continue; //TODO: remove 

                nBranches_->Taucutflow->Increment("Mass cut"); 

               // 6.1.2020 commented out
                auto tauVertex = tau_vertex->position(); 
                currentTau.vprob = TMath::Prob(tau_vertex->chiSquared(), tau_vertex->degreesOfFreedom()); 
                currentTau.vChi2 = tau_vertex->chiSquared(); 
                currentTau.vChi2Ndof = tau_vertex->chiSquared()/tau_vertex->degreesOfFreedom(); 
                if(currentTau.vprob <= vprobThresTau) continue;

                nBranches_->Taucutflow->Increment("Vertex prob"); 
                if (combinationMatched) nBranches_->TaucutflowNew->Increment("Vertex prob");

                currentTau.vx = tauVertex.x(); 
                currentTau.vy = tauVertex.y(); 
                currentTau.vz = tauVertex.z(); 


               //     if(Taucand.fls3d < 3) continue;


            //
            //    Float_t vprob_3 = -9;
            //    TransientVertex vertex_3;
            //
            //    std::vector<reco::TransientTrack> transient_tracks;
            //    transient_tracks.push_back(mytracks[iii]);
            //    transient_tracks.push_back(mytracks[jjj]);
            //    transient_tracks.push_back(mytracks[kkk]);
            //
            //    std::tie(vprob_3, vertex_3) = vertexProb(transient_tracks);
            //
            //    if(vprob_3 == -9) continue;


                // TODO: move B reconstruction code to a separate method 

                std::vector<RefCountedKinematicParticle> Bparticles;
                //Bparticles.push_back(pFactory.particle(trackcandidates.at(iii).track(), pion_mass, chi, ndf, pion_sigma)); // TODO: why using again the pions and not the tau? 
                //Bparticles.push_back(pFactory.particle(trackcandidates.at(jjj).track(), pion_mass, chi, ndf, pion_sigma));
                //Bparticles.push_back(pFactory.particle(trackcandidates.at(kkk).track(), pion_mass, chi, ndf, pion_sigma));
                
                Bparticles.push_back(tau_part); 
                Bparticles.push_back(DstarCand.particle);

                RefCountedKinematicTree bdTree = kpvFitter.fit(Bparticles);

                if(bdTree->isEmpty() || !bdTree->isValid() || !bdTree->isConsistent()) continue;

                nBranches_->Taucutflow->Increment("B kinematic fit"); 
                if (combinationMatched) nBranches_->TaucutflowNew->Increment("B kinematic fit");

                RefCountedKinematicParticle bd_part = bdTree->currentParticle();
                if(!bd_part->currentState().isValid()) continue;


                RefCountedKinematicVertex bd_vertex = bdTree->currentDecayVertex();
                if(!bd_vertex->vertexIsValid()) continue;

                nBranches_->Taucutflow->Increment("B state valid"); 
                if (combinationMatched) nBranches_->TaucutflowNew->Increment("B state valid");

                BCandidate myBCandidate; 

                auto Bvertex = bd_vertex->vertexState().position(); 

                myBCandidate.vprob = TMath::Prob(bd_vertex->chiSquared(), bd_vertex->degreesOfFreedom()); // TODO: write out 

                myBCandidate.vChi2 = bd_vertex->chiSquared(); 
                myBCandidate.vChi2Ndof = myBCandidate.vChi2/bd_vertex->degreesOfFreedom(); 


                helper::calculateIPvariables(extrapolator, tau_part, tau_vertex, *bd_vertex, currentTau); // For this we need the B0 decay vertex 

                Candidate fromPV = helper::calculateIPvariables(extrapolator, tau_part, tau_vertex, muonVertex); 

                // TODO: correct this hack
                currentTau.pvip = fromPV.pvip; 
                currentTau.pvipsig = fromPV.pvips; 
                currentTau.pvfl = fromPV.fl3d; 
                currentTau.pvfsig = fromPV.fls3d; 
                currentTau.pvlip = fromPV.lip; 
                currentTau.pvlipsig = fromPV.lips; 
                // maybe also compute tip 

                if(currentTau.fsig < flightSigThresTau) continue;

                nBranches_->Taucutflow->Increment("Flight significance"); 
                if (combinationMatched) nBranches_->TaucutflowNew->Increment("Flight significance");


                // Adding the Dstar FL w.r.t. B candidate
                DstarCandidate& modifiableDstar = const_cast<DstarCandidate&>(DstarCand); 
                modifiableDstar.pvfl = DstarCand.fl; // Hack to keep w.r.t. PV 
                modifiableDstar.pvfsig = DstarCand.fsig;
                modifiableDstar.pvlip = DstarCand.lip;
                modifiableDstar.pvlipsig = DstarCand.lipsig;
                double oldPVIP = DstarCand.pvip;
                double oldpvipsig = DstarCand.pvipsig;
                helper::calculateIPvariables(extrapolator, DstarCand.particle, DstarCand.vertex, *bd_vertex, modifiableDstar); // For this we need the B0 decay vertex 

                //fromPV = helper::calculateIPvariables(extrapolator, DstarCand.particle, DstarCand.vertex, muonVertex); // TODO: make method for PV and other

                // TODO: correct this hack
                modifiableDstar.pvip = oldPVIP; //fromPV.pvip; 
                modifiableDstar.pvipsig = oldpvipsig; //fromPV.pvips; 


                // Adding the D0 FL w.r.t. B candidate
                D0Candidate& modifiableD0 = const_cast<D0Candidate&>(DstarCand.D0); 

                modifiableD0.pvfl = DstarCand.D0.fl; // Hack to keep w.r.t. PV 
                modifiableD0.pvfsig = DstarCand.D0.fsig;
                modifiableD0.pvlip = DstarCand.D0.lip;
                modifiableD0.pvlipsig = DstarCand.D0.lipsig;
                oldPVIP = DstarCand.D0.pvip;
                oldpvipsig = DstarCand.D0.pvipsig; 

                helper::calculateIPvariables(extrapolator, DstarCand.D0.particle, DstarCand.D0.vertex, *bd_vertex, modifiableD0); // For this we need the B0 decay vertex 

                //fromPV = helper::calculateIPvariables(extrapolator, DstarCand.D0.particle, DstarCand.D0.vertex, muonVertex); // TODO: make method for PV and other

                // TODO: correct this hack
                modifiableD0.pvip = oldPVIP; //fromPV.pvip; 
                modifiableD0.pvipsig = oldpvipsig; //fromPV.pvips; 


                // Filling some tau stuff
                std::vector< RefCountedKinematicParticle > tau_children = tauTree->finalStateParticles();

                math::PtEtaPhiMLorentzVector tau1_fit = daughter_p4(tau_children, 0);
                math::PtEtaPhiMLorentzVector tau2_fit = daughter_p4(tau_children, 1);
                math::PtEtaPhiMLorentzVector tau3_fit = daughter_p4(tau_children, 2);
                // math::PtEtaPhiMLorentzVector tlv_tau = tau1_fit + tau2_fit + tau3_fit;

                double testR1 = reco::deltaR(tau1_fit.Eta(), tau1_fit.Phi(), tlv_pion1.Eta(), tlv_pion1.Phi()); // TODO: write this into a branch 
                double testR2 = reco::deltaR(tau2_fit.Eta(), tau2_fit.Phi(), tlv_pion2.Eta(), tlv_pion2.Phi()); // TODO: delete! 
                double testR3 = reco::deltaR(tau3_fit.Eta(), tau3_fit.Phi(), tlv_pion3.Eta(), tlv_pion3.Phi());
                //std::cout << "Radii: " << testR1 << " " << testR2 << " " << testR3 << std::endl; 
                //assert(testR1 < fGenMatchDrThres);
                //assert(testR2 < fGenMatchDrThres);
                //assert(testR3 < fGenMatchDrThres);

                currentTau.pi1pt = tau1_fit.Pt(); 
                currentTau.pi1eta = tau1_fit.Eta(); 
                currentTau.pi1phi = tau1_fit.Phi(); 
                currentTau.pi1m = tau1_fit.M(); 
                currentTau.pi1q = pf1.charge(); 

                currentTau.pi2pt = tau2_fit.Pt(); 
                currentTau.pi2eta = tau2_fit.Eta(); 
                currentTau.pi2phi = tau2_fit.Phi(); 
                currentTau.pi2m = tau2_fit.M(); 
                currentTau.pi2q = pf2.charge(); 

                currentTau.pi3pt = tau3_fit.Pt(); 
                currentTau.pi3eta = tau3_fit.Eta(); 
                currentTau.pi3phi = tau3_fit.Phi(); 
                currentTau.pi3m = tau3_fit.M(); 
                currentTau.pi3q = pf3.charge(); 


                // Filling some B stuff 
                myBCandidate.pt = bd_part->currentState().globalMomentum().perp();
                myBCandidate.eta = bd_part->currentState().globalMomentum().eta();
                myBCandidate.phi = bd_part->currentState().globalMomentum().phi();
                myBCandidate.m = bd_part->currentState().mass();

                myBCandidate.vx = Bvertex.x(); 
                myBCandidate.vy = Bvertex.y(); 
                myBCandidate.vz = Bvertex.z(); 


               //     if(TMath::Prob(bd_vertex->chiSquared(), bd_vertex->degreesOfFreedom()) <=0.1) continue;


               //     const auto& Taucand = Bchildren.at(0);
               //     const auto& JPcand = Bchildren.at(1);

                helper::calculateIPvariables(extrapolator, bd_part, bd_vertex, muonVertex, myBCandidate);


                std::vector< RefCountedKinematicParticle > Bchildren = bdTree->finalStateParticles();

               //     const auto& state = fitted_children.at(i)->currentState();

                math::PtEtaPhiMLorentzVector tt1_fit = daughter_p4(Bchildren, 0);
                math::PtEtaPhiMLorentzVector tt2_fit = daughter_p4(Bchildren, 1);
                math::PtEtaPhiMLorentzVector tt3_fit = daughter_p4(Bchildren, 2);

                math::PtEtaPhiMLorentzVector tlv_tau_fit = tt1_fit + tt2_fit + tt3_fit; // This is after the B fit 

                currentTau.fitB_pt = tlv_tau_fit.Pt(); 
                currentTau.fitB_eta = tlv_tau_fit.Eta(); 
                currentTau.fitB_phi = tlv_tau_fit.Phi(); 

                // Getting the fit Dstar components
                math::PtEtaPhiMLorentzVector tt4_fit = daughter_p4(Bchildren, 3); // TODO: save
                myBCandidate.drFitDstar = reco::deltaR(DstarCand.eta, DstarCand.phi, tt4_fit.eta(), tt4_fit.phi());



               // calculation of the isolation

                //if(tlv_tau_fit.Pt() < 3.) continue;

                // Calculate the delta R between B flight direction and muon 
                myBCandidate.mu_alpha = reco::deltaR(myBCandidate.eta, myBCandidate.phi, triggerMuon.eta(), triggerMuon.phi()); 

                currentTau.mu_alpha = reco::deltaR(currentTau.eta, currentTau.phi, triggerMuon.eta(), triggerMuon.phi()); // TODO: Add in B rest frame too

                TLorentzVector Bvector; 
                Bvector.SetPtEtaPhiM(myBCandidate.pt, myBCandidate.eta, myBCandidate.phi, myBCandidate.m); 
                TLorentzVector tauVector; 
                tauVector.SetPtEtaPhiM(currentTau.pt, currentTau.eta, currentTau.phi, currentTau.m); 
                tauVector.Boost(-Bvector.BoostVector());
                TLorentzVector trigMuVector; 
                trigMuVector.SetPtEtaPhiM(triggerMuon.pt(), triggerMuon.eta(), triggerMuon.phi(), triggerMuon.mass()); 
                trigMuVector.Boost(-Bvector.BoostVector()); 

                myBCandidate.proper_dr_tau_mu = reco::deltaR(tauVector.Eta(), tauVector.Phi(), trigMuVector.Eta(), trigMuVector.Phi()); 
                if(trigMuVector.Vect().Mag2() != 0. && tauVector.Vect().Mag2()!=0)
                {
                    myBCandidate.proper_alpha_tau_mu = trigMuVector.Vect().Dot(tauVector.Vect())/(trigMuVector.Vect().Mag()*tauVector.Vect().Mag()); 
                }


                Float_t iso = 0;
                Int_t ntracks = 0;
                Float_t iso_mindoca = 999;

                for(int itrk = 0; itrk < numOfch;  itrk++)
                {
                    if(itrk==iii || itrk==jjj || itrk==kkk) continue;
                    if(itrk==kidx || itrk==pidx || itrk==sidx) continue; // TODO: remove those tracks from the collection? 

                    iso += trackcandidates.at(itrk).pf()->pt();

                    TrajectoryStateOnSurface tsos_pf = extrapolator.extrapolate(trackcandidates.at(itrk).track().impactPointState(), bd_vertex->position());


                    VertexDistance3D a3d_pf;

                    std::pair<bool,Measurement1D> cur3DIP_pf = B0DstarTauNuNtuplizer::absoluteImpactParameter(tsos_pf, bd_vertex, a3d_pf);

                    Float_t pvip_pf = cur3DIP_pf.second.value();

                   //    std::cout << itrk << ": Distance of closest apporach to the bc vertex = " << pvip << std::endl;

                    if(pvip_pf < 0.03) currentTau.nh_doca3p+=1;

                    if(currentTau.iso_mindoca > pvip_pf) currentTau.iso_mindoca = pvip_pf;

                    // Check the chi2 of the tau vertex fit with a 4th track
                    KinematicParticleVertexFitter tau4trackFitter;
                    std::vector<RefCountedKinematicParticle> tauTracks = tauParticles; // Initialise with actual tau content
                    tauTracks.push_back(pFactory.particle(trackcandidates.at(itrk).track(), pion_mass, chi, ndf, pion_sigma));
                    RefCountedKinematicTree tau4Tracks = tau4trackFitter.fit(tauTracks); 
                    if(tau4Tracks->isEmpty() || !tau4Tracks->isValid() || !tau4Tracks->isConsistent()) continue;
                    tau4Tracks->movePointerToTheTop();
                    //if(!tau4Tracks->currentParticle()->currentState().isValid()) continue;
                    RefCountedKinematicVertex vertex4tracks = tau4Tracks->currentDecayVertex();
                    if(!vertex4tracks->vertexIsValid()) continue; 
                    double chi2 = vertex4tracks->chiSquared(); 
                    double newVprob = TMath::Prob(vertex4tracks->chiSquared(), vertex4tracks->degreesOfFreedom()); 
                    if (newVprob > currentTau.vtx4trkProb) 
                    {
                        currentTau.vtx4trkChi2 = chi2; 
                        currentTau.vtx4trkProb = newVprob; 
                        currentTau.vtx4trkChi2ndof = vertex4tracks->chiSquared()/vertex4tracks->degreesOfFreedom(); 
                    }
                    assert(currentTau.vtx4trkProb > -1.); 
                }



                Float_t dR_12 = reco::deltaR(tau1_fit.Eta(), tau1_fit.Phi(), tau2_fit.Eta(), tau2_fit.Phi());
                Float_t dR_13 = reco::deltaR(tau1_fit.Eta(), tau1_fit.Phi(), tau3_fit.Eta(), tau3_fit.Phi());
                Float_t dR_23 = reco::deltaR(tau2_fit.Eta(), tau2_fit.Phi(), tau3_fit.Eta(), tau3_fit.Phi());

                currentTau.r = max(max(reco::deltaR(currentTau.eta, currentTau.phi, tau1_fit.Eta(), tau1_fit.Phi()), reco::deltaR(currentTau.eta, currentTau.phi, tau2_fit.Eta(), tau2_fit.Phi())), reco::deltaR(currentTau.eta, currentTau.phi, tau3_fit.Eta(), tau3_fit.Phi()));

                double maxdrBtau = max(max(reco::deltaR(myBCandidate.eta, myBCandidate.phi, tt1_fit.Eta(), tt1_fit.Phi()), reco::deltaR(myBCandidate.eta, myBCandidate.phi, tt2_fit.Eta(), tt2_fit.Phi())), reco::deltaR(myBCandidate.eta, myBCandidate.phi, tt3_fit.Eta(), tt3_fit.Phi()));
                double maxdrBDstar = max(max(reco::deltaR(myBCandidate.eta, myBCandidate.phi, DstarCand.sPion->eta(), DstarCand.sPion->phi()), reco::deltaR(myBCandidate.eta, myBCandidate.phi, DstarCand.D0.Pion->eta(), DstarCand.D0.Pion->phi())), reco::deltaR(myBCandidate.eta, myBCandidate.phi, DstarCand.D0.Kaon->eta(), DstarCand.D0.Kaon->phi()));
                myBCandidate.r_first = maxdrBtau; 
                myBCandidate.r_second = max(static_cast<float>(maxdrBtau), reco::deltaR(myBCandidate.eta, myBCandidate.phi, tt4_fit.Eta(), tt4_fit.Phi()));
                myBCandidate.r = max(maxdrBDstar, maxdrBtau);

                currentTau.legacyMaxdr = max(max(dR_12, dR_23), dR_13); 

                double muonz = triggerMuon.vz(); 
                currentTau.maxdz = max(max(abs(pf1.vz() - muonz), abs(pf2.vz() - muonz)), abs(pf3.vz() - muonz)); 

                // Now check how many pi0 and photons are inside the cone of the tau
                for (unsigned int i=0; i < packedpfcandidates_->size(); i++) 
                {
                    auto& pf = packedpfcandidates_->at(i); 
                    Double_t dz = TMath::Abs(pf.vz() - triggerMuon.vz()); 
                    //std::cout << "Pdgid of pf: " << pf.pdgId() << std::endl; 
                    if (pf.pdgId() == 130) 
                    { // It is a pi0 
                        if (reco::deltaR(currentTau.eta, currentTau.phi, pf.eta(), pf.phi()) < currentTau.r) 
                        {
                            // Found a pi0 within Dr of 1 from Dstar
                            currentTau.npi0++; 
                        }
                        double dr = reco::deltaR(myBCandidate.eta, myBCandidate.phi, pf.eta(), pf.phi());
                        if (dr < myBCandidate.r_first) 
                        {
                            // Found a pi0 within Dr of 1 from Dstar
                            myBCandidate.npi0++; 
                        }
                        if (dr < myBCandidate.r) 
                        {
                            myBCandidate.npi0_baseline++;
                        }
                        if (dr < myBCandidate.r_second) 
                        {
                            myBCandidate.npi0_second++;
                        }
                    
                    }
                    else if (pf.pdgId() == 22) 
                    { // It is a pi0 
                        if (reco::deltaR(currentTau.eta, currentTau.phi, pf.eta(), pf.phi()) < currentTau.r) 
                        {
                            // Found a pi0 within Dr of 1 from Dstar
                            currentTau.ngamma++; 
                        }
                        double dr = reco::deltaR(myBCandidate.eta, myBCandidate.phi, pf.eta(), pf.phi());
                        if (dr < myBCandidate.r_first) 
                        {
                            // Found a pi0 within Dr of 1 from Dstar
                            myBCandidate.ngamma++; 
                        }
                        if (dr < myBCandidate.r) 
                        {
                            myBCandidate.ngamma_baseline++;
                        }
                        if (dr < myBCandidate.r_second) 
                        {
                            myBCandidate.ngamma_second++;
                        }
                    
                    }
                    else if (abs(pf.pdgId()) == 211 && (dz < dzThres)) // Moved to prefiltered pf 
                    {
                        if (!((&pf == &pf1) || (&pf == &pf2) || (&pf == &pf3) || (&pf == &*DstarCand.sPion) || (&pf == &*DstarCand.D0.Pion) || (&pf == &*DstarCand.D0.Kaon))) 
                        { 
                            double dr = reco::deltaR(currentTau.eta, currentTau.phi, pf.eta(), pf.phi());
                            if (dr < currentTau.r) 
                            {
                                currentTau.nh++; 
                            }   

                            if (dr < currentTau.min_dr_h) 
                            {
                                currentTau.min_dr_h = dr; 
                            }

                            dr = reco::deltaR(myBCandidate.eta, myBCandidate.phi, pf.eta(), pf.phi());
                            if (dr < myBCandidate.r_first) 
                            {
                                myBCandidate.nh++; 
                            }   

                            if (dr < myBCandidate.min_dr_h) 
                            {
                                myBCandidate.min_dr_h = dr; 
                            }
                            if (dr < myBCandidate.r) 
                            {
                                myBCandidate.nh_baseline++; 
                            }
                            if (dr < myBCandidate.r_second) myBCandidate.nh_second++;
                        }
                    }
                    else if (abs(pf.pdgId()) == 11 && (dz < dzThres)) 
                    {
                        //if (pf.pt() > 10.) 
                        {
                            double dr = reco::deltaR(currentTau.eta, currentTau.phi, pf.eta(), pf.phi()); 
                            if (dr < currentTau.min_dr_e) 
                            {
                                currentTau.min_dr_e = dr; 
                            }
                            if (dr < currentTau.r) currentTau.ne++; 

                            dr = reco::deltaR(myBCandidate.eta, myBCandidate.phi, pf.eta(), pf.phi()); 
                            if (dr < myBCandidate.min_dr_e) 
                            {
                                myBCandidate.min_dr_e = dr; 
                            }
                            if (dr < myBCandidate.r_first) myBCandidate.ne++; 
                            if (dr < myBCandidate.r) 
                            {
                                myBCandidate.ne_baseline++; 
                            }
                            if (dr < myBCandidate.r_second) myBCandidate.ne_second++;
                        }
                    }
                    // else if (abs(pf.pdgId()) == 13 && (dz < dzThres)) 
                    // {
                    //     double dr = reco::deltaR(currentTau.eta, currentTau.phi, pf.eta(), pf.phi()); 
                    //     if (dr < currentTau.min_dr_mu) 
                    //     {
                    //         currentTau.min_dr_mu = dr; 
                    //     }
                    //     if (dr < currentTau.r) currentTau.nmu++; 

                    //     dr = reco::deltaR(myBCandidate.eta, myBCandidate.phi, pf.eta(), pf.phi()); 
                    //     if (dr < myBCandidate.min_dr_mu) 
                    //     {
                    //         myBCandidate.min_dr_mu = dr; 
                    //     }
                    //     if (dr < myBCandidate.r_first) myBCandidate.nmu++; 
                    // }
                }

                for (unsigned int i=0; i < muons_->size(); i++) 
                {
                    auto& muon = muons_->at(i); 

                    double dr = reco::deltaR(currentTau.eta, currentTau.phi, muon.eta(), muon.phi()); 
                    if (dr < currentTau.min_dr_mu) 
                    {
                        currentTau.min_dr_mu = dr; 
                    }
                    if (dr < currentTau.r) currentTau.nmu++; 

                    dr = reco::deltaR(myBCandidate.eta, myBCandidate.phi, muon.eta(), muon.phi()); 
                    if (dr < myBCandidate.min_dr_mu) 
                    {
                        myBCandidate.min_dr_mu = dr; 
                    }
                    if (dr < myBCandidate.r_first) myBCandidate.nmu++; 
                    if (dr < myBCandidate.r_first) myBCandidate.nmu_baseline++; 
                }
                //currentTau.mu_dr_min = muDeltaRmin; 

                /*for (unsigned int i=0; i < electrons_->size(); i++) 
                {
                    auto& electron = electrons_->at(i); 

                    double dr = reco::deltaR(currentTau.eta, currentTau.phi, electron.eta(), electron.phi()); 
                    if (dr < currentTau.min_dr_e) 
                    {
                        currentTau.min_dr_e = dr; 
                    }
                    if (dr < currentTau.r_first) currentTau.ne++; 
                }*/

                for (auto track : preselectedtracks) 
                {
                    const pat::PackedCandidate *pf = &*track.first;
                    if (!((pf == &pf1) || (pf == &pf2) || (pf == &pf3) || (pf == &*DstarCand.sPion) || (pf == &*DstarCand.D0.Pion) || (pf == &*DstarCand.D0.Kaon))) 
                    {
                        double dr = reco::deltaR(currentTau.eta, currentTau.phi, track.first->eta(), track.first->phi()); 
                        if (dr < currentTau.min_dr_hpre) 
                        {
                            currentTau.min_dr_hpre = dr; 
                        }
                        if (dr < currentTau.r) currentTau.nhpresel++; 

                        dr = reco::deltaR(myBCandidate.eta, myBCandidate.phi, track.first->eta(), track.first->phi()); 
                        if (dr < myBCandidate.min_dr_hpre) 
                        {
                            myBCandidate.min_dr_hpre = dr; 
                        }
                        if (dr < myBCandidate.r_first) myBCandidate.nhpresel++; 
                        if (dr < myBCandidate.r_first) myBCandidate.nhpresel_baseline++; 
                    }
                }


                //  std::cout << "\t tau1 (pt, eta, phi) = "  << tau1_fit.Pt()  << "  " << tau1_fit.Eta() <<  " " << tau1_fit.Phi() << std::endl;
                //  std::cout << "\t tau2 (pt, eta, phi) = "  << tau2_fit.Pt()  << "  " << tau2_fit.Eta() <<  " " << tau2_fit.Phi() << std::endl;
                //  std::cout << "\t tau3 (pt, eta, phi) = "  << tau3_fit.Pt()  << "  " << tau3_fit.Eta() <<  " " << tau3_fit.Phi() << std::endl;
                // check gen. info.


                // Do the genmatching of the tau candidate 
                Bool_t isRight = false;

                Int_t pid = -999;

                if(isMC)
                {
                    if (genTauPis.size() > 0) // Gen unpacking was done 
                    {
                        for(unsigned int iGen=0; iGen < genTauPis.size(); iGen++)
                        {

                            Bool_t isRight1 = false;
                            Bool_t isRight2 = false;
                            Bool_t isRight3 = false;

                            std::vector<const reco::Candidate*> tlvs = genTauPis.at(iGen);

                            for(unsigned int iPion=0; iPion < tlvs.size(); iPion++)
                            {
                                const reco::Candidate& particle = (*(tlvs.at(iPion))); 
                                //if(reco::deltaR(tau1_fit.Eta(), tau1_fit.Phi(), tlvs.at(iPion).Eta(), tlvs.at(iPion).Phi()) < fGenMatchDrThres &&
                                //    tau1_fit.Pt()/tlvs.at(iPion).Pt() > fGenMatchPtRmin &&
                                //    tau1_fit.Pt()/tlvs.at(iPion).Pt() < fGenMatchPtRmax)
                                //{
                                if(reco::deltaR(tau1_fit.eta(), tau1_fit.phi(), tlvs.at(iPion)->eta(), tlvs.at(iPion)->phi()) < fGenMatchDrThres &&
                                    tau1_fit.pt()/tlvs.at(iPion)->pt() > fGenMatchPtRmin &&
                                    tau1_fit.pt()/tlvs.at(iPion)->pt() < fGenMatchPtRmax)
                                {
                                    isRight1 = true;
                                    currentTau.dr1 = reco::deltaR(tau1_fit.Eta(), tau1_fit.Phi(), tlvs.at(iPion)->eta(), tlvs.at(iPion)->phi());
                                    currentTau.ptres1 = tau1_fit.Pt()/tlvs.at(iPion)->pt();
                          //        std::cout << "\t\t\t gen. Nr" << iGen << " (" << tlvs.at(iPion).Pt() << ", " << tlvs.at(iPion).Eta()  << ", " << tlvs.at(iPion).Phi() << ") is matched with PF index = " << iii << ", with (pt,eta,phi) = " << tau1_fit.Pt() << ", " << tau1_fit.Eta() << ", " << tau1_fit.Phi() <<  std::endl;
                          //        std::cout << "\t\t\t fitted pt respoinse = " << (tau1_fit.Pt()/tlvs.at(iPion).Pt()) << ", delta_R = " << reco::deltaR(tau1_fit.Eta(), tau1_fit.Phi(), tlvs.at(iPion).Eta(), tlvs.at(iPion).Phi())  << std::endl;
                          //        std::cout << "\t\t\t original pt respoinse = " << (pf1.pt()/tlvs.at(iPion).Pt()) << ", delta_R = " << reco::deltaR(pf1.eta(), pf1.phi(), tlvs.at(iPion).Eta(), tlvs.at(iPion).Phi())  << std::endl;
                                }

                                if(reco::deltaR(tau2_fit.Eta(), tau2_fit.Phi(), particle.eta(), particle.phi()) < fGenMatchDrThres &&
                                    tau2_fit.Pt()/particle.pt() > fGenMatchPtRmin &&
                                    tau2_fit.Pt()/particle.pt() < fGenMatchPtRmax)
                                {
                                    isRight2 = true;
                                    currentTau.dr2 = reco::deltaR(tau2_fit.Eta(), tau2_fit.Phi(), particle.eta(), particle.phi());
                                    currentTau.ptres2 = tau2_fit.Pt()/particle.pt();
                                    //      std::cout << "\t\t\t gen. Nr" << iGen << " (" << tlvs.at(iPion).Pt() << ", " << tlvs.at(iPion).Eta()  << ", " << tlvs.at(iPion).Phi() << ") is matched with PF index = " << jjj << ", with (pt,eta,phi) = " << tau2_fit.Pt() << ", " << tau2_fit.Eta() << ", " << tau2_fit.Phi() <<  std::endl;
                                    //      std::cout << "\t\t\t fitted pt respoinse = " << (tau2_fit.Pt()/tlvs.at(iPion).Pt()) << ", delta_R = " << reco::deltaR(tau2_fit.Eta(), tau2_fit.Phi(), tlvs.at(iPion).Eta(), tlvs.at(iPion).Phi())  << std::endl;
                                    //      std::cout << "\t\t\t original pt respoinse = " << (pf2.pt()/tlvs.at(iPion).Pt()) << ", delta_R = " << reco::deltaR(pf2.eta(), pf2.phi(), tlvs.at(iPion).Eta(), tlvs.at(iPion).Phi())  << std::endl;
                                }


                                if(reco::deltaR(tau3_fit.Eta(), tau3_fit.Phi(), particle.eta(), particle.phi()) < fGenMatchDrThres &&
                                    tau3_fit.Pt()/particle.pt() > fGenMatchPtRmin &&
                                    tau3_fit.Pt()/particle.pt() < fGenMatchPtRmax)
                                {
                                    isRight3 = true;
                                    currentTau.dr3 = reco::deltaR(tau3_fit.Eta(), tau3_fit.Phi(), particle.eta(), particle.phi());
                                    currentTau.ptres3 = tau3_fit.Pt()/particle.pt();
                          //        std::cout << "bgen. Nr" << iGen << " is matched with PF index = " << kkk << std::endl;

                            //      std::cout << "\t\t\t gen. Nr" << iGen << " (" << tlvs.at(iPion).Pt() << ", " << tlvs.at(iPion).Eta()  << ", " << tlvs.at(iPion).Phi() << ") is matched with PF index = " << kkk << ", with (pt,eta,phi) = " << tau3_fit.Pt() << ", " << tau3_fit.Eta() << ", " << tau3_fit.Phi() <<  std::endl;
                            //      std::cout << "\t\t\t fitted pt respoinse = " << (tau3_fit.Pt()/tlvs.at(iPion).Pt()) << ", delta_R = " << reco::deltaR(tau3_fit.Eta(), tau3_fit.Phi(), tlvs.at(iPion).Eta(), tlvs.at(iPion).Phi())  << std::endl;
                            //      std::cout << "\t\t\t original pt respoinse = " << (pf3.pt()/tlvs.at(iPion).Pt()) << ", delta_R = " << reco::deltaR(pf3.eta(), pf3.phi(), tlvs.at(iPion).Eta(), tlvs.at(iPion).Phi())  << std::endl;

                                }

                            }

                            // TODO: implement checking of how many match 

                            Bool_t isRight_ = isRight1 && isRight2 && isRight3;
                            if(isRight1) currentTau.match1 = true;
                            if(isRight2) currentTau.match2 = true;
                            if(isRight3) currentTau.match3 = true;

                            if(isRight_)
                            {
                                isRight = true;
                                //pid = ppdgId[iGen];
                                currentTau.gen_pt = vec_gentau3pp4[iGen].Pt();
                            }
                        }
                    }
                    // Checking gen provenance 
                    int match1 = 0, match2 = 0, match3 = 0; 
                    for(unsigned int i=0; i < genParticles_->size(); i++)
                    {
                        const reco::GenParticle* currentGen = &(genParticles_->at(i)); 
    
                        if(reco::deltaR(tau1_fit.eta(), tau1_fit.phi(), currentGen->eta(), currentGen->phi()) < fGenMatchDrThres &&
                            tau1_fit.pt()/currentGen->pt() > fGenMatchPtRmin &&
                            tau1_fit.pt()/currentGen->pt() < fGenMatchPtRmax)
                        {
                             match1++;
                             currentTau.gen1str = helper::genInfo::getParticleName(currentGen->pdgId(), particleDataHandle);
                             auto currentNode = currentGen; 
                             while(currentNode->mother() != nullptr) 
                             {
                                currentNode = static_cast<const reco::GenParticle*>(currentNode->mother());
                                currentTau.gen1str = helper::genInfo::getParticleName(currentNode->pdgId(), particleDataHandle) + " -> " + currentTau.gen1str;  
                             }
                                
                        }

                        if(reco::deltaR(tau2_fit.Eta(), tau2_fit.Phi(), currentGen->eta(), currentGen->phi()) < fGenMatchDrThres &&
                            tau2_fit.Pt()/currentGen->pt() > fGenMatchPtRmin &&
                            tau2_fit.Pt()/currentGen->pt() < fGenMatchPtRmax)
                        {
                            match2++;
                            currentTau.gen2str = helper::genInfo::getParticleName(currentGen->pdgId(), particleDataHandle);
                            auto currentNode = currentGen; 
                             while(currentNode->mother() != nullptr) 
                             {
                                currentNode = static_cast<const reco::GenParticle*>(currentNode->mother()); 
                                currentTau.gen2str = helper::genInfo::getParticleName(currentNode->pdgId(), particleDataHandle) + " -> " + currentTau.gen2str; 
                             }
                        }

                        if(reco::deltaR(tau3_fit.Eta(), tau3_fit.Phi(), currentGen->eta(), currentGen->phi()) < fGenMatchDrThres &&
                            tau3_fit.Pt()/currentGen->pt() > fGenMatchPtRmin &&
                            tau3_fit.Pt()/currentGen->pt() < fGenMatchPtRmax)
                        {
                            match3++;
                            currentTau.gen3str = helper::genInfo::getParticleName(currentGen->pdgId(), particleDataHandle);
                            auto currentNode = currentGen; 
                             while(currentNode->mother() != nullptr) 
                             {
                                currentNode = static_cast<const reco::GenParticle*>(currentNode->mother()); 
                                currentTau.gen3str = helper::genInfo::getParticleName(currentNode->pdgId(), particleDataHandle) + " -> " + currentTau.gen3str; 
                             }
                        }

                    }
                    for(unsigned int i=0; i < packedgenParticles_->size(); i++)
                    {
                        const pat::PackedGenParticle* packedGen = &(packedgenParticles_->at(i)); 
    
                        if(reco::deltaR(tau1_fit.eta(), tau1_fit.phi(), packedGen->eta(), packedGen->phi()) < fGenMatchDrThres &&
                            tau1_fit.pt()/packedGen->pt() > fGenMatchPtRmin &&
                            tau1_fit.pt()/packedGen->pt() < fGenMatchPtRmax && currentTau.gen1str == "")
                        {
                             match1++;
                             currentTau.gen1str = helper::genInfo::getParticleName(packedGen->pdgId(), particleDataHandle) + "  |  " + currentTau.gen1str;
                             const reco::GenParticle *currentNode = nullptr;
                             if (packedGen->motherRef() != edm::Ref<reco::GenParticleCollection>()) 
                             {
                                currentNode  = packedGen->motherRef().get(); 
                                do
                                 {
                                    currentTau.gen1str = helper::genInfo::getParticleName(currentNode->pdgId(), particleDataHandle) + " -> " + currentTau.gen1str;  
                                    currentNode = static_cast<const reco::GenParticle*>(currentNode->mother());
                                 }
                                 while(currentNode != nullptr && currentNode->mother() != nullptr); 
                            }
                                
                        }

                        if(reco::deltaR(tau2_fit.Eta(), tau2_fit.Phi(), packedGen->eta(), packedGen->phi()) < fGenMatchDrThres &&
                            tau2_fit.Pt()/packedGen->pt() > fGenMatchPtRmin &&
                            tau2_fit.Pt()/packedGen->pt() < fGenMatchPtRmax && currentTau.gen2str == "")
                        {
                            match2++;
                            currentTau.gen2str = helper::genInfo::getParticleName(packedGen->pdgId(), particleDataHandle) + "  |  " + currentTau.gen2str;
                            const reco::GenParticle *currentNode = nullptr;
                            if (packedGen->motherRef() != edm::Ref<reco::GenParticleCollection>()) 
                            {
                                currentNode  = packedGen->motherRef().get(); 
                                do
                                {
                                    currentTau.gen2str = helper::genInfo::getParticleName(currentNode->pdgId(), particleDataHandle) + " -> " + currentTau.gen2str; 
                                    currentNode = static_cast<const reco::GenParticle*>(currentNode->mother()); 
                                }
                                while(currentNode != nullptr && currentNode->mother() != nullptr); 
                            }
                        }

                        if(reco::deltaR(tau3_fit.Eta(), tau3_fit.Phi(), packedGen->eta(), packedGen->phi()) < fGenMatchDrThres &&
                            tau3_fit.Pt()/packedGen->pt() > fGenMatchPtRmin &&
                            tau3_fit.Pt()/packedGen->pt() < fGenMatchPtRmax && currentTau.gen3str == "")
                        {
                            match3++;
                            currentTau.gen3str = helper::genInfo::getParticleName(packedGen->pdgId(), particleDataHandle) + "  |  " + currentTau.gen3str;
                            const reco::GenParticle *currentNode = nullptr;
                            if (packedGen->motherRef() != edm::Ref<reco::GenParticleCollection>()) 
                            {
                                currentNode  = packedGen->motherRef().get(); 
                                do
                                {
                                    currentTau.gen3str = helper::genInfo::getParticleName(currentNode->pdgId(), particleDataHandle) + " -> " + currentTau.gen3str; 
                                    currentNode = static_cast<const reco::GenParticle*>(currentNode->mother()); 
                                }
                                while(currentNode != nullptr && currentNode->mother() != nullptr); 
                            }
                        }

                    }
                }

                currentTau.match = isRight;


               //  Float_t sumofdnn = -1;
               //  if(useDNN_)
               //  {
               //      sumofdnn = trackcandidates.at(iii).dnn + trackcandidates.at(jjj).dnn + trackcandidates.at(kkk).dnn;
               // //     std::cout << "dnn output: "<< sumofdnn << " " <<  mydnn[iii] << " " << mydnn[jjj] << " " << mydnn[kkk] << std::endl;
               //  }

                finaliseTau(currentTau); 

                finaliseBCandidate(myBCandidate, DstarCand, currentTau); 

                taus.push_back(std::make_pair(currentTau, myBCandidate)); 

                //auto obj = currentTau; 


               //   std::cout << cands.size() << std::endl;
                //if (isMC && isRight) // In case of MC we keep it if it is genmatched 
                //{
                //    finalcands.push_back(_cand_); 
                //}
                // In case of data, we fill a vector with all candidates and sort them according to pT 
                //else if (!isMC) 
                // {
                //     cands.push_back(std::pair<TauCandidate&, bool>(currentTau, isRight)); 
                // }

                assert(kkk < numOfch); 
            }
        }
    }

    if (taus.size() > 0) nBranches_->GenMatchCutflow->Increment("tau reco"); 

    if (verbosity >= verbosityLevel::debug) std::cout << "Before sorting. " << std::endl; 
    //sort(cands.begin(), cands.end());
    std::sort(taus.begin(), taus.end(), SortCandidates); 
    if (verbosity >= verbosityLevel::debug) std::cout << "After sorting. " << std::endl; 
    if (isMC) 
    {
        for (unsigned int i=0; i<taus.size(); i++) 
        {
            if (taus.at(i).first.match) 
            {
                nBranches_->TauGenmatchedPtRank = i;
                nBranches_->GenMatchCutflow->Increment("tau gen matched"); 
            }
        }
        //if (cands.size() > 0) 
        //{
        //    if (cands.at(0).second) finalcands.push_back(cands.at(0).first); // Add the highest in pT only if it is genmatched 
        //}
    }
    //else 
    //{
    //    if (cands.size() > 0) finalcands.push_back(cands.at(0).first); // Keep the highest in pT 
    //}

    //std::vector<taucand> result; 
    //if (cands.size() > 0) result.push_back(cands.at(0)); 

    // TODO: add a reference to the pion tracks in the tau candidate 

    return taus; 
}

std::vector<D0Candidate> B0DstarTauNuNtuplizer::reconstructGenD0Candidate(const edm::Handle<std::vector<pat::PackedCandidate> >& trackcandidates, const AnalyticalImpactPointExtrapolator& extrapolator, std::unordered_map<std::string, TLorentzVector>& genVectorsMatched) {
    std::vector<D0Candidate> candidates; 
    candidates.reserve(1); 

    size_t genSize = genB0.size(); 
    assert(genSize >= 1); 
    assert(genDstar.size() == genSize); 
    assert(genD0.size() == genSize); 
    assert(genK.size() == genSize); 
    assert(genPi.size() == genSize); 
    assert(genPis.size() == genSize); 
    TLorentzVector genKP4, genPiP4, cand; 
    edm::Ref<pat::PackedCandidateCollection> K, pi; 
    genKP4.SetPtEtaPhiM(genK.at(0)->pt(), genK.at(0)->eta(), genK.at(0)->phi(), genK.at(0)->mass()); 
    genPiP4.SetPtEtaPhiM(genPi.at(0)->pt(), genPi.at(0)->eta(), genPi.at(0)->phi(), genPi.at(0)->mass()); 
    nBranches_->D0cutflow->Increment("Initial", 1);

    int kidx = -1, pidx = -1, idx =-1; 
    for (unsigned int idx = 0; idx<trackcandidates->size(); idx++) 
    {
        auto item = trackcandidates->at(idx); 
        bool isK = false, isPi = false, isPis = false; 
        //idx++; // Before continue 
        if(!item.hasTrackDetails()) continue; 
        cand.SetPtEtaPhiM(item.pt(), item.eta(), item.phi(), mass_kaon); 
        if ((cand.DeltaR(genKP4) < fGenMatchDrThres) && (cand.Pt()/genKP4.Pt() < fGenMatchPtRmax) && (cand.Pt()/genKP4.Pt() > fGenMatchPtRmin)) 
        {
            isK = true; 
            K = edm::Ref(trackcandidates, idx); 
            if (verbosity >= verbosityLevel::debug) std::cout << "K pt: " << item.pt() << std::endl; 
            kidx = idx; 
        }
        cand.SetPtEtaPhiM(item.pt(), item.eta(), item.phi(), mass_pion); 
        if ((cand.DeltaR(genPiP4) < fGenMatchDrThres) && (cand.Pt()/genPiP4.Pt() < fGenMatchPtRmax) && (cand.Pt()/genPiP4.Pt() > fGenMatchPtRmin)) 
        {
            isPi = true; 
            pi = edm::Ref(trackcandidates, idx); 
            pidx = idx; 
        }
        //if ((cand.DeltaR(genPisP4) < fGenMatchDrThres) && (cand.Pt()/genPisP4.Pt() < fGenMatchPtRmax) && (cand.Pt()/genPisP4.Pt() > fGenMatchPtRmin)) 
        //{
        //    isPis = true; 
        //    pis = edm::Ref(trackcandidates, idx); 
        //    pisidx = idx; 
        //}
        assert(!(isK && isPi)); 
        //assert(!(isK && isPis)); 
        //assert(!(isPi && isPis)); 
    }

    if (!K.isNull() && verbosity >= verbosityLevel::debug) std::cout << "K pt set: " << K->pt() << std::endl; 

    if ((!pi.isNull()) && (!K.isNull())) // && (!pis.isNull())
    {
        nBranches_->D0cutflow->Increment("Gen matching", 1); 
        // Try reconstructing the kinematic tree 
        std::vector<RefCountedKinematicParticle> D0Particles;
        reco::TransientTrack  tt_track = (*builder).build(K->pseudoTrack());
        D0Particles.push_back(pFactory.particle(tt_track, kaon_mass, chi, ndf, kaon_sigma)); 
        reco::TransientTrack  other_track = (*builder).build(pi->pseudoTrack());
        D0Particles.push_back(pFactory.particle(other_track, pion_mass, chi, ndf, pion_sigma)); 
        //reco::TransientTrack  pis_track = (*builder).build(pis->pseudoTrack());
        //D0Particles.push_back(pFactory.particle(pis_track, pion_mass, chi, ndf, pion_sigma));

        RefCountedKinematicTree D0Tree = kpvFitter.fit(D0Particles);

        if(D0Tree->isEmpty() || !D0Tree->isValid() || !D0Tree->isConsistent()) return candidates;

        if (verbosity >= verbosityLevel::debug) std::cout << "Passing fit " << std::endl; 

        nBranches_->D0cutflow->Increment("D0 kinematic fit"); 

        //creating the particle fitter
        KinematicParticleFitter csFitter;

        // creating the constraint
        KinematicConstraint* D0_constraint = new MassKinematicConstraint(d0_mass, d0_sigma);    // TODO: put outside function 
        //the constrained fit
        D0Tree = csFitter.fit(D0_constraint, D0Tree);

        //getting the J/Psi KinematicParticle
        D0Candidate D0cand;
        D0Tree->movePointerToTheTop();
        D0cand.particle = D0Tree->currentParticle();
        if(!D0cand.particle->currentState().isValid()) return candidates;

        nBranches_->D0cutflow->Increment("D0 kinematic fit w. mass constraint"); 

        if (verbosity >= verbosityLevel::debug) std::cout << "Passing state validity " << std::endl; 

        D0cand.vertex = D0Tree->currentDecayVertex();
        if(!D0cand.vertex->vertexIsValid()) return candidates;

        nBranches_->D0cutflow->Increment("D0 valid vertex "); 

        if (verbosity >= verbosityLevel::debug) std::cout << "Passing vertex validity " << std::endl; 

        //if(TMath::Prob(D0cand.vertex->chiSquared(), D0cand.vertex->degreesOfFreedom()) <= 0.1) continue;
        D0cand.vtxProb = TMath::Prob(D0cand.vertex->chiSquared(), D0cand.vertex->degreesOfFreedom()); 

                
        D0cand.calculateIPvariables(extrapolator, muonVertex); //calculateIPvariables(D0cand, extrapolator, muonVertex); 

        //if(D0cand.fls3d < 2) return candidates;

        if (verbosity >= verbosityLevel::debug) std::cout << "Passing flight significance " << std::endl; 

        D0cand.pt = D0cand.particle->currentState().globalMomentum().perp();

         //D0cand.kidx = (kp==0 ? iii : jjj);
        assert(kidx>=0); 
        assert(pidx>=0);
        D0cand.Kaon = edm::Ref(packedpfcandidates_, kidx); 
        D0cand.Pion = edm::Ref(packedpfcandidates_, pidx); 
        D0cand.kidx = kidx;
        D0cand.pidx = pidx;

        D0cand.vector = genKP4 + genPiP4;
                    
        D0cand.kq = K->charge();
        D0cand.piq = pi->charge(); 

        D0cand.genmatched = true; 

        candidates.push_back(D0cand); 

        genVectorsMatched.insert(std::make_pair("K", genKP4)); 
        genVectorsMatched.insert(std::make_pair("pi", genPiP4)); 

    }

    return candidates; 
}

std::vector<DstarCandidate> B0DstarTauNuNtuplizer::reconstructGenDstarCandidate(const edm::Handle<std::vector<pat::PackedCandidate> >& trackcandidates, const std::vector<D0Candidate>& D0cands, const AnalyticalImpactPointExtrapolator& extrapolator, std::unordered_map<std::string, TLorentzVector>& genVectorsMatched) 
{
    std::vector<DstarCandidate> candidates; 
    candidates.reserve(1); 

    // Some checks for sizes etc. 
    size_t genSize = genB0.size(); 
    assert(genSize >= 1); 
    assert(genPis.size() == genSize); 
    assert(D0cands.size() == genSize); 

    // Try and match the gen particles to tracks
    //auto D0Cand = D0cands.at(0); 
    TLorentzVector genPiP4, cand; 
    edm::Ref<pat::PackedCandidateCollection> pi; 
    genPiP4.SetPtEtaPhiM(genPis.at(0)->pt(), genPis.at(0)->eta(), genPis.at(0)->phi(), genPis.at(0)->mass()); 
    int pidx = -1; 
    nBranches_->Dstarcutflow->Increment("Initial"); 
    for (unsigned int idx = 0; idx<trackcandidates->size(); idx++) 
    {
        auto item = trackcandidates->at(idx); 
        //bool isPi = false; 
        //idx++; // Before continue 
        if(!item.hasTrackDetails()) continue; 
        cand.SetPtEtaPhiM(item.pt(), item.eta(), item.phi(), mass_pion); 
        if ((cand.DeltaR(genPiP4) < fGenMatchDrThres) && (cand.Pt()/genPiP4.Pt() < fGenMatchPtRmax) && (cand.Pt()/genPiP4.Pt() > fGenMatchPtRmin)) 
        {
            //isPi = true; 
            pi = edm::Ref(trackcandidates, idx); 
            pidx = idx; 
        }
    }

    if ((!pi.isNull())) 
    {
        nBranches_->Dstarcutflow->Increment("Gen matching"); 
        DstarCandidate Dstarcand;  
        std::vector<RefCountedKinematicParticle> DstarParticles;    

        auto D0cand = D0cands.at(0); 

        reco::TransientTrack  tt_track = (*builder).build(pi->pseudoTrack());
        DstarParticles.push_back(pFactory.particle(tt_track, pion_mass, chi, ndf, pion_sigma));
        DstarParticles.push_back(D0cand.particle);  
    
        //TLorentzVector tlv_spion;
        //tlv_spion.SetPtEtaPhiM(pf->pt(), pf->eta(), pf->phi(), pion_mass);
       
        //Dstarcand.vector = D0cand.vector + tlv_spion;
        //Float_t Ds_mass = Dstarcand.mass();     

        //if(!(Ds_mass < (mass_Dstar + 0.03) && Ds_mass > (mass_Dstar - 0.03))) continue; 

        if (verbosity >= verbosityLevel::debug) std::cout << "Before fit " << std::endl; 

        RefCountedKinematicTree DsTree = kpvFitter.fit(DstarParticles); 

        if (verbosity >= verbosityLevel::debug) std::cout << "After fit " << std::endl; 

        if(DsTree->isEmpty() || !DsTree->isValid() || !DsTree->isConsistent()) return candidates;    

        nBranches_->Dstarcutflow->Increment("Dstar kinematic fit"); 

        //creating the particle fitter
        KinematicParticleFitter csFitter;   

        // creating the constraint
        KinematicConstraint* Ds_constraint = new MassKinematicConstraint(ds_mass, ds_sigma);
        //the constrained fit
        DsTree = csFitter.fit(Ds_constraint, DsTree);   

        //getting the J/Psi KinematicParticle
        DsTree->movePointerToTheTop();
        Dstarcand.particle = DsTree->currentParticle();
        if(!Dstarcand.particle->currentState().isValid()) return candidates; 

        nBranches_->Dstarcutflow->Increment("Dstar kinematic fit w. mass constraint"); 

        Dstarcand.vertex = DsTree->currentDecayVertex();
        if(!Dstarcand.vertex->vertexIsValid()) return candidates;

        //if(TMath::Prob(Dstarcand.vertex->chiSquared(), Dstarcand.vertex->degreesOfFreedom()) <= 0.1) continue; 
        Dstarcand.vtxProb = TMath::Prob(Dstarcand.vertex->chiSquared(), Dstarcand.vertex->degreesOfFreedom());

        bool vertexFitError = Dstarcand.calculateIPvariables(extrapolator, muonVertex, nBranches_->vertexFitStats); //calculateIPvariables(Dstarcand, extrapolator, muonVertex);   

        //if(Dstarcand.fls3d < 2) return candidates;   

        Dstarcand.pt = Dstarcand.particle->currentState().globalMomentum().perp();  

        Dstarcand.vector = D0cand.vector + genPiP4;

        //if (myCand.pt < Dstarcand.pt) 
        {
            Dstarcand.pisq = pi->charge(); 
            Dstarcand.D0 = D0cands.at(0);  
            Dstarcand.spidx = pidx; 
            Dstarcand.sPion = edm::Ref(packedpfcandidates_, pidx); 
            Dstarcand.genmatched = true; 

            candidates.push_back(Dstarcand); 
            genVectorsMatched.insert(std::make_pair("pis", genPiP4)); 
        }

    }
    return candidates; 
}

IPvariables B0DstarTauNuNtuplizer::computeDoca(reco::TransientTrack& track, const RefCountedKinematicVertex& vertex, const reco::Vertex& refVertex, const AnalyticalImpactPointExtrapolator& extrapolator) 
{
    TrajectoryStateOnSurface tsos = extrapolator.extrapolate(track.impactPointState(), vertex->position()); 
    std::pair<bool, Measurement1D> doca = helper::signedImpactParameter3D(tsos, vertex, refVertex);
    //VertexDistance3D distanceComputer;
    std::pair<bool, Measurement1D> doca2D = helper::signedTransverseImpactParameter(tsos, vertex, refVertex);

    std::pair<bool,Measurement1D> currentIp = IPTools::signedDecayLength3D(tsos, GlobalVector(0,0,1), refVertex); // TODO: check if this really makes sense

    IPvariables IPvars(doca, doca2D, currentIp); 
    return IPvars; 
}

void B0DstarTauNuNtuplizer::resetVectors() 
{
    vec_gentaudm.clear(); 
    vec_gentaup4.clear(); 
    trackMatching.clear(); 
}

void B0DstarTauNuNtuplizer::resetVariables() 
{
    npf_after_dnn = 0; 
    npf_before_dnn = 0; 
    isgen3 = 0; 
    isgen3matched = 0; 
    npf_qr = 0; 
    ptsum = 0.; 
    resetVectors(); 
}


bool B0DstarTauNuNtuplizer::fillBranches(edm::Event const & event, const edm::EventSetup& iSetup)
{
    // std::cout << "---------------- event, run, lumi = " << event.id().event() << " " << event.id().run() << " " << event.id().luminosityBlock() << "----------------" << std::endl;

    nBranches_->cutflow->Increment("Initial"); 

    nBranches_->GenMatchCutflow->Increment("Num events"); 

    resetVariables(); 

    /********************************************************************
    *
    * Step1: check if the B-parking trigger is fired, 
    * namely HLT_MuX_IPY 
    * 
    ********************************************************************/

    event.getByToken(HLTtriggersToken_, HLTtriggers_);
    const edm::TriggerNames& trigNames = event.triggerNames(*HLTtriggers_);

    // Checking if the event was triggered, and filling list of triggers 
    std::vector<std::string> firedTriggerNames; 
    bool isTriggered = checkTriggers(HLTtriggers_, trigNames, firedTriggerNames); 

    // If the event was not triggered, discard
    if(!isTriggered) return false; //TODO: really? 
    nBranches_->cutflow_perevt->Fill(1);

    nBranches_->cutflow->Increment("Triggered"); 

    nBranches_->GenMatchCutflow->Increment("Triggered"); 


    /********************************************************************
    *
    * Step2: pre-select muons for finding the closest vertex ...
    * For muons, no requirement applied
    *
    ********************************************************************/

    event.getByToken(verticeToken_ , vertices_);
    event.getByToken(bsToken_ , beamspot_);
    event.getByToken(muonToken_	, muons_ );
    event.getByToken(triggerObjects_ , triggerObjects);
    event.getByToken(electronToken_ , electrons_ );

    std::vector<pat::Muon> muoncollection;
    muoncollection.clear();


    // Getting trigger matched muons

    for(size_t imuon = 0; imuon < muons_->size(); ++ imuon)
    {
        const pat::Muon & muon = (*muons_)[imuon];

        if(muon.pt() < 4) continue;
        if(TMath::Abs(muon.eta()) > 2.4) continue;
        if(!(muon.track().isNonnull())) continue;
        //    bool isSoft = muon.isSoftMuon(*firstGoodVertex);
        //    bool isGlobal = muon.isGlobalMuon();
        //    bool isTracker = muon.isTrackerMuon();
        //    bool isLoose = muon.isLooseMuon();
        //    bool isTight =  muon.isTightMuon(*firstGoodVertex);
        //    bool isPF = muon.isPFMuon();
        //    if(!(isSoft && isGlobal)) continue;
        //    if(TMath::Abs(muon.muonBestTrack()->dz(firstGoodVertex->position())) > 0.5) continue;


        // Trigger matching of muon 

        bool trigMatch = false;

        for (pat::TriggerObjectStandAlone obj : *triggerObjects)
        {

            obj.unpackPathNames(trigNames);
            obj.unpackFilterLabels(event, *HLTtriggers_);

            std::vector<std::string> pathNamesAll  = obj.pathNames(false);

            bool isPathExist = false;

            for (unsigned h = 0, n = pathNamesAll.size(); h < n; ++h)
            {
                for(int iname=0; iname < (int)firedTriggerNames.size(); iname ++)
                {
                    if(pathNamesAll[h]==firedTriggerNames[iname]) isPathExist = true;
                }
            }

            if(!isPathExist) continue;

            //            bool isFilterExist = false;
            //
            //            for (unsigned hh = 0; hh < obj.filterLabels().size(); ++hh){
            //
            //                if(obj.filterLabels()[hh].find(finalTriggerFilterObjName) != std::string::npos){
            //                    isFilterExist = true;
            //                }
            //            }
            //
            //            if(!isFilterExist) continue;

            Float_t trigger_dR = reco::deltaR(obj.eta(), obj.phi(), muon.eta(), muon.phi());

            if(trigger_dR < 0.1) trigMatch = true;
        }

        if(!trigMatch) continue;

        //	std::cout << "imuon = " << imuon << " "  << muon.pt() << std::endl;

        muoncollection.push_back(muon);
    }

    //  std::cout << "number of matched muon = " << muoncollection.size() << std::endl;
    
    if(!(muoncollection.size() >= 1)) return false;
    nBranches_->cutflow_perevt->Fill(2);

    nBranches_->cutflow->Increment("Muon trigger match"); 

    nBranches_->GenMatchCutflow->Increment("Trigger matched");


    // Identifying the muon vertex 

    // Setting up TransienTrackBuilder and extrapolator 
    iSetup.get<TransientTrackRecord>().get("TransientTrackBuilder", builder); // TODO: move this into the constructor  no here it is only built if needed (more efficient)

    iSetup.get<IdealMagneticFieldRecord>().get(fieldHandle);    // TODO: put this at top 
    fMagneticField = fieldHandle.product();

    AnalyticalImpactPointExtrapolator extrapolator(fMagneticField); 


    const reco::TrackRef muonTrackRef = muoncollection[0].muonBestTrack();
    reco::TransientTrack muonTrack = (*builder).build(muonTrackRef);    

    event.getByToken(packedpfcandidatesToken_, packedpfcandidates_);
    event.getByToken(losttrackToken_, losttrack_); // not used? // TODO: remove 

    // This is for constructing D* meson
    PFtrackCollection tracksprefiltered; 
    // This is for constructing tau
    PFtrackCollection trackscollection; 

    std::vector<PiTrackCandidate> trackscandcollection; 

    if (isMC) particleDataHandle = iSetup.getHandle(particleDataToken);

    // TODO: why different collections? 


    Point GenVertexB; 
    TLorentzVector genKP4, genPiP4; 
    if(isMC) 
    {
        if (verbosity >= verbosityLevel::debug) std::cout << "Before GenMatching. " << std::endl; 
        //doGenMatching(event); 
        alternativeGenUnpacking(event, sample); 
        if (verbosity >= verbosityLevel::debug) std::cout << "After GenMatching. " << std::endl; 

        genMatchTracks(packedpfcandidates_); 

        genMatchTracks(losttrack_); 

        //edm::ESHandle<ParticleDataTable> particleDataHandle;
        //particleDataHandle = iSetup.getHandle(particleDataToken);

        //std::cout << myGenInfo->getGeneratedDecay(genParticles_, particleDataHandle) << std::endl; 

        if (verbosity >= verbosityLevel::info) std::cout << "MC gen gollection content (B0, Dstar, D0, K, pi, pis, tau, taupi, pi0, nubar, nu): " << genB0.size() << ", " << genDstar.size() << ", " << genD0.size() << ", " << genK.size() << ", " << genPi.size() << ", " << genPis.size() << ", " 
                                                                                                            << genTau.size() << ", " << genTauPis.size() << ", " << genTauPi0.size() << ", " << genNu.size() << ", " << genNuBar.size() << std::endl; 

        if ((genB0.size()==1) // The B0
            && (genDstar.size()==1) //The Dstar
            && (genD0.size()==1) && (genPis.size()==1) // The daughters of the Dstar
            && (genK.size()==1) && (genPi.size()==1) // The daughters of the D0 
            //&& (genTau.size()==1) // The tau
            //&& (genTauPis.size()==1) && (genTauPis.at(0).size()==3) // The tau daughters
            //&& (genNu.size()==1) && (genNuBar.size()==1) // The neutrinos
         )
        {
            nBranches_->GenMatchCutflow->Increment("Gen signal");
            GenVertexB = genB0.at(0)->vertex(); 
        }
        else 
        {
            //return false; 
        }
    

        /*if (genB0.size() > 0 && (verbosity >= verbosityLevel::debug)) std::cout << "Gen matched B0 pdgid: " << genB0.at(0)->pdgId() << " as expected, 511 for B0. " << std::endl;   

        if (verbosity >= verbosityLevel::info) std::cout << "New event" << std::endl; 
        // Unpacking the gen particles
        int validGenP4 = 0; 
        if ((genPi.size() > 0) && (genK.size() > 0)) 
        {
            //assert((genPi.size() == 1) && (genK.size()==1)); 
            for (size_t m=0; m<genPi.size(); m++) 
            {
                const reco::GenParticle* genparticle = genPi.at(m); 
                if (TMath::Abs(genparticle->pdgId()) == 321) 
                {
                    if (verbosity >= verbosityLevel::warning) std::cerr << "ERROR: pi from D0 unpacked as as a kaon: " << genparticle->pdgId() << " remaining after filtering. " << std::endl; 
                    validGenP4 = -9999;
                }
                else if (TMath::Abs(genparticle->pdgId()) == 211) 
                {
                    genPiP4.SetPtEtaPhiM(genparticle->pt(), genparticle->eta(), genparticle->phi(), genparticle->mass()); 
                    validGenP4 +=10; 
                }
                else 
                {
                    if (verbosity >= verbosityLevel::warning) std::cerr << "ERROR: Additional decay product of D0 with PDGID: " << genparticle->pdgId() << " remaining after filtering. " << std::endl; 
                    validGenP4 = -9999; 
                }
            }
            for (size_t m=0; m<genK.size(); m++) 
            {
                const reco::GenParticle* genparticle = genK.at(m); 
                if (TMath::Abs(genparticle->pdgId()) == 321) 
                {
                    genKP4.SetPtEtaPhiM(genparticle->pt(), genparticle->eta(), genparticle->phi(), genparticle->mass()); 
                    validGenP4+=1; 
                }
                else if (TMath::Abs(genparticle->pdgId()) == 211) 
                {
                    if (verbosity >= verbosityLevel::warning) std::cerr << "ERROR: K from D0 unpacked as as a pion: " << genparticle->pdgId() << " remaining after filtering. " << std::endl; 
                    validGenP4 = -9999;
                }
                else 
                {
                    if (verbosity >= verbosityLevel::warning) std::cerr << "ERROR: Additional decay product of D0 with PDGID: " << genparticle->pdgId() << " remaining after filtering. " << std::endl; 
                    validGenP4 = -9999; 
                }
            }
            //assert(validGenP4 == 11); // TODO: Do we not accept KK as final state for the D0? 
        }*/
        //else return false; 

    }

    

    // Looping over all vertices and finding the colosest in z 
    Float_t dzMuonVtx = 9999.;
    muonVertex = *(vertices_->begin());
    int count = 0; 
    int closest = -1; 
    double deltaRecoGenVtx = 9999.; 
    int closestToGen = -1; 
    for( reco::VertexCollection::const_iterator vtx = vertices_->begin(); vtx != vertices_->end(); ++vtx)
    {
        //std::cout << "Vertex pt2: " << vtx->pt2() << std::endl;
        Float_t localDz = TMath::Abs(vtx->position().z() - muoncollection[0].vz());

        //bool isFake = (vtx->chi2()==0 && vtx->ndof()==0);
        //if( !isFake && vtx->ndof()>=4. && vtx->position().Rho()<=2.0 && fabs(vtx->position().Z())<=24.0) {
        //  irstGoodVertex = vtx;
        //  reak;
        //}
        double diff = 9999.; 
        if (genB0.size()>=1) diff= (vtx->position() - GenVertexB).Mag2(); 
        //TMath::Abs(vtx->position().z() - GenVertexB.z()); 


        if(localDz < dzMuonVtx)
        {
            dzMuonVtx = localDz; 
            muonVertex = *vtx; 
            closest = count; 
        }
        if (diff < deltaRecoGenVtx) 
        {
            deltaRecoGenVtx = diff; 
            closestToGen = count; 
        }
        count++; 
    }
    nBranches_->muVertexIdx->Fill(closest); 
    nBranches_->genVertexIdx->Fill(closestToGen); 
    

    // now muonVertex contains the reco::Vertex closest in z to the muon vertex 





  /********************************************************************
   *
   * Step6: Tau selection
   *        Just select highest in pT but there might be better selection ...
   *
   ********************************************************************/

    

    //nBranches_->GenMatchCutflow->Increment("D0 gen daughters"); 

    // Filter pat::PackedCandidates 

    //bool KaonMatched = false, PionMatched = false; 

    std::unordered_map<int, CutFlow> perfilterMatching; 

    // If needed add genmatching by closest radius 

    for( size_t ii = 0; ii < packedpfcandidates_->size(); ++ii )
    {

        const pat::PackedCandidate* const pf = &(packedpfcandidates_)->at(ii);

        // Match tracks to gen tracks
        int matching = matchTrack(*pf); 
        int category = (matching >= 4) ? 4 : matching; 


        /*TLorentzVector cand; 
        cand.SetPtEtaPhiM(pf->pt(), pf->eta(), pf->phi(), mass_kaon);
        
        if (isMC && !(genB0.size()<1)) 
        {
            bool isMatchedK = false, isMatchedPi = false; 
            if ((cand.DeltaR(genKP4) < fGenMatchDrThres) && (cand.Pt()/genKP4.Pt() < fGenMatchPtRmax) && (cand.Pt()/genKP4.Pt() > fGenMatchPtRmin)) isMatchedK = true; 
            if ((cand.DeltaR(genPiP4) < fGenMatchDrThres) && (cand.Pt()/genPiP4.Pt() < fGenMatchPtRmax) && (cand.Pt()/genPiP4.Pt() > fGenMatchPtRmin)) isMatchedPi = true; 
            bool isMatched = (isMatchedK || isMatchedPi); 

            if (isMatchedK) KaonMatched = true; 
            if (isMatchedPi) PionMatched = true; 

            if (pf->hasTrackDetails() && isMatched) 
            {
                if (verbosity >= verbosityLevel::debug) std::cout << "Candidate properties: (pt, eta, phi, vz, dz, pdgid, highpurity, hasdetails, npixelhits, nvalidhits, chi2): (" << pf->pt() << ", " << pf->eta() << ", " << pf->phi() << ", " << pf->vz() <<  ", " << pf->vz() - muonVertex.position().z() << ", "
                << pf->pdgId() << ", " << pf->trackHighPurity() << ", " << pf->hasTrackDetails() << ", " << pf->pseudoTrack().hitPattern().numberOfValidPixelHits() << ", " << pf->pseudoTrack().hitPattern().numberOfValidHits() << ", " << pf->pseudoTrack().normalizedChi2() << ", " << (pf->pseudoTrack().normalizedChi2() < 100) << ") " 
                << "matched to (K, pi): (" << isMatchedK << ", " << isMatchedPi << ")" << std::endl; 
            }
            else if (isMatched) 
            {
                if (verbosity >= verbosityLevel::debug) std::cout << "Candidate properties: (pt, eta, phi, vz, dz, pdgid): (" << pf->pt() << ", " << pf->eta() << ", " << pf->phi() << ", " << pf->vz() <<  ", " << pf->vz() - muonVertex.position().z() << ", "
                << pf->pdgId() << ") " 
                << "matched to (K, pi): (" << isMatchedK << ", " << isMatchedPi << ")" << std::endl; 
            }
        }*/

        // Quality cuts 
         if(pf->pt() < 0.5) continue; 
         if (category) perfilterMatching[category].Increment("Track pt");
         if(TMath::Abs(pf->eta()) > 2.5) continue; 
         if (category) perfilterMatching[category].Increment("Track eta");
        if(!pf->hasTrackDetails()) continue; 

        if (category) perfilterMatching[category].Increment("Track Details"); 

        // // PID cut 
         if(TMath::Abs(pf->pdgId())!=211) continue; 
         if (category) perfilterMatching[category].Increment("Track PID");

        // // Require tracks within a dz windows of the trigger muon vertex 
         Float_t precut_dz = pf->vz() - muonVertex.position().z();
         if(TMath::Abs(precut_dz) > dzThres) continue; 

         if (category) perfilterMatching[category].Increment("Delta z cut"); 

        // // Track quality cuts 
         Bool_t hpflag = pf->trackHighPurity();
         if(!hpflag) continue;
         if (category) perfilterMatching[category].Increment("Track purity");
         if(pf->pseudoTrack().hitPattern().numberOfValidPixelHits() < 0) continue;
         if (category) perfilterMatching[category].Increment("Track pixel hit");
         if(pf->pseudoTrack().hitPattern().numberOfValidHits() < 3) continue;
         if (category) perfilterMatching[category].Increment("Track n hits");
         if(pf->pseudoTrack().normalizedChi2() > 100) continue;
         if (category) perfilterMatching[category].Increment("Track chi2");
        

        // Correct the track 
        reco::Track correctedTrack = helper::fix_track(&pf->pseudoTrack()); 
        reco::TransientTrack  tt_track = (*builder).build(&correctedTrack);
        tracksprefiltered.push_back(std::make_pair(edm::Ref(packedpfcandidates_, ii), tt_track)); // TODO: change this to vector of PiTrackCandidates
        trackMatching.push_back(matchTrack((*pf))); 

        ptsum += pf->pt();

    }


    nBranches_->vertex_x = std::vector<std::vector<float> >(tracksprefiltered.size(), std::vector<float>(tracksprefiltered.size(), -999.)); 
    nBranches_->vertex_y = std::vector<std::vector<float> >(tracksprefiltered.size(), std::vector<float>(tracksprefiltered.size(), -999.)); 
    nBranches_->vertex_z = std::vector<std::vector<float> >(tracksprefiltered.size(), std::vector<float>(tracksprefiltered.size(), -999.)); 
    nBranches_->vertex_chi2 = std::vector<std::vector<float> >(tracksprefiltered.size(), std::vector<float>(tracksprefiltered.size(), -999.)); 
    nBranches_->vertex_prob = std::vector<std::vector<float> >(tracksprefiltered.size(), std::vector<float>(tracksprefiltered.size(), -999.)); 
    for (unsigned int i=0; i<tracksprefiltered.size(); i++) 
    {
        reco::TransientTrack& track1 = tracksprefiltered.at(i).second; 
        for (unsigned int j=0; j<i; j++) 
        {
            if (!(i == j )) 
            {
                reco::TransientTrack& track2 = tracksprefiltered.at(j).second; 

                std::vector<RefCountedKinematicParticle> particles;
                particles.push_back(pFactory.particle(track1, pion_mass, chi, ndf, pion_sigma)); 
                particles.push_back(pFactory.particle(track2, pion_mass, chi, ndf, pion_sigma));

                RefCountedKinematicTree TwoTrackTree = kpvFitter.fit(particles);

                if(TwoTrackTree->isEmpty() || !TwoTrackTree->isValid() || !TwoTrackTree->isConsistent()) continue;

                TwoTrackTree->movePointerToTheTop();
                if(!TwoTrackTree->currentParticle()->currentState().isValid()) continue;

                auto vertex = TwoTrackTree->currentDecayVertex();
                if(!vertex->vertexIsValid()) continue;

                double vprob = TMath::Prob(vertex->chiSquared(), vertex->degreesOfFreedom()); 

                std::cout << "Vertex probability: " << vprob << std::endl; 

                nBranches_->vertex_x[i][j] = vertex->position().x(); 
                nBranches_->vertex_y[i][j] = vertex->position().y(); 
                nBranches_->vertex_z[i][j] = vertex->position().z(); 

                nBranches_->vertex_chi2[i][j] = vertex->chiSquared();

                nBranches_->vertex_prob[i][j] = vprob; 
            
            }

        }
    }


    assert(trackMatching.size() == tracksprefiltered.size());
    /*std::cout << "Track matching: "; 
    for (auto num : trackMatching) 
    {
        if (num>0) std::cout << num << " "; 
    }
    std::cout << std::endl; */

    //if (verbosity >= verbosityLevel::debug) std::cout << "Matching: (K, pi, both): (" << KaonMatched << ", " << PionMatched << ", " << (KaonMatched && PionMatched) << ")" << std::endl; 

    //    for( size_t ii = 0; ii < packedpfcandidates_->size(); ++ii ){
    //
    //      pat::PackedCandidate pf = (*packedpfcandidates_)[ii];
    //
    //      pfcollection_pre.push_back(pf);
    //    }

    

    CutFlow merged("prefiltered", "prefiltered cutflow"); 
    for (auto element : perfilterMatching) 
    {
        merged.Merge(element.second); 
    }
    //merged.Print(); 

    for (auto item : merged.Content()) 
    {
        //std::cout << item.first << std::endl; 
        int K = perfilterMatching[1].Evaluate(item.first); 
        int pi = perfilterMatching[2].Evaluate(item.first); 
        int pis = perfilterMatching[3].Evaluate(item.first); 
        int finalstates = perfilterMatching[4].Evaluate(item.first); 
        std::cout << "Presel matching" << K << ", " << pi << ", " << pis << ", " << finalstates << std::endl; 
        if (K && pi && pis && (finalstates >= 3)) 
        {
            nBranches_->GenMatchCutflow->Increment(item.first); 
            //std::cout << "Adding to genmatch cutflow" << std::endl; 
            if (item == merged.Content().back()) tracksmatched = true; // back only works if the vector contains no duplicates
        }
    }


    std::unordered_map<std::string, TLorentzVector> genVectorsMatched; 

    std::vector<D0Candidate> D0cands; 
    if (!tauonly) D0cands = reconstructD0Candidate(event, tracksprefiltered, extrapolator, genVectorsMatched, muoncollection.at(0)); 
    else D0cands = reconstructGenD0Candidate(packedpfcandidates_, extrapolator, genVectorsMatched); 

    //std::vector<D0Candidate> D0gencands = reconstructGenD0Candidate(packedpfcandidates_, extrapolator, genVectorsMatched); 

    //std::cout << "Number of D0 candidates reconstructed and genmatched, gen and reco matched: " << D0cands.size() << ", " << D0gencands.size() << std::endl; 

    if (verbosity >= verbosityLevel::info) std::cout << "Number of D0 candidates: " << D0cands.size() << std::endl; 

    

    if(D0cands.empty()) return false;
    
    nBranches_->cutflow_perevt->Fill(3); 
    nBranches_->cutflow->Increment("D0 reco"); 

    nBranches_->GenMatchCutflow->Increment("D0 reco"); 
    

    //  std::cout << "D0 candidate found with mass = " << Dstarcand.D0.vector.M() << std::endl;

    /********************************************************************
    *
    * Step4: Construct D* meson
    *
    ********************************************************************/

    std::vector<DstarCandidate> Dstarcands; 
    if (!tauonly) 
    {
        Dstarcands = reconstructDstarCandidate(tracksprefiltered, D0cands, extrapolator, genVectorsMatched, muoncollection.at(0)); 
    }
    else 
    {
        Dstarcands = reconstructGenDstarCandidate(packedpfcandidates_, D0cands, extrapolator, genVectorsMatched); 
    }
    //RefCountedKinematicParticle Ds_part_rec = Dstarcand.particle;
    //RefCountedKinematicVertex Ds_vertex_rec = Dstarcand.vertex;
    //Candidate Dscand_rec = Dstarcand.candidate;
    //Float_t Ds_max_pt = Dstarcand.pt;
    //TLorentzVector Ds_tlv_highest = Dstarcand.vector;
    //Int_t sidx = Dstarcand.spidx;
    //Int_t qsp = Dstarcand.qsp; 
    //RefCountedKinematicParticle D0_part_rec = Dstarcand.D0.particle;  // TODO: cleanup this hack !!!   
    //RefCountedKinematicVertex D0_vertex_rec = Dstarcand.D0.vertex;
    //Candidate D0cand_rec = D0cand.candidate;
    //TLorentzVector D0_tlv_highest = Dstarcand.D0.vector;
    //Int_t kidx = Dstarcand.D0.kidx;
    //Int_t pidx = Dstarcand.D0.pidx;
    //Int_t qk = Dstarcand.D0.qk;
    //Int_t qp = Dstarcand.D0.qp;
    //D0Candidate D0cand = Dstarcand.D0; 

    if (verbosity >= verbosityLevel::info) std::cout << "Number of Dstar candidates: " << Dstarcands.size() << std::endl; 

    //std::cout << "Number of Dstar candidates reconstruceted and genmatched, gen and reco matched: " << Dstarcands.size() << ", " << DstarGenCands.size() << std::endl; 

    

    if(Dstarcands.size() == 0) return false;
    nBranches_->cutflow_perevt->Fill(4);

    nBranches_->cutflow->Increment("Dstar reco"); 

    DstarCandidate Dstarcand = Dstarcands.at(0); // TODO: fix this 

    if (verbosity >= verbosityLevel::debug) std::cout << "(D0, Ds) candidates found with mass = (" << Dstarcand.D0.vector.M() << " " << Dstarcand.vector.M() << ")" << std::endl; 
    //std::cout << "Starts to build tau candidate out of " << numOfch << " pion candidates" << std::endl; // TODO: reenable 

    std::vector<Float_t> mydnn; 

//    if(useDNN_)
//    {
//        ///////////////////////////////
//        filterPFcandidatesDNN(pfcollection, mytracks, mydnn); 

//    }
//    else // If use DNN 
//    {
//        pfcollection = pfcollection_pre; 
//        mytracks = mytracks_pre; 
//    }

    // Find closest vertex to Dstar extrapolated flight distance // TODO: extrapolate? possibly wrong
    Float_t dzToClosestVtxThres = 999.;
    reco::Vertex closestVertex;                
    for( reco::VertexCollection::const_iterator vtx = vertices_->begin(); vtx != vertices_->end(); ++vtx)
    {
        Float_t dzToMuVtx = vtx->position().z() - muonVertex.position().z(); 
        Bool_t sameSign = ((Dstarcand.lip * dzToMuVtx) > 0.); 
        // lip of the candidates if computed w.r.t. mu vertex (signed)
        Float_t localdzToClosest = sameSign ? TMath::Abs(dzToMuVtx - Dstarcand.lip) : TMath::Abs(dzToMuVtx + Dstarcand.lip); 
        if(localdzToClosest < dzToClosestVtxThres)
        {
            dzToClosestVtxThres = localdzToClosest;
            closestVertex = *vtx;
        }
    }

    // Compute IP and doca to Dstar vertex 
    for( Int_t i = 0; i < static_cast<Int_t>(tracksprefiltered.size()); i++) 
    {
        if (tracksprefiltered.at(i).first == Dstarcand.D0.Kaon || tracksprefiltered.at(i).first == Dstarcand.D0.Pion || tracksprefiltered.at(i).first == Dstarcand.sPion) continue; 
        const pat::PackedCandidate* pf = &(*tracksprefiltered.at(i).first); 
           
        // Accessing the Dstar vertex 
        RefCountedKinematicVertex& DstarVertex = Dstarcand.vertex; 
        if (verbosity >= verbosityLevel::debug) helper::printout(DstarVertex); 

        // Computing the IP to the Dstar vertex 
        reco::TransientTrack& track = tracksprefiltered.at(i).second; //  _track = (*builder).build(pf.pseudoTrack());
        TrajectoryStateOnSurface _tsos_pf = extrapolator.extrapolate(track.impactPointState(), DstarVertex->position()); // TODO: remove? 
        std::pair<bool, Measurement1D> _cur3DIP_pf = helper::signedImpactParameter3D(_tsos_pf, DstarVertex, muonVertex);
        //VertexDistance3D distanceComputer;
        std::pair<bool, Measurement1D> ip2D = helper::signedTransverseImpactParameter(_tsos_pf, DstarVertex, muonVertex);

        Float_t doca3d = _cur3DIP_pf.second.value();
        Float_t doca3de = _cur3DIP_pf.second.error();
        Float_t doca3ds = _cur3DIP_pf.second.significance(); 

        IPvariables IPvars = computeDoca(track, DstarVertex, muonVertex, extrapolator); //(_cur3DIP_pf, ip2D, ip2D); // TODO: make extrapolator an attribute 

        //std::cout << "track doca error: " << trackCandidate.IPvars[&DstarVertex].docaError() << " " << doca3de << " " << _cur3DIP_pf.first << std::endl; 

        //assert(trackCandidate.IPvars[&DstarVertex].docaError() == doca3de); // TODO: Critical fix this 
        //assert(trackCandidate.IPvars[&DstarVertex].docaSigma() == doca3ds); 
 
        if (doca3d > 0.06) continue; // TODO: relax a bit these cuts 
        if (doca3d < -0.05) continue; 

        //std::cout << "Doca 3D: " << doca3d << std::endl; 

        //if (abs(doca3d) > 0.03) continue; // TODO: change to a plot -0.04 < 0.06 + => point of closest approach after SV, - before 

        // TODO: check deltaR Dstar pi track 
        Float_t dRDstarPiTrack = reco::deltaR(Dstarcand.vector.Eta(), Dstarcand.vector.Phi(), pf->eta(), pf->phi());  
        if (dRDstarPiTrack > 1.) continue; 

        Bool_t isAssociate = static_cast<bool>(pf->vertexRef()->z()==muonVertex.position().z()); // TODO: check if other method 
        Float_t deltaZtoPV = pf->vz() - muonVertex.position().z();

        Float_t dzToClosestVertex = pf->vertexRef()->z() - closestVertex.position().z(); 
        //Float_t dzToClosestVertex = -999.;
        //for( reco::VertexCollection::const_iterator vtx = vertices_->begin(); vtx != vertices_->end(); ++vtx)
        //{
        //    if(pf->vertexRef()->z()==vtx->position().z())
        //    {
        //        dzToClosestVertex = closestVertex.position().z() - vtx->position().z();
        //    }
        //}

        // Delta z between track and chosen PV  < 0.12 cm for J/Psi (already implemented above)


        // Pick highest in pT, look at B distribution

        // compute q^2 look at Yuta J/Psi tau ntupliser

        // B mass as function of Dstar mass 2D plot 

        // mass square like other analysis 

        // Check if raw from B-parked (subset about 1%)  use real dataset 

        assert(IPvars.doca() == doca3d); // TODO: remove 
        //assert(IPvars.doca2D() == ip2D.second.value()); 
        std::cout << "Filling a track " << std::endl;
        nBranches_->track_doca.push_back(IPvars.doca()); 
        nBranches_->track_docaerror.push_back(IPvars.docaError()); 
        nBranches_->track_docasigma.push_back(IPvars.docaSigma()); 
        nBranches_->track_dR_Dstar.push_back(dRDstarPiTrack); 
        nBranches_->track_doca2D.push_back(IPvars.doca2D()); 
        nBranches_->track_doca2Derror.push_back(IPvars.doca2DError()); 
        nBranches_->track_doca2Dsigma.push_back(IPvars.doca2DSigma()); // TODO: fix this
        std::cout << "DOCA info done " <<std::endl;
        nBranches_->track_eta.push_back(pf->eta()); 
        nBranches_->track_pt.push_back(pf->pt()); 
        nBranches_->track_phi.push_back(pf->phi()); 
        nBranches_->track_charge.push_back(pf->charge()); 
        nBranches_->track_mass.push_back(pf->mass()); 
        std::cout << "Basic info done" << std::endl;
        nBranches_->track_isAssociatedToPV.push_back(isAssociate); 
        nBranches_->track_dzToPV.push_back(deltaZtoPV); 
        nBranches_->track_dzToClosestVertex.push_back(dzToClosestVertex);
        nBranches_->track_pvAssociationQuality.push_back(pf->pvAssociationQuality()); 
        std::cout << "PV info done" <<std::endl;
        nBranches_->track_chi2.push_back(track.chi2());
        nBranches_->track_ndof.push_back(track.ndof());
        std::cout << "chi2/etc done " << std::endl;
        nBranches_->track_qoverp.push_back(track.track().qoverp());
        nBranches_->track_lambda.push_back(track.track().lambda());
        nBranches_->track_phi_orig.push_back(track.track().phi());
        nBranches_->track_theta.push_back(track.track().theta());
        nBranches_->track_dxy.push_back(track.track().dxy());
        nBranches_->track_dsz.push_back(track.track().dsz());
        nBranches_->track_dz.push_back(track.track().dz());
    
        auto Cov = track.track().covariance();
        nBranches_->track_cov_00.push_back(Cov(0,0));
        nBranches_->track_cov_01.push_back(Cov(0,1));
        nBranches_->track_cov_02.push_back(Cov(0,2));
        nBranches_->track_cov_03.push_back(Cov(0,3));
        nBranches_->track_cov_04.push_back(Cov(0,4));
        nBranches_->track_cov_11.push_back(Cov(1,1));
        nBranches_->track_cov_12.push_back(Cov(1,2));
        nBranches_->track_cov_13.push_back(Cov(1,3));
        nBranches_->track_cov_14.push_back(Cov(1,4));
        nBranches_->track_cov_22.push_back(Cov(2,2));
        nBranches_->track_cov_23.push_back(Cov(2,3));
        nBranches_->track_cov_24.push_back(Cov(2,4));
        nBranches_->track_cov_33.push_back(Cov(3,3));
        nBranches_->track_cov_34.push_back(Cov(3,4));
        nBranches_->track_cov_44.push_back(Cov(4,4));

       
 







        nBranches_->track_vx.push_back(track.track().vx());
        nBranches_->track_vy.push_back(track.track().vy());
        nBranches_->track_vz.push_back(track.track().vz());
        nBranches_->track_beta.push_back(track.track().beta());
        nBranches_->track_px.push_back(track.track().px());
        nBranches_->track_py.push_back(track.track().py());
        nBranches_->track_pz.push_back(track.track().pz());



       

        PiTrackCandidate trackCandidate(&(tracksprefiltered.at(i))); 
        trackCandidate.isAssociatedToPV = isAssociate; 
        trackCandidate.dzToPV = deltaZtoPV; 
        trackCandidate.dzToClosestVtx = dzToClosestVertex; 
        trackCandidate.pvAssociationQuality = pf->pvAssociationQuality(); // TODO: remove, use directly pf quantity 
        trackscollection.push_back(tracksprefiltered.at(i)); 
        trackCandidate.IPvars["Dstarvtx"] = IPvars; 
        KinematicVertexFactory vtxFactory; 
        RefCountedKinematicVertex muKinVtx = vtxFactory.vertex(VertexState(RecoVertex::convertPos(muonVertex.position()), RecoVertex::convertError(muonVertex.error())), muonVertex.chi2(), muonVertex.ndof()); 
        IPvariables IPvarsPV = computeDoca(track, muKinVtx, *DstarVertex, extrapolator);
        trackCandidate.IPvars["PV"] = IPvarsPV; 
        trackCandidate.matching = trackMatching.at(i); 
        // GenMatch traccks to tau pions 
        TLorentzVector piVec; 
        piVec.SetPtEtaPhiM(pf->pt(), pf->eta(), pf->phi(), pion_mass); 

        int match = 0; 
        if (isMC && !(genTauPis.size()<1) && TString(sample).Contains("Sig")) 
        {
            for (auto genPi : genTauPis.at(0)) 
            {
                // Check which matches 
                auto genPiVec = getKinematics(genPi); 
                if (isGenMatch(piVec, genPiVec)) match++; 
            }
        }

        if (match == 1) trackCandidate.matched = true; 
        trackscandcollection.push_back(trackCandidate); 

        nBranches_->track_PV_doca.push_back(-IPvarsPV.doca()); 
        nBranches_->track_PV_docaerror.push_back(-IPvarsPV.docaError()); 
        nBranches_->track_PV_docasigma.push_back(IPvarsPV.docaSigma()); 
        nBranches_->track_PV_doca2D.push_back(-IPvarsPV.doca2D()); 
        nBranches_->track_PV_doca2Derror.push_back(-IPvarsPV.doca2DError()); 
        nBranches_->track_PV_doca2Dsigma.push_back(IPvarsPV.doca2DSigma()); 

        assert(trackCandidate.IPvars["Dstarvtx"].doca() == doca3d); 

        assert(trackCandidate.pf() == tracksprefiltered.at(i).first); 
        std::cout << "Finished filling a track " << std::endl;

        // TODO: implement doca2d, dz, pvAssociationQuality, pt, eta, phi 

    }

    if (verbosity >= verbosityLevel::info) std::cout << TString::Format("Number of preselected tracks: %d, from %d", static_cast<int>(trackscollection.size()), static_cast<int>(tracksprefiltered.size())) << std::endl; 
    nBranches_->track_pre_multiplicity = tracksprefiltered.size(); 
    nBranches_->track_multiplicity = trackscollection.size(); 
    assert(trackscollection.size() == trackscandcollection.size()); 

    if (useDNN_) filterPFcandidatesDNN(trackscandcollection, Dstarcand); 

    if (verbosity >= verbosityLevel::debug) std::cout << "After DNN preselection. " << std::endl; 

    std::vector<bool> matched(trackscollection.size(), false); 


    std::vector<taucand> cands; 
    auto tauAndB = reconstructTauCandidate(event, trackscandcollection, Dstarcand, mydnn, extrapolator, muoncollection.at(0), tracksprefiltered); 
    const size_t numOfch = static_cast<size_t>(trackscollection.size()); 

    

    for (auto tau : trackscandcollection) //  TODO: fix this 
    {
        nBranches_->track_isgenmatched.push_back(static_cast<Int_t>(tau.matched)); 
        if (tau.matched) 
        {
            nBranches_->track_genmatched_doca.push_back(tau.IPvars["Dstarvtx"].doca()); 
            nBranches_->track_genmatched_docaerror.push_back(tau.IPvars["Dstarvtx"].docaError()); 
            nBranches_->track_genmatched_docasigma.push_back(tau.IPvars["Dstarvtx"].docaSigma()); 
            nBranches_->track_genmatched_dR_Dstar.push_back(tau.pf()->vz() - muonVertex.position().z()); 
            nBranches_->track_genmatched_doca2D.push_back(tau.IPvars["Dstarvtx"].doca2D()); 
            nBranches_->track_genmatched_doca2Derror.push_back(tau.IPvars["Dstarvtx"].doca2DError()); 
            nBranches_->track_genmatched_docasigma.push_back(tau.IPvars["Dstarvtx"].doca2DSigma()); 
            nBranches_->track_genmatched_eta.push_back(tau.pf()->eta()); 
            nBranches_->track_genmatched_pt.push_back(tau.pf()->pt()); 
            nBranches_->track_genmatched_phi.push_back(tau.pf()->phi()); 
            nBranches_->track_genmatched_charge.push_back(tau.pf()->charge()); 
            nBranches_->track_genmatched_isAssociatedToPV.push_back(static_cast<bool>(tau.pf()->vertexRef()->z()==muonVertex.position().z())); //TODO: Do not compute this several times
            nBranches_->track_genmatched_dzToPV.push_back(tau.pf()->vertexRef()->z() - closestVertex.position().z());

            nBranches_->track_genmatched_chi2.push_back(tau.track().chi2());
            nBranches_->track_genmatched_ndof.push_back(tau.track().ndof());   
            nBranches_->track_genmatched_qoverp.push_back(tau.track().track().qoverp());
            nBranches_->track_genmatched_lambda.push_back(tau.track().track().lambda());
            nBranches_->track_genmatched_phi_orig.push_back(tau.track().track().phi());
            nBranches_->track_genmatched_theta.push_back(tau.track().track().theta());
            nBranches_->track_genmatched_dxy.push_back(tau.track().track().dxy());
            nBranches_->track_genmatched_dsz.push_back(tau.track().track().dsz());
            nBranches_->track_genmatched_dz.push_back(tau.track().track().dz());
	    nBranches_->track_genmatched_vx.push_back(tau.track().track().vx());
            nBranches_->track_genmatched_vy.push_back(tau.track().track().vy());
            nBranches_->track_genmatched_vz.push_back(tau.track().track().vz());
            nBranches_->track_genmatched_beta.push_back(tau.track().track().beta());
            nBranches_->track_genmatched_px.push_back(tau.track().track().px());
            nBranches_->track_genmatched_py.push_back(tau.track().track().py());
            nBranches_->track_genmatched_pz.push_back(tau.track().track().pz());


        }
    }
    assert(nBranches_->track_isgenmatched.size() == nBranches_->track_pt.size()); 
    assert(numOfch == nBranches_->track_pt.size()); 
    //  std::vector<Int_t> dict_idx;
    Int_t ncomb = 0;

//  bool isRight_bS = false;
//  bool isRight_aS = false;
//  int isRight_bS_ith = -1;
//  int isRight_aS_ith = -1;
//  int isRight_bS_n = 0;
//  int isRight_aS_n = 0;

    if(tauAndB.size()==0) return false;
    nBranches_->cutflow_perevt->Fill(5);

    //if (verbosity >= verbosityLevel::debug) std::cout << "Dstar charge: " << Dstarcand.pisq << ", tau charge: " << cands.at(0).cand_tau_charge << std::endl; 


    //if (verbosity >= verbosityLevel::info) std::cout << "Number of tau candidates: " << cands.size() << std::endl; 

    nBranches_->cutflow->Increment("Tau reco"); 

    //Int_t nPi0 = 0; 
    for (unsigned int i=0; i < packedpfcandidates_->size(); i++) 
    {
        auto& pf = packedpfcandidates_->at(i); 
        //std::cout << "Pdgid of pf: " << pf.pdgId() << std::endl; 
        if (pf.pdgId() == 130) 
        { // It is a pi0 
            //std::cout << "Found pi0 with pdgid " << pf.pdgId() << std::endl; 
            if (reco::deltaR(Dstarcand.vector.Eta(), Dstarcand.vector.Phi(), pf.eta(), pf.phi()) < 1.) 
            {
                // Found a pi0 within Dr of 1 from Dstar
                nBranches_->nPi0++; 
            }
        
        }
    }


    // Filling the branches
    nBranches_->BsDstarTauNu_mu1_pt.push_back(muoncollection[0].pt()); // TODO: fix this 
    nBranches_->BsDstarTauNu_mu1_eta.push_back(muoncollection[0].eta());
    nBranches_->BsDstarTauNu_mu1_phi.push_back(muoncollection[0].phi());
    nBranches_->BsDstarTauNu_mu1_mass.push_back(muoncollection[0].mass());
    nBranches_->BsDstarTauNu_mu1_q.push_back(muoncollection[0].charge());
    nBranches_->BsDstarTauNu_mu1_isLoose.push_back(muoncollection[0].isLooseMuon());
    nBranches_->BsDstarTauNu_mu1_isTight.push_back(muoncollection[0].isTightMuon(muonVertex));
    nBranches_->BsDstarTauNu_mu1_isPF.push_back(muoncollection[0].isPFMuon());
    nBranches_->BsDstarTauNu_mu1_isGlobal.push_back(muoncollection[0].isGlobalMuon());
    nBranches_->BsDstarTauNu_mu1_isTracker.push_back(muoncollection[0].isTrackerMuon());
    nBranches_->BsDstarTauNu_mu1_isSoft.push_back(muoncollection[0].isSoftMuon(muonVertex));
    nBranches_->BsDstarTauNu_mu1_vx.push_back(muoncollection[0].vx());
    nBranches_->BsDstarTauNu_mu1_vy.push_back(muoncollection[0].vy());
    nBranches_->BsDstarTauNu_mu1_vz.push_back(muoncollection[0].vz());
    nBranches_->BsDstarTauNu_mu1_iso.push_back(1.);
    nBranches_->BsDstarTauNu_mu1_dbiso.push_back(MuonPFIso(muoncollection[0]));

    nBranches_->BsDstarTauNu_PV_vx.push_back(vertices_->begin()->position().x());
    nBranches_->BsDstarTauNu_PV_vy.push_back(vertices_->begin()->position().y());
    nBranches_->BsDstarTauNu_PV_vz.push_back(vertices_->begin()->position().z());

        //      if(myVertex.isValid()){
        //  nBranches_->BsDstarTauNu_bbPV_refit_vx.push_back(myVertex.position().x());
        //  nBranches_->BsDstarTauNu_bbPV_refit_vy.push_back(myVertex.position().y());
        //  nBranches_->BsDstarTauNu_bbPV_refit_vz.push_back(myVertex.position().z());
        //      }else{
    nBranches_->BsDstarTauNu_bbPV_refit_vx.push_back(-1);
    nBranches_->BsDstarTauNu_bbPV_refit_vy.push_back(-1);
    nBranches_->BsDstarTauNu_bbPV_refit_vz.push_back(-1);
        //      }

    nBranches_->BsDstarTauNu_bbPV_vx.push_back(muonVertex.position().x());
    nBranches_->BsDstarTauNu_bbPV_vy.push_back(muonVertex.position().y());
    nBranches_->BsDstarTauNu_bbPV_vz.push_back(muonVertex.position().z());


        //////////////////////////////

    nBranches_->BsDstarTauNu_k_charge.push_back(Dstarcand.D0.kq);
    nBranches_->BsDstarTauNu_pi_charge.push_back(Dstarcand.D0.piq);
    nBranches_->BsDstarTauNu_spi_charge.push_back(Dstarcand.pisq);


    // Filling the D0 and Dstar variables

    finaliseDstarCandidate(Dstarcand); 
    fillDstarVariables(Dstarcand, *nBranches_); 


    // Filling the tau candidates 

    fillTauVariables(tauAndB, *nBranches_); 

    // MatchCheck genMatchStatus; 
    //if (isMC) nBranches_->genmatchingCheck->Fill(verifyGenMatching(Dstarcand, cands.at(ic), pf1, pf2, pf3, genMatchStatus)); // TODO: fix 

    std::sort(tauAndB.begin(), tauAndB.end(), SortCandidates); 

    auto& selected = tauAndB.at(0); 
    bool tauWithOppositeCharge = false; 
    for (auto element: tauAndB) 
    {
        if (element.first.q == -Dstarcand.q) 
        {
            selected = element; 
            tauWithOppositeCharge = true; 
            break; 
        }
    }

    TauCandidate& highestPtTau = selected.first; 
    BCandidate & BhighestPtTau = selected.second; 

    if (tauWithOppositeCharge) 
    {
        fillTauVariables(highestPtTau, *nBranches_); 
        fillBVariables(BhighestPtTau, *nBranches_); 
    }

    nBranches_->BsDstarTauNu_nCandidates.push_back(tauAndB.size()); // TODO: rename

    //if (isMC) assert(genB0.size() == 1); 

    for (unsigned int i=0; i<genB0.size(); i++) 
    {
        TLorentzVector genq2 = convertLorentzVector(genB0.at(i)->p4()) - convertLorentzVector(genDstar.at(i)->p4()); 
        TLorentzVector missingM2; 
        if (genTau.size() > 0) 
        {
            missingM2 = convertLorentzVector(genB0.at(i)->p4()) - convertLorentzVector(genDstar.at(i)->p4()) - convertLorentzVector(genTau.at(i)->p4()); 
        }
        //TLorentzVector crosscheck = genB0P4.at(i) - genDstarP4.at(i); 
        //std::cout << "q2: " << genq2.M2() << ", " << crosscheck.M2() << std::endl; 
        //assert(genq2.M2()==crosscheck.M2()); 
        nBranches_->gen_q2.push_back(genq2.M2()); 
        nBranches_->gen_mm2.push_back(missingM2.M2()); 
        nBranches_->gen_ptmiss.push_back(missingM2.Pt()); 
        nBranches_->gen_ptB.push_back(genB0.at(i)->pt()); 

    }

    // Getting the tau candidate
    //taucand pickedCand = cands.at(0); 
    //if (isMC) 
    //{
    //    // We take the genmatched one //TODO: decide if we really want this behaviour
    //    for (unsigned int i=0; i<cands.size(); i++)
    //    {
    //        if (cands.at(i).cand_tau_isRight) pickedCand = cands.at(i); //Add the genmatched one
    //    }
    //}
    /*else 
    {
        pickedCand = cands.at(0); 
    }*/


    /*nBranches_->B_pt.push_back(pickedCand.cand_b_pt);
    nBranches_->B_eta.push_back(pickedCand.cand_b_eta);
    nBranches_->B_phi.push_back(pickedCand.cand_b_phi);
    nBranches_->B_mass.push_back(pickedCand.cand_b_mass);
    nBranches_->B_vprob.push_back(pickedCand.cand_b_vprob);
    nBranches_->B_lip.push_back(pickedCand.cand_b_lip);
    nBranches_->B_lips.push_back(pickedCand.cand_b_lips);
    nBranches_->B_pvip.push_back(pickedCand.cand_b_pvip);
    nBranches_->B_pvips.push_back(pickedCand.cand_b_pvips);
    nBranches_->B_fls3d.push_back(pickedCand.cand_b_fls3d);
    nBranches_->B_fl3d.push_back(pickedCand.cand_b_fl3d);
    nBranches_->B_alpha.push_back(pickedCand.cand_b_alpha);

    if (isMC) assert(genB0.size() == 1); 

    for (unsigned int i=0; i<genB0.size(); i++) 
    {
        TLorentzVector genq2 = convertLorentzVector(genB0.at(i)->p4()) - convertLorentzVector(genDstar.at(i)->p4()); 
        TLorentzVector missingM2 = convertLorentzVector(genB0.at(i)->p4()) - convertLorentzVector(genDstar.at(i)->p4()) - convertLorentzVector(genTau.at(i)->p4()); 
        //TLorentzVector crosscheck = genB0P4.at(i) - genDstarP4.at(i); 
        //std::cout << "q2: " << genq2.M2() << ", " << crosscheck.M2() << std::endl; 
        //assert(genq2.M2()==crosscheck.M2()); 
        nBranches_->gen_q2.push_back(genq2.M2()); 
        nBranches_->gen_mm2.push_back(missingM2.M2()); 
        nBranches_->gen_ptmiss.push_back(missingM2.Pt()); 
        nBranches_->gen_ptB.push_back(genB0.at(i)->pt()); 

    }

    std::vector<RefCountedKinematicParticle> allParticles4doc;

    allParticles4doc.push_back(pFactory.particle(muonTrack, muon_mass, chi, ndf, muon_sigma));
    allParticles4doc.push_back(pFactory.particle(trackscollection.at(pickedCand.cand_tau_id1).second, pion_mass, chi, ndf, pion_sigma));
    allParticles4doc.push_back(pFactory.particle(trackscollection.at(pickedCand.cand_tau_id2).second, pion_mass, chi, ndf, pion_sigma));
    allParticles4doc.push_back(pFactory.particle(trackscollection.at(pickedCand.cand_tau_id3).second, pion_mass, chi, ndf, pion_sigma));


    nBranches_->BsDstarTauNu_B_maxdoca.push_back(getMaxDoca(allParticles4doc));
    nBranches_->BsDstarTauNu_B_mindoca.push_back(getMinDoca(allParticles4doc));
    nBranches_->BsDstarTauNu_B_vx.push_back(pickedCand.cand_b_vx);
    nBranches_->BsDstarTauNu_B_vy.push_back(pickedCand.cand_b_vy);
    nBranches_->BsDstarTauNu_B_vz.push_back(pickedCand.cand_b_vz);

    nBranches_->BsDstarTauNu_B_iso.push_back(pickedCand.cand_b_iso);
    nBranches_->BsDstarTauNu_B_iso_ntracks.push_back(pickedCand.cand_b_iso_ntracks);
    nBranches_->BsDstarTauNu_B_iso_mindoca.push_back(pickedCand.cand_b_iso_mindoca);


    TLorentzVector Tlv_B;
    TLorentzVector Tlv_Ds;
    TLorentzVector Tlv_tau;

    //nBranches_->BsDstarTauNu_B_pt.push_back(cands[ic].cand_b_pt);
    //nBranches_->BsDstarTauNu_B_eta.push_back(cands[ic].cand_b_eta);
    //nBranches_->BsDstarTauNu_B_phi.push_back(cands[ic].cand_b_phi);
    //nBranches_->BsDstarTauNu_B_mass.push_back(cands[ic].cand_b_mass);

    Tlv_B.SetPtEtaPhiM(pickedCand.cand_b_pt,
        pickedCand.cand_b_eta,
        pickedCand.cand_b_phi,
        pickedCand.cand_b_mass);

    Tlv_Ds.SetPtEtaPhiM(Dstarcand.particle->currentState().globalMomentum().perp(),
        Dstarcand.particle->currentState().globalMomentum().eta(),
        Dstarcand.particle->currentState().globalMomentum().phi(),
        Dstarcand.particle->currentState().mass());


    Tlv_tau.SetPtEtaPhiM(pickedCand.cand_tau_pt,
        pickedCand.cand_tau_eta,
        pickedCand.cand_tau_phi,
        pickedCand.cand_tau_mass);


    // Correcting B0 mass 
    Tlv_B *= (mass_B0/Tlv_B.M()); 

    Float_t mm2 = (Tlv_B - Tlv_Ds - Tlv_tau).M2();
    //    std::cout << "check:" << (Tlv_B - Tlv_Ds - Tlv_tau).M() << " " << mm2 << std::endl;

    Float_t q2 = (Tlv_B - Tlv_Ds).M2();
    nBranches_->BsDstarTauNu_B_mm2.push_back(mm2);
    nBranches_->BsDstarTauNu_B_q2.push_back(q2);

    //    std::cout << "before:" << Tlv_tau.Px() << " " << Tlv_tau.Py() << " " << Tlv_tau.Pz() << " " << Tlv_tau.M() << " " << Tlv_tau.E() << std::endl;
    Tlv_tau.Boost( -Tlv_B.BoostVector() );
    //    std::cout << "after:" << Tlv_tau.Px() << " " << Tlv_tau.Py() << " " << Tlv_tau.Pz() << " " << Tlv_tau.M() << " " << Tlv_tau.E()<< std::endl;

    nBranches_->BsDstarTauNu_B_Es.push_back(Tlv_tau.E());

    Float_t ptback = pickedCand.cand_b_pt*mass_B0/pickedCand.cand_b_mass;
    nBranches_->BsDstarTauNu_B_ptback.push_back(ptback);*/


    if (Dstarcand.match) 
    {
        for (unsigned int i=0; i<1; i++) // TODO: hack, as of now genmatched get overwritten by last if more than one 
        {
            nBranches_->BsDstarTauNu_gen_K_pt.push_back(genVectorsMatched.at("K").Pt()); 
            nBranches_->BsDstarTauNu_gen_K_eta.push_back(genVectorsMatched.at("K").Pt()); 
            nBranches_->BsDstarTauNu_gen_K_phi.push_back(genVectorsMatched.at("K").Pt()); 
            nBranches_->BsDstarTauNu_gen_pi_pt.push_back(genVectorsMatched.at("pi").Pt()); 
            nBranches_->BsDstarTauNu_gen_pi_eta.push_back(genVectorsMatched.at("pi").Pt()); 
            nBranches_->BsDstarTauNu_gen_pi_phi.push_back(genVectorsMatched.at("pi").Pt()); 
            nBranches_->BsDstarTauNu_gen_pis_pt.push_back(genVectorsMatched.at("pis").Pt()); 
            nBranches_->BsDstarTauNu_gen_pis_eta.push_back(genVectorsMatched.at("pis").Pt()); 
            nBranches_->BsDstarTauNu_gen_pis_phi.push_back(genVectorsMatched.at("pis").Pt()); 
        }
    }

	for (unsigned int it=0; it<trackscandcollection.size(); it++) 
	{
		const PiTrackCandidate& cand = trackscandcollection.at(it); 
		if ((static_cast<int>(it) < numberofDNN) && useDNN_) 
		{
			nBranches_->pfPi_dnn.push_back(cand.dnn); 
			nBranches_->pfPi_dnn_1prong.push_back(cand.dnn_1prong); 
			nBranches_->pfPi_dnn_otherB.push_back(cand.dnn_otherB); 
			nBranches_->pfPi_dnn_pu.push_back(cand.dnn_pu); 
		}
		else 
		{
			nBranches_->pfPi_dnn.push_back(-1); 
			nBranches_->pfPi_dnn_1prong.push_back(-1); 
			nBranches_->pfPi_dnn_otherB.push_back(-1); 
			nBranches_->pfPi_dnn_pu.push_back(-1); 
		}
	}


	/********************************************************************
	 *
	 * Step10: check gen-matching and fill them
	 *
	 ********************************************************************/

	TVector3 genvertex(-9.,-9.,-9.);

	std::vector<const reco::Candidate*> gen_nr_mu;


	if(isMC)
	{
		for( unsigned p=0; p < genParticles_->size(); ++p)
		{
			//      std::cout << "gen: " << (*genParticles_)[p].pdgId() << " " << (*genParticles_)[p].status() << std::endl;

			// Bc daughters loop
			if(TMath::Abs((*genParticles_)[p].pdgId())==511 && (*genParticles_)[p].status()==2)
			{
				// retrieve production vertex
			 	genvertex = getVertex((*genParticles_)[p]);

			 	for(int idd = 0; idd < (int)(*genParticles_)[p].numberOfDaughters(); idd++)
			 	{
				 	Int_t dpid = (*genParticles_)[p].daughter(idd)->pdgId();
			//	  	std::cout << "\t -> " <<  << " " << (*genParticles_)[p].daughter(idd)->status()<< std::endl;
				 	if(TMath::Abs(dpid)==13) gen_nr_mu.push_back((*genParticles_)[p].daughter(idd));
			 	}
		 	}

 		}
	}




	// -9 if there is no Bc found
	nBranches_->BsDstarTauNu_genPV_vx.push_back(genvertex.x()); // TODO: add these variables 
	nBranches_->BsDstarTauNu_genPV_vy.push_back(genvertex.y());
	nBranches_->BsDstarTauNu_genPV_vz.push_back(genvertex.z());
	nBranches_->BsDstarTauNu_ngenmuons.push_back(gen_nr_mu.size());





	nBranches_->BsDstarTauNu_isgen3.push_back(isgen3);
	nBranches_->BsDstarTauNu_isgen3matched.push_back(isgen3matched);
	nBranches_->BsDstarTauNu_nch.push_back(numOfch);
	nBranches_->BsDstarTauNu_nch_after_dnn.push_back(npf_after_dnn);
	nBranches_->BsDstarTauNu_nch_before_dnn.push_back(npf_before_dnn);
	nBranches_->BsDstarTauNu_nch_qr.push_back(npf_qr);
	nBranches_->BsDstarTauNu_ngentau3.push_back(gps.size());
	nBranches_->BsDstarTauNu_ngentau.push_back(vec_gentaudm.size());

    assert(nBranches_->track_pt.size() == numOfch); 

	if(vec_gentaudm.size() >=1)
	{
		nBranches_->BsDstarTauNu_gentaupt.push_back(vec_gentaup4[0].Pt());
		nBranches_->BsDstarTauNu_gentaudm.push_back(vec_gentaudm[0]);
	}
	else
	{
		nBranches_->BsDstarTauNu_gentaupt.push_back(-1);
		nBranches_->BsDstarTauNu_gentaudm.push_back(-1);
	}

	nBranches_->IsBsDstarTauNu.push_back(1.);
	





	// B Candidate Kinematic fit passed

    if (isMC) 
    {
        //edm::ESHandle<ParticleDataTable> particleDataHandle;
        //particleDataHandle = iSetup.getHandle(particleDataToken);

        nBranches_->genstring = myGenInfo->getGeneratedDecay(genParticles_, particleDataHandle); 
    }

	return true;




}


void B0DstarTauNuNtuplizer::printout(const RefCountedKinematicVertex& myVertex)
{
  	std::cout << "Vertex:" << std::endl;
  	if (myVertex->vertexIsValid())
  	{
    	std::cout << "\t Decay vertex: " << myVertex->position() << myVertex->chiSquared() << " " << myVertex->degreesOfFreedom() << std::endl;
  	}
  	else
  	{
	  	std::cout << "\t Decay vertex Not valid\n";
	}
}

void B0DstarTauNuNtuplizer::printout(const RefCountedKinematicParticle& myParticle)
{
  	std::cout << "Particle:" << std::endl;
  	//accessing the reconstructed Bs meson parameters:
  	//SK: uncomment if needed  AlgebraicVector7 bs_par = myParticle->currentState().kinematicParameters().vector();

  	//and their joint covariance matrix:
  	//SK:uncomment if needed  AlgebraicSymMatrix77 bs_er = myParticle->currentState().kinematicParametersError().matrix();
  	std::cout << "\t Momentum at vertex: " << myParticle->currentState().globalMomentum() << std::endl;
  	std::cout << "\t Parameters at vertex: " << myParticle->currentState().kinematicParameters().vector() << std::endl;
}

void B0DstarTauNuNtuplizer::printout(const RefCountedKinematicTree& myTree)
{
  	if (!myTree->isValid())
  	{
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

  	for (unsigned int i = 0; i < bs_children.size(); ++i)
  	{
    	printout(bs_children[i]);
  	}

  	std::cout << "\t ------------------------------------------" << std::endl;

  	//Now navigating down the tree , pointer is moved:
  	bool child = myTree->movePointerToTheFirstChild();

  	if (child)
  	{
    	while (myTree->movePointerToTheNextChild())
    	{
      		RefCountedKinematicParticle aChild = myTree->currentParticle();
      		printout(aChild);
    	}
	}
}
