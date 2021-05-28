#include "../interface/BsDstarTauNuNtuplizer.h"


//===================================================================================================================
BsDstarTauNuNtuplizer::BsDstarTauNuNtuplizer(edm::EDGetTokenT<pat::MuonCollection> muonToken,
    edm::EDGetTokenT<reco::VertexCollection> verticeToken,
    edm::EDGetTokenT<reco::BeamSpot> bsToken,
    edm::EDGetTokenT<pat::PackedCandidateCollection> packedpfcandidatesToken,
    edm::EDGetTokenT<pat::PackedCandidateCollection> losttrackToken,
    edm::EDGetTokenT<edm::TriggerResults> triggertoken,
    edm::EDGetTokenT<pat::TriggerObjectStandAloneCollection> triggerobject,
    edm::EDGetTokenT<reco::GenParticleCollection> genptoken,
    edm::EDGetTokenT<std::vector<reco::GenJet>> genttoken,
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
    , HLTtriggersToken_(triggertoken)
    , triggerObjects_(triggerobject)
    , genParticlesToken_(genptoken)
    , genTauToken_(genttoken)
    , dzThres(runValues["dzcut"])
    , flightSigThres(runValues["fsigcut"])
    , c_vprob(runValues["vprobcut"])
    , c_dnn(runValues["dnncut"])
    , displayMCstats(true)
    , isMC(runFlags["runOnMC"])
    , useDNN_(runFlags["useDNN"])
    , dnnfile_(runStrings["dnnfile"])
{

    std::cout << "UseDNN = " << useDNN_ << std::endl;
    std::cout << "DNN file =" << dnnfile_ << std::endl;
    std::cout << "Confirm (dzcut, fsigcut, vprobcut) = " << dzThres << " " << flightSigThres << " " << c_vprob << " " << c_dnn<< std::endl;

    debug = true; 

    // Empty file 
    std::ofstream outputfile; 
    outputfile.open(genmatchoutputname);
    outputfile.close(); 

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

    data = tensorflow::Tensor(tensorflow::DT_FLOAT, { 1, 50, 8 }); // single batch of dimension 10
    label = tensorflow::Tensor(tensorflow::DT_INT32, { 1,50});
    add_global = tensorflow::Tensor(tensorflow::DT_FLOAT, { 1, 2 });
    isTraining = tensorflow::Tensor(tensorflow::DT_BOOL, tensorflow::TensorShape());
    norm = tensorflow::Tensor(tensorflow::DT_FLOAT, { 1, 50 });

    //  for (size_t i = 0; i < 10; i++) input.matrix<float>()(0, i) = float(i);


  }

}

//===================================================================================================================
BsDstarTauNuNtuplizer::~BsDstarTauNuNtuplizer( void )
{

}


Int_t BsDstarTauNuNtuplizer::decaymode_id(std::string str)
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


TVector3 BsDstarTauNuNtuplizer::getVertex(const reco::GenParticle& part)
{
    return TVector3(part.vx(),part.vy(),part.vz());
}

float BsDstarTauNuNtuplizer::MuonPFIso(pat::Muon muon)
{
    float sumChargedHadronPt = muon.pfIsolationR04().sumChargedHadronPt;
    float sumNeutralHadronEt = muon.pfIsolationR04().sumNeutralHadronEt;
    float sumPhotonEt = muon.pfIsolationR04().sumPhotonEt;
    float sumPUPt = muon.pfIsolationR04().sumPUPt;
    float iso = (sumChargedHadronPt + std::max( 0. ,sumNeutralHadronEt + sumPhotonEt - 0.5 * sumPUPt));// / muon.pt()

    return iso;
}




Float_t BsDstarTauNuNtuplizer::getMaxDoca(std::vector<RefCountedKinematicParticle> &kinParticles)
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



Float_t BsDstarTauNuNtuplizer::getMinDoca(std::vector<RefCountedKinematicParticle> &kinParticles)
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




std::tuple<Float_t, TransientVertex> BsDstarTauNuNtuplizer::vertexProb( const std::vector<reco::TransientTrack>& tracks)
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
        std::cout << "No vertex found ... return" << std::endl;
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
std::pair<bool, Measurement1D> BsDstarTauNuNtuplizer::absoluteImpactParameter(const TrajectoryStateOnSurface& tsos,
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




void BsDstarTauNuNtuplizer::calculateIPvariables(Candidate& cand, 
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

    if(plab.Mag() != 0. && tv3diff.Mag()!=0)
    {
        cand.setAlpha(plab.Dot(tv3diff) / (plab.Mag() * tv3diff.Mag()));
    }
    else 
    {
        cand.setAlpha(-999.); 
    }

    //cand = {lip, lips, pvip, pvips, fl3d, fls3d, alpha};

}


math::PtEtaPhiMLorentzVector BsDstarTauNuNtuplizer::daughter_p4(std::vector< RefCountedKinematicParticle > fitted_children, size_t i)
{
    const auto& state = fitted_children.at(i)->currentState();

    return math::PtEtaPhiMLorentzVector(
        state.globalMomentum().perp(),
        state.globalMomentum().eta(),
        state.globalMomentum().phi(),
        state.mass());
}

bool BsDstarTauNuNtuplizer::checkTriggers(edm::Handle<edm::TriggerResults>& HLTtriggers, const edm::TriggerNames& trigNames, std::vector<std::string>& firedTriggerNames) 
{
    bool isTriggered = false;

    //    std::string finalTriggerFilterObjName="";

    for (unsigned int i = 0, n = HLTtriggers->size(); i < n; ++i) 
    {
        //if(trigNames.triggerName(i).find("HLT_DoubleMu4_JpsiTrk_Displaced_v")!= std::string::npos || trigNames.triggerName(i).find("HLT_Dimuon0_Jpsi3p5_Muon2_v")!= std::string::npos ){
   
    //     nBranches_->HLT_BPH_isFired[trigNames.triggerName(i)] = HLTtriggers->accept(i); // TODO: restore 
        if(trigNames.triggerName(i).find("HLT_Mu8_IP3")!= std::string::npos || 
            trigNames.triggerName(i).find("HLT_Mu8_IP5")!= std::string::npos || 
            trigNames.triggerName(i).find("HLT_Mu8_IP6")!= std::string::npos || 
            trigNames.triggerName(i).find("HLT_Mu8p5_IP3p5")!= std::string::npos || 
            trigNames.triggerName(i).find("HLT_Mu9_IP4")!= std::string::npos || 
            trigNames.triggerName(i).find("HLT_Mu9_IP5")!= std::string::npos || 
            trigNames.triggerName(i).find("HLT_Mu9_IP6")!= std::string::npos || 
            trigNames.triggerName(i).find("HLT_Mu10p5_IP3p5")!= std::string::npos || 
            trigNames.triggerName(i).find("HLT_Mu12_IP6")!= std::string::npos || 
            trigNames.triggerName(i).find("HLT_Mu7_IP4")!= std::string::npos)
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


void BsDstarTauNuNtuplizer::doGenMatching(edm::Event const & event, const std::vector<pat::PackedCandidate>& pfcollection) 
{
    event.getByToken(genParticlesToken_ , genParticles_); 
    // For tau visible pT 
    event.getByToken(genTauToken_, genTaus_);

    Int_t numOfch = static_cast<size_t>(pfcollection.size()); // TODO: remove 

    numGenSigPerEvent = 0; 

    genB0.clear(); 
    genDstar.clear(); 
    genD0.clear(); 
    genTau.clear(); 
    genPis.clear(); 
    genTauPis.clear(); 
    genD0Pis.clear(); 


    for(unsigned p=0; p < genParticles_->size(); ++p)
    {
        std::stringstream genoutput; 
        std::stringstream generror; 
        bool discard = false; 
        Int_t n3prongTaus = 0; 

        // For intermediate storage (while might still get discarded)
        const reco::GenParticle* localDstar, *localD0, *localTau, *localPis; 
        std::vector<const reco::GenParticle*> localTauPis, localD0Pis; 

        const reco::GenParticle& particle = (*genParticles_)[p]; 
        if(TMath::Abs((*genParticles_)[p].pdgId())!=511) continue; // Select the B0 
        if(TMath::Abs((*genParticles_)[p].status())!=2) continue; // TODO: Do we want it to have decayed? yes presumably 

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

            if (TMath::Abs(daughter.pdgId()) == 413) 
            {
                if (displayMCstats) genoutput << "\t\tDstar found as daughter of a B0, with " << nGrandDaughters << " daughters: "; 
                for (int p=0; p<nGrandDaughters; p++) 
                {
                    genoutput << daughter.daughter(p)->pdgId() << " "; 
                } 
                genoutput << std::endl; 
                localDstar = &daughter; 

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

                        if (gdaughter.status() != 2) generror << "WARNING: not decayed (status=2) ! " << std::endl; 

                        for (int n=0; n<nGreatGrandDaughters; n++) 
                        {
                            const reco::GenParticle& ggdaughter = *(static_cast<const reco::GenParticle*>(gdaughter.daughter(n))); 
                            if (TMath::Abs(ggdaughter.pdgId()) == 321) 
                            {
                                // The K , should not happen as K have pdgid of pi 
                                genoutput << "\t\t\t\tK found as daughter of a D0, with " << ggdaughter.numberOfDaughters() << " daughters. " << std::endl; 
                                if (ggdaughter.status() != 1) generror << "WARNING: not final state particle! " << std::endl; 
                                localD0Pis.push_back(&ggdaughter); // Treated the same way as pi in the reco
                            }
                            else if (TMath::Abs(ggdaughter.pdgId()) == 211) 
                            {
                                // The pi 
                                genoutput << "\t\t\t\tpi found as daughter of a D0, with " << ggdaughter.numberOfDaughters() << " daughters. " << std::endl; 
                                if (ggdaughter.status() != 1) generror << "WARNING: not final state particle! " << std::endl; 
                                localD0Pis.push_back(&ggdaughter);
                            }
                            else 
                            {
                                // Additional decay products 
                                generror << "WARNING: found additional daughter of D0, with PDGID " << ggdaughter.pdgId() << " and " << ggdaughter.numberOfDaughters() << " daughters. " << std::endl; 
                                discard = true; 
                            }
                        }
                        if (localD0Pis.size() != 2) discard = true; 

                    }
                    else if (TMath::Abs(gdaughter.pdgId()) == 211) 
                    {
                        // The slow pi  
                        genoutput << "\t\t\tpi found as daughter of a Dstar, with " << gdaughter.numberOfDaughters() << " daughters. " << std::endl; 
                        if (gdaughter.status() != 1) generror << "WARNING: not final state particle! " << std::endl; 
                        localPis = &gdaughter; 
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
                    }
                    else if (TMath::Abs(gdaughter.pdgId()) == 111) 
                    {
                        // A pi0 
                        genoutput << "\t\t\tpi0 found as daughter of a tau, with " << gdaughter.numberOfDaughters() << " daughters. " << std::endl; 
                        // Increment a pi0 counter 
                    }
                    else if (TMath::Abs(gdaughter.pdgId()) == 16) 
                    {
                        // The neutrino 
                        genoutput << "\t\t\tnu_tau found as daughter of a tau, with " << gdaughter.numberOfDaughters() << " daughters. " << std::endl; 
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
            }
            else 
            {
                // Additional decay products 
                generror << "WARNING: found additional daughter of B0, with PDGID " << daughter.pdgId() << " and " << daughter.numberOfDaughters() << " daughters. " << std::endl; 
                discard = true; 
            }
        }

        // If we don't have a single 3-prong tau we discard 
        if (n3prongTaus != 1) discard = true; // TODO: decide if we want one or more 

        genoutput << "N 3 prong taus found: " << n3prongTaus << std::endl; 

        // If the event is valid, print out
        if (not discard) 
        {
            std::cout << genoutput.str(); 
            std::cerr << generror.str(); 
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
            genTauPis.push_back(localTauPis); 
            genD0Pis.push_back(localD0Pis); 

            numGenSigPerEvent++; 
        }
        genoutput.str(std::string()); 

        std::cout << "Number of generated signal in event: " << numGenSigPerEvent << std::endl; //TODO: remove 
        nBranches_->numGeneratedSignal = numGenSigPerEvent; 


        // calculate visible pt ...

        TLorentzVector genvis;
        std::vector<TLorentzVector> gp;
        //Bool_t matched = false;
        Int_t nprong = 0;
        TLorentzVector pdau; // Declaring here to optimize memory allocation 

        for(int idd = 0; idd < (int)(*genParticles_)[p].numberOfDaughters(); idd++)
        {
            pdau = TLorentzVector(); // Clearing the content of the vector 

            pdau.SetPtEtaPhiM((*genParticles_)[p].daughter(idd)->pt(),
                (*genParticles_)[p].daughter(idd)->eta(),
                (*genParticles_)[p].daughter(idd)->phi(),
                (*genParticles_)[p].daughter(idd)->mass());

            std::cout << "\t\t -> "; 
            pdau.Print(); 
            std::cout << std::endl; 

            genvis += pdau; 

            //bool matched = false; 

            if(TMath::Abs((*genParticles_)[p].daughter(idd)->pdgId())==211)
            {
                nprong += 1;
               // check matching to reco PF objects
                Float_t min_dr = 999;

                for(int kkk = 0; kkk < numOfch; kkk ++)
                {   
                    // Put the track quantities stuff here

                    pat::PackedCandidate _pf = pfcollection[kkk];

                    if(_pf.pdgId()!=(*genParticles_)[p].daughter(idd)->pdgId()) continue;

                    Float_t _dR = reco::deltaR(pdau.Eta(), pdau.Phi(), _pf.eta(), _pf.phi());

                    if(_dR < min_dr && _dR < 0.015 && _pf.pt()/pdau.Pt() < 1.15 && _pf.pt()/pdau.Pt() > 0.85)
                    {
                       //       if(_dR < min_dr && _dR < 0.1){
                        min_dr = _dR; 
                        //matched = true; 
                        std::cout << "Gen matched pion! " << std::endl; 
                    }

                   
                }

                gp.push_back(pdau);
            //    }
            }
        }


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





        if(gp.size()==2)
        {
            std::cout << "\t -----> This has been registered with mother = " << (*genParticles_)[p].mother(0)->pdgId() << std::endl;
            //gps.push_back(gp);
            //ppdgId.push_back((*genParticles_)[p].mother(0)->pdgId());
            //vec_gentau3pp4.push_back(genvis);

            //  if(TMath::Abs((*genParticles_)[p].mother(0)->pdgId())==541){
            //isgen3matched = matched;

        //  }
        //      }else{

        //      }
        }
    }

}


std::vector<D0Candidate> BsDstarTauNuNtuplizer::reconstructD0Candidate(edm::Event const & event, const std::vector<pat::PackedCandidate>& pfcollection, const std::vector<reco::TransientTrack>& tracks, const AnalyticalImpactPointExtrapolator& extrapolator) 
{
    // Constructing the D0 candidate


    //  std::cout << "Starts to build D* meson out of " << numCand << " pion candidates" << std::endl;
    Int_t numCand = static_cast<size_t>(pfcollection.size()); 

    std::vector<D0Candidate> myCands; 

    // Unpacking the gen particles
    TLorentzVector genKP4, genPiP4; 
    int validGenP4 = 0; 
    if (genD0Pis.size() > 0) 
    {
        assert(genD0Pis.at(0).size() == 2); 
        for (size_t m=0; m<genD0Pis.at(0).size(); m++) 
        {
            const reco::GenParticle* genparticle = genD0Pis.at(0).at(m); 
            if (TMath::Abs(genparticle->pdgId()) == 321) 
            {
                genKP4.SetPtEtaPhiM(genparticle->pt(), genparticle->eta(), genparticle->phi(), genparticle->mass()); 
                validGenP4+=1; 
            }
            else if (TMath::Abs(genparticle->pdgId()) == 211) 
            {
                genPiP4.SetPtEtaPhiM(genparticle->pt(), genparticle->eta(), genparticle->phi(), genparticle->mass()); 
                validGenP4 +=10; 
            }
            else 
            {
                std::cerr << "ERROR: Additional decay product of D0 with PDGID: " << genparticle->pdgId() << " remaining after filtering. " << std::endl; 
                validGenP4 = -9999; 
            }
        }
        assert(validGenP4 == 11); 
    }

    std:vector<std::pair<double, bool> > matchtable; 

    for(int iii = 0; iii < numCand; iii ++)
    {
        pat::PackedCandidate pf1 = pfcollection[iii];
    //    const reco::Track pf1_track = pf1.pseudoTrack();

        for(int jjj = iii+1; jjj < numCand; jjj ++)
        {
            pat::PackedCandidate pf2 = pfcollection[jjj];
      //      const reco::Track pf2_track = pf2.pseudoTrack();

            nBranches_->D0cutflow->Increment("Initial", 2); 

            Int_t charge = pf1.charge() + pf2.charge();

            if(TMath::Abs(charge)!=0) continue;

            nBranches_->D0cutflow->Increment("Charge matching", 2); 

      //      bool massflag = false;

            for(int kp=0; kp<2; kp++)
            {
                D0Candidate D0cand;
                bool genmatched = false; 

                TLorentzVector tlv_kaon;
                TLorentzVector tlv_pion;

                std::vector<RefCountedKinematicParticle> D0Particles;

                if(kp==0)
                {
                    D0Particles.push_back(pFactory.particle(tracks[iii], kaon_mass, chi, ndf, kaon_sigma)); 
                    D0Particles.push_back(pFactory.particle(tracks[jjj], pion_mass, chi, ndf, pion_sigma));

                    tlv_kaon.SetPtEtaPhiM(pf1.pt(), pf1.eta(), pf1.phi(), mass_kaon);
                    tlv_pion.SetPtEtaPhiM(pf2.pt(), pf2.eta(), pf2.phi(), mass_pion);

                }
                else
                {
                    D0Particles.push_back(pFactory.particle(tracks[jjj], kaon_mass, chi, ndf, kaon_sigma));
                    D0Particles.push_back(pFactory.particle(tracks[iii], pion_mass, chi, ndf, pion_sigma));

                    tlv_pion.SetPtEtaPhiM(pf1.pt(), pf1.eta(), pf1.phi(), mass_pion);
                    tlv_kaon.SetPtEtaPhiM(pf2.pt(), pf2.eta(), pf2.phi(), mass_kaon);
                }

                D0cand.vector = tlv_kaon + tlv_pion;
                //  Float_t D0_mass = D0_part->currentState().mass();
                Float_t D0_mass = D0cand.vector.M();
               //   std::cout << "D0 mass = "<< D0_mass << std::endl;
                if(!(D0_mass < (mass_D0 + 0.04) && D0_mass > (mass_D0 - 0.04))) continue;

                nBranches_->D0cutflow->Increment("D0 mass window"); 


                //reconstructing a J/Psi decay
                RefCountedKinematicTree D0Tree = kpvFitter.fit(D0Particles);

                if(D0Tree->isEmpty() || !D0Tree->isValid() || !D0Tree->isConsistent()) continue;

                nBranches_->D0cutflow->Increment("D0 kinematic fit"); 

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

                nBranches_->D0cutflow->Increment("D0 kinematic fit w. mass constraint"); 

                D0cand.vertex = D0Tree->currentDecayVertex();
                if(!D0cand.vertex->vertexIsValid()) continue;

                nBranches_->D0cutflow->Increment("D0 valid vertex "); 

                if(TMath::Prob(D0cand.vertex->chiSquared(), D0cand.vertex->degreesOfFreedom()) <= 0.1) continue;

                nBranches_->D0cutflow->Increment("D0 verteex probability"); 

                
                D0cand.calculateIPvariables(extrapolator, muonVertex); //calculateIPvariables(D0cand, extrapolator, muonVertex); 

                //    if(Taucand.fls3d < 3) continue;

                // 6.1.2020 commented out
                if(D0cand.fls3d < 2) continue;

                nBranches_->D0cutflow->Increment("D0 flight significance"); 

                D0cand.pt = D0cand.particle->currentState().globalMomentum().perp();



                //  std::vector< RefCountedKinematicParticle > children = D0Tree->finalStateParticles();
                //
                //  math::PtEtaPhiMLorentzVector part1 = daughter_p4(children, 0);
                //  math::PtEtaPhiMLorentzVector part2 = daughter_p4(children, 1);
                //
                //  math::PtEtaPhiMLorentzVector tlv_D0 = part1 + part2;



                //if(myCand.pt < D0cand.pt)   // TODO: save all candidates 
                //{
                    D0cand.kidx = (kp==0 ? iii : jjj);
                    D0cand.pidx = (kp==0 ? jjj : iii);
                    //      D0_vprob_highest = TMath::Prob(D0_vertex->chiSquared(), D0_vertex->degreesOfFreedom());
                    D0cand.qk = (kp==0 ? pf1.charge() : pf2.charge());
                    D0cand.qp = (kp==0 ? pf2.charge() : pf1.charge());

                    if (validGenP4 && (tlv_kaon.DeltaR(genKP4) < fGenMatchDrThres) && (tlv_pion.DeltaR(genPiP4) < fGenMatchDrThres) && (tlv_pion.Pt()/genPiP4.Pt() < 1.15) && (tlv_pion.Pt()/genPiP4.Pt() > 0.85)) genmatched = true; 

                    if (isMC) matchtable.push_back(std::pair<double, bool>(D0cand.pt, genmatched)); 

                    if (genmatched or !isMC) myCands.push_back(D0cand); 
                //}

                delete D0_constraint; 


            }

            //for (auto pion : genD0Pis.at(0)) 
            //{
               // Double_t dr = reco::deltaR(pf2.eta(), pf2.phi(), pion->eta(), pion->phi()); 
            //}
        }
    }

    if (isMC) 
    {
  	  // Sort the table according to pT 
	    sort(matchtable.rbegin(), matchtable.rend()); // works 
	    for (unsigned int i=0; i<matchtable.size(); i++) 
	    {
	        //std::cout << "Candidate pT: " << matchtable.at(i).first << " genmmatched: " << matchtable.at(i).second << std::endl; 
	        if (matchtable.at(i).second) nBranches_->D0GenmatchedPtRank = i;
	        if (matchtable.at(i).second) std::cout << "Pt idx of genmatched: " << i << std::endl; 
	    }
	}
    
    return myCands; 
}


DstarCandidate BsDstarTauNuNtuplizer::reconstructDstarCandidate(const std::vector<pat::PackedCandidate>& pfcandidates, const std::vector<reco::TransientTrack>& tracks, const std::vector<D0Candidate>& D0cands, const AnalyticalImpactPointExtrapolator& extrapolator) 
{
    DstarCandidate myCand; 


    Int_t numCand = static_cast<size_t>(pfcandidates.size()); 


    // Unpacking the gen particles
    TLorentzVector genPisP4; 
    int validGenP4 = 0; 
    if (genPis.size() > 0) 
    {
        const reco::GenParticle* genparticle = genPis.at(0); 
        assert(genparticle != nullptr); 
        if (TMath::Abs(genparticle->pdgId()) == 211) 
        {
            genPisP4.SetPtEtaPhiM(genparticle->pt(), genparticle->eta(), genparticle->phi(), genparticle->mass()); 
            validGenP4 +=10; 
        }
        else 
        {
            std::cerr << "ERROR: Additional decay product of D0 with PDGID: " << genparticle->pdgId() << " remaining after filtering. " << std::endl; 
            validGenP4 = -9999; 
        }
        assert(validGenP4 == 10); 
    }

    std:vector<std::pair<double, bool> > matchtable; 

    for (auto D0cand : D0cands) 
    { 
        for(int kkk = 0; kkk <numCand; kkk ++)
        {
            nBranches_->Dstarcutflow->Increment("Initial"); 

            if(kkk==D0cand.kidx || kkk == D0cand.pidx) continue;    

            nBranches_->Dstarcutflow->Increment("No overlap with D0"); 

            pat::PackedCandidate pf = pfcandidates[kkk];    

            nBranches_->Dstarcutflow->Increment("Dstar charge"); 

            if(pf.charge()!=D0cand.qp) continue;    

            DstarCandidate Dstarcand;  

            bool genmatched = false;  

            std::vector<RefCountedKinematicParticle> DstarParticles;    

        //    DstarParticles.push_back(pFactory.particle(tracks[kidx], kaon_mass, chi, ndf, kaon_sigma));
        //    DstarParticles.push_back(pFactory.particle(tracks[pidx], pion_mass, chi, ndf, pion_sigma));
            DstarParticles.push_back(pFactory.particle(tracks[kkk], pion_mass, chi, ndf, pion_sigma));
            DstarParticles.push_back(D0cand.particle);  
    

        //    TLorentzVector tlv_D0;
            TLorentzVector tlv_spion;
        //    tlv_D0.SetPtEtaPhiM(Dstarcand.D0.particle->currentState().globalMomentum().perp(),
        //          Dstarcand.D0.particle->currentState().globalMomentum().eta(),
        //          Dstarcand.D0.particle->currentState().globalMomentum().phi(),
        //          Dstarcand.D0.particle->currentState().mass());    
    

            tlv_spion.SetPtEtaPhiM(pf.pt(), pf.eta(), pf.phi(), pion_mass);
        //    TLorentzVector tlv_Ds = tlv_D0 + tlv_spion;
            Dstarcand.vector = D0cand.vector + tlv_spion;
            Float_t Ds_mass = Dstarcand.mass();     

        //    Float_t Dsmass = Ds_part->currentState().mass();
        //    std::cout << "Ds mass = " << Ds_mass << std::endl;
            if(!(Ds_mass < (mass_Dstar + 0.03) && Ds_mass > (mass_Dstar - 0.03))) continue; 

            nBranches_->Dstarcutflow->Increment("Dstar mass window"); 

            //reconstructing a J/Psi decay
            RefCountedKinematicTree DsTree = kpvFitter.fit(DstarParticles); 

            if(DsTree->isEmpty() || !DsTree->isValid() || !DsTree->isConsistent()) continue;    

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
            if(!Dstarcand.particle->currentState().isValid()) continue; 

            nBranches_->Dstarcutflow->Increment("Dstar kinematic fit w. mass constraint"); 

            Dstarcand.vertex = DsTree->currentDecayVertex();
            if(!Dstarcand.vertex->vertexIsValid()) continue;    

            nBranches_->Dstarcutflow->Increment("Dstar valid vertex "); 

            if(TMath::Prob(Dstarcand.vertex->chiSquared(), Dstarcand.vertex->degreesOfFreedom()) <= 0.1) continue;  

            nBranches_->Dstarcutflow->Increment("Dstar vertex probability"); 

            Dstarcand.calculateIPvariables(extrapolator, muonVertex); //calculateIPvariables(Dstarcand, extrapolator, muonVertex);    

            //    if(Taucand.fls3d < 3) continue;   

            // 6.1.2020 commented out
            if(Dstarcand.fls3d < 2) continue;   

            nBranches_->Dstarcutflow->Increment("Dstar flight significance"); 

            Dstarcand.pt = Dstarcand.particle->currentState().globalMomentum().perp();  
    

            //    std::vector< RefCountedKinematicParticle > children = DsTree->finalStateParticles();  

            //    std::cout << "# of sizes for Dstar (should be 2) = " << children.size() << std::endl; 

            //    math::PtEtaPhiMLorentzVector part1 = daughter_p4(children, 0);
            //math::PtEtaPhiMLorentzVector part2 = daughter_p4(children, 1);    

            //    math::PtEtaPhiMLorentzVector tlv_Ds = part1 + part2;  

            if (validGenP4 && (tlv_spion.DeltaR(genPisP4) < fGenMatchDrThres)) genmatched = true; 

            if (isMC) matchtable.push_back(std::pair<double, bool>(Dstarcand.pt, genmatched)); 

            if(isMC) // myCand.pt < Dstarcand.pt // TODO: see what to do in case of signal 
            {
                if (genmatched) 
                {
            //      Ds_vprob_highest = TMath::Prob(Ds_vertex->chiSquared(), Ds_vertex->degreesOfFreedom());
                //sidx = kkk;
                    Dstarcand.qsp = pf.charge(); 
                    Dstarcand.D0 = D0cand;  

                    myCand = Dstarcand; 
                }
            }
            else 
            {   // Select the one with highest pT 
                if (myCand.pt < Dstarcand.pt) 
                {
                    Dstarcand.qsp = pf.charge(); 
                    Dstarcand.D0 = D0cand;  

                    myCand = Dstarcand; 
                }

            }
        }

    }

    if (isMC) 
    {
    	// Sort the table according to pT 
	    sort(matchtable.rbegin(), matchtable.rend()); // works 
	    for (unsigned int i=0; i<matchtable.size(); i++) 
	    {
	        std::cout << "Candidate pT: " << matchtable.at(i).first << std::endl; 
	        if (matchtable.at(i).second == true) nBranches_->DstarGenmatchedPtRank = i;
	    }
	}

    return myCand; // TODO: maybe also put out a vector here to avoid problems 
}

void BsDstarTauNuNtuplizer::filterPFcandidatesDNN(std::vector<pat::PackedCandidate>& pfcollection, std::vector<reco::TransientTrack>& mytracks, std::vector<Float_t> mydnn) 
{
    std::vector<pfcand> pfcands;

    //      std::vector<pat::PackedCandidate> pfmuon;


    Int_t count_dnn = 0;
    Int_t count_dnn_muon = 0;

    for( size_t ii = 0; ii < packedpfcandidates_->size(); ++ii )
    {
        pat::PackedCandidate pf = (*packedpfcandidates_)[ii];

  // first for the muon ...

  //    if(TMath::Abs(pf.pdgId())==13){
  //      std::cout << pf.pt() << " " << pf.eta() << " " << pf.phi() << " " <<  TMath::Abs(pf.charge()) << " " <<  TMath::Abs(pf.pdgId()) << " " <<  pf.pt() << " " <<  pf.isGlobalMuon() << " " <<  pf.hasTrackDetails() << std::endl;
  //    }

        if(TMath::Abs(pf.eta()) < 2.4 &&
            TMath::Abs(pf.charge())==1 &&
           //      TMath::Abs(pf.pdgId())==13 &&
            pf.pt() > 7. &&
            pf.isGlobalMuon() > 0.5 &&
            pf.hasTrackDetails() > 0.5)
        {
            //    std::cout << "CHECK1: " <<count_dnn<< std::endl;

            if(count_dnn < 50)
            {
                data.tensor<float, 3>()(0, count_dnn, 0) = pf.eta();
                data.tensor<float, 3>()(0, count_dnn, 1) = pf.phi();
                data.tensor<float, 3>()(0, count_dnn, 2) = TMath::Log(pf.pt());
                data.tensor<float, 3>()(0, count_dnn, 3) = TMath::Log(pf.energy());
                data.tensor<float, 3>()(0, count_dnn, 4) = pf.charge();
                data.tensor<float, 3>()(0, count_dnn, 5) = TMath::Abs(muonVertex.position().z() - pf.pseudoTrack().vz());
                data.tensor<float, 3>()(0, count_dnn, 6) = TMath::Sqrt( TMath::Power((muonVertex.position().x() - pf.pseudoTrack().vx()), 2) + TMath::Power((muonVertex.position().y() - pf.pseudoTrack().vy()), 2));
                data.tensor<float, 3>()(0, count_dnn, 7) = pf.isGlobalMuon();

                label.matrix<int>()(0, count_dnn) = 0;
                norm.matrix<float>()(0, count_dnn) = float(1);

                count_dnn_muon++;
                count_dnn++;
            }
        }


        if(!pf.hasTrackDetails()) continue;
        Float_t precut_dz = pf.vz() - muonVertex.position().z();
        if(TMath::Abs(precut_dz) > dzThres) continue;

        npf_qr++;


        if(pf.pt() < 0.5) continue;

           // use the PF candidates that come from muonVertex
           //      if(pf.vertexRef()->z()!=muonVertex.position().z()) continue;

           //      Float_t precut_dz = pf.vertexRef()->z() - muonVertex.position().z();

        Bool_t hpflag = pf.trackHighPurity();
        if(!hpflag) continue;
        if(pf.pseudoTrack().hitPattern().numberOfValidPixelHits() < 0) continue;
        if(pf.pseudoTrack().hitPattern().numberOfValidHits() < 3) continue;
        if(pf.pseudoTrack().normalizedChi2() > 100) continue;

        if(TMath::Abs(pf.pdgId())!=211) continue;
        if(TMath::Abs(pf.eta()) > 2.5) continue;

  //    pfcollection.push_back(pf);
  //    reco::TransientTrack  tt_track = (*builder).build(pf.pseudoTrack());
  //    mytracks.push_back(tt_track);

        npf_before_dnn++;

        pfcand _cand_ = {(Int_t)ii, (Float_t) abs(precut_dz)};

  //    std::cout << cands.size() << std::endl;
        pfcands.push_back(_cand_);
    }

    //sorting by distance to the vertex
    sort(pfcands.begin(), pfcands.end());

    // filling information in for evaluation

    //      for(int imu = 0; imu < (int)muoncollection.size() && imu<50; imu++){
    //  const pat::Muon mu = muoncollection[imu];
    //
    //
    //      }

    for(size_t ic = 0; ic < pfcands.size(); ic++)
    {
        Int_t idx = pfcands[ic].cand_idx;

        pat::PackedCandidate pf = (*packedpfcandidates_)[idx];

  //    std::cout << "CHECK2: " <<count_dnn<< " " << pfcands[ic].cand_absdz <<std::endl;

        if(count_dnn < 50)
        {
           data.tensor<float, 3>()(0, count_dnn, 0) = pf.eta();
           data.tensor<float, 3>()(0, count_dnn, 1) = pf.phi();
           data.tensor<float, 3>()(0, count_dnn, 2) = TMath::Log(pf.pt());
           data.tensor<float, 3>()(0, count_dnn, 3) = TMath::Log(pf.energy());
           data.tensor<float, 3>()(0, count_dnn, 4) = pf.charge();
           data.tensor<float, 3>()(0, count_dnn, 5) = TMath::Abs(muonVertex.position().z() - pf.pseudoTrack().vz());
           data.tensor<float, 3>()(0, count_dnn, 6) = TMath::Sqrt( TMath::Power((muonVertex.position().x() - pf.pseudoTrack().vx()), 2) + TMath::Power((muonVertex.position().y() - pf.pseudoTrack().vy()), 2));
           data.tensor<float, 3>()(0, count_dnn, 7) = pf.isGlobalMuon();

           label.matrix<int>()(0, count_dnn) = 0;
           norm.matrix<float>()(0, count_dnn) = float(1);
           count_dnn++;

           pfcollection.push_back(pf);
           reco::TransientTrack  tt_track = (*builder).build(pf.pseudoTrack());
           mytracks.push_back(tt_track);

        }


    }


    for(int ic=count_dnn; ic<50; ic++)
    {
  //    std::cout << "CHECK3: " <<ic<< std::endl;
        data.tensor<float, 3>()(0, ic, 0) = 0;
        data.tensor<float, 3>()(0, ic, 1) = 0;
        data.tensor<float, 3>()(0, ic, 2) = 0;
        data.tensor<float, 3>()(0, ic, 3) = 0;
        data.tensor<float, 3>()(0, ic, 4) = 0;
        data.tensor<float, 3>()(0, ic, 5) = 0;
        data.tensor<float, 3>()(0, ic, 6) = 0;
        data.tensor<float, 3>()(0, ic, 7) = 0;

        label.matrix<int>()(0, ic) = 0;
        norm.matrix<float>()(0, ic) = float(1);

    }


    add_global.matrix<float>()(0, 0) = float(count_dnn_muon); // Number of muons around 0.5 cm from PV
    add_global.matrix<float>()(0, 1) = float(count_dnn/100); //Number of charged pf candidates around 0.5 cm from PV
    isTraining.scalar<bool>()() = false; //Number of charged pf candidates around 0.5 cm from PV


    std::vector<tensorflow::Tensor> outputs;
    tensorflow::run(session, {{ "Placeholder:0", data },  { "Placeholder_1:0", label }, { "Placeholder_2:0", add_global } , {"Placeholder_3:0", isTraining}, {"Placeholder_4:0", norm}}, { "Reshape_13:0" }, &outputs);

    auto finalOutputTensor = outputs[0].tensor<float, 3>();

//      std::cout << "bg:" << finalOutputTensor(0, 0, 0) << std::endl;
//      std::cout << "count_muon, count_dnn = " << count_dnn_muon << " " << count_dnn << std::endl;

    for(int ic=count_dnn_muon; ic<count_dnn; ic++)
    {
  //    std::cout << "pf dnn = " << ic << " " << finalOutputTensor(0, ic, 0) << " " << finalOutputTensor(0, ic, 1) << std::endl;
        mydnn.push_back(finalOutputTensor(0, ic, 1));
    }






    /////////////////////////////////
    /////////////////////////////////


    //      std::vector<Int_t> dnnidx;
    //      std::vector<Float_t> dnnval;
    //
    //      if(pfcollection_pre.size()>=1){
    //  dnnidx = DNNidx[std::make_tuple((Int_t)event.id().event(), (Float_t)pfcollection_pre[0].pt(), (Float_t)pfcollection_pre[0].eta(), (Float_t)pfcollection_pre[0].phi())];
    //  dnnval = DNNval[std::make_tuple((Int_t)event.id().event(), (Float_t)pfcollection_pre[0].pt(), (Float_t)pfcollection_pre[0].eta(), (Float_t)pfcollection_pre[0].phi())];
    //  std::cout << "check:" << (Int_t)event.id().event() << " " << (Float_t)pfcollection_pre[0].pt() << " " <<  (Float_t)pfcollection_pre[0].eta() << " " << (Float_t)pfcollection_pre[0].phi() << " " << dnnidx.size() << " " << dnnval.size() << std::endl;
    //      }
    //
    //      for(unsigned int idx=0; idx < dnnidx.size(); idx++){
    //  Int_t dnn_idx = dnnidx[idx];
    //  Float_t dnn_val = dnnval[idx];
    //  //  if(iii==-1) continue;
    //
    //  std::cout << dnn_idx << " " << dnn_val << std::endl;
    //  //  std::cout << iii << " " << std::endl;
    //
    //  const pat::PackedCandidate prefilter_pf = (*packedpfcandidates_)[dnn_idx];
    //  //  if(prefilter_pf.pt() < 0.5) continue;
    //  //  if(!prefilter_pf.hasTrackDetails()) continue;
    //
    //  //  std::cout << "\t found list but removed due to no track details ..." << iii << " " << prefilter_pf.hasTrack Details()<< std::endl;
    //
    //
    //  Float_t precut_dz = prefilter_pf.vz() - muonVertex.position().z();
    //  if(TMath::Abs(precut_dz) > dzThres) continue;
    //
    //  Bool_t hpflag = prefilter_pf.trackHighPurity();
    //  if(!hpflag) continue;
    //
    //  //  if(prefilter_pf.pseudoTrack().hitPattern().numberOfValidHits() < 3) continue;
    //  //  if(prefilter_pf.pseudoTrack().normalizedChi2() > 100) continue;
    //
    //  //  if(TMath::Abs(pf.pdgId())!=211) continue;
    //
    //  if(TMath::Abs(prefilter_pf.eta()) > 2.3) continue;
    //
    //  //  pfcollection.push_back(prefilter_pf);
    //  reco::TransientTrack  tt_track = (*builder).build(prefilter_pf.pseudoTrack());
    //  mytracks.push_back(tt_track);
    //  mydnn.push_back(dnn_val);
    //
    //      }

    /////////////////////////////////
    /////////////////////////////////

    //return pfcollection; 
    return; 

}

bool BsDstarTauNuNtuplizer::genMatchPi(const pat::PackedCandidate& pf, const TLorentzVector& genParticleP4) 
{
    Double_t dR = reco::deltaR(genParticleP4.Eta(), genParticleP4.Phi(), pf.eta(), pf.phi());
    return ((dR < fGenMatchDrThres) && (pf.pt()/genParticleP4.Pt() < 1.15) && (pf.pt()/genParticleP4.Pt() > 0.85)); 
}


std::vector<taucand> BsDstarTauNuNtuplizer::reconstructTauCandidate(edm::Event const & event, const std::vector<pat::PackedCandidate>& pfcollection, const std::vector<reco::TransientTrack>& mytracks, const DstarCandidate& DstarCand, const std::vector<Float_t>& mydnn, const AnalyticalImpactPointExtrapolator& extrapolator) 
{
    gps.clear(); 

    //Int_t npf_before_dnn = 0;

    Int_t kidx = DstarCand.D0.kidx; // TODO: fix this 
    Int_t pidx = DstarCand.D0.pidx; 
    Int_t sidx = DstarCand.spidx; 

    // Common code for DNN and not 

    // retrieve gen. information
    //Int_t numCand = (size_t)pfcollection_pre.size();
    Int_t numOfch = static_cast<size_t>(pfcollection.size()); 


    //std::vector<std::vector<TLorentzVector>> gps;
    std::vector<Int_t> ppdgId;
    std::vector<Int_t> vec_gentaudm;
    std::vector<Int_t> vec_ppdgId;
    std::vector<TLorentzVector> vec_gentaup4;
    std::vector<TLorentzVector> vec_gentau3pp4; 

    if(isMC)
    {
        event.getByToken(genParticlesToken_ , genParticles_);
        event.getByToken(genTauToken_, genTaus_);

        TLorentzVector pi1, pi2, pi3; 
        bool pi1set=0, pi2set=0, pi3set=0; 
        int validGenP4 = 0; 
        if (genTauPis.size() > 0) 
        {
            assert(genTauPis.at(0).size() == 3); 
            for (size_t m=0; m<genTauPis.at(0).size(); m++) 
            {
                const reco::GenParticle* genparticle = genTauPis.at(0).at(m); 
                if (TMath::Abs(genparticle->pdgId()) == 211) 
                {
                    if (!pi1set) 
                    {
                        pi1.SetPtEtaPhiM(genparticle->pt(), genparticle->eta(), genparticle->phi(), genparticle->mass()); 
                        pi1set = true; 
                        validGenP4+=1; 
                    }
                    else if (!pi2set) 
                    {
                        pi2.SetPtEtaPhiM(genparticle->pt(), genparticle->eta(), genparticle->phi(), genparticle->mass()); 
                        pi2set = true; 
                        validGenP4+=10; 
                    }
                    else if (!pi3set) 
                    {
                        pi3.SetPtEtaPhiM(genparticle->pt(), genparticle->eta(), genparticle->phi(), genparticle->mass()); 
                        pi3set = true; 
                        validGenP4+=100; 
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
            assert(validGenP4 == 111); 
        }

        TLorentzVector genvis = pi1 + pi2 + pi3;
        Float_t lastDR1 = 9999., lastDR2 = 9999., lastDR3 = 9999.; 
        bool matched1 = false, matched2 = false, matched3 = false; 
        Int_t nMatched1 = 0, nMatched2 = 0, nMatched3 = 0; 

        for (size_t i=0; i<pfcollection.size(); i++) 
        {
            pat::PackedCandidate pf = pfcollection[i]; 

            Float_t dR1 = reco::deltaR(pi1.Eta(), pi1.Phi(), pf.eta(), pf.phi());
            Float_t dR2 = reco::deltaR(pi1.Eta(), pi2.Phi(), pf.eta(), pf.phi());
            Float_t dR3 = reco::deltaR(pi3.Eta(), pi3.Phi(), pf.eta(), pf.phi());

            if (genMatchPi(pf, pi1)) 
            {
                matched1 = true; 
                nMatched1++; 
                if (dR1 < lastDR1) 
                {
                    lastDR1 = dR1; 
                }
            }

            if (genMatchPi(pf, pi2)) 
            {
                matched2 = true; 
                nMatched2++; 
                if (dR2 < lastDR2) 
                {
                    lastDR2 = dR2; 
                }
            }
            if (genMatchPi(pf, pi3)) 
            {
                matched3 = true; 
                nMatched3++; 
                if (dR3 < lastDR3) 
                {
                    lastDR3 = dR3; 
                }
            }

            if (matched1 || matched2 || matched3) 
            {
                RefCountedKinematicVertex DstarVertex = DstarCand.vertex; 
                reco::TransientTrack  _track = (*builder).build(pf.pseudoTrack());
                TrajectoryStateOnSurface _tsos_pf = extrapolator.extrapolate(_track.impactPointState(), DstarVertex->position()); 
                std::pair<bool, Measurement1D> _cur3DIP_pf = helper::signedImpactParameter3D(_tsos_pf, DstarVertex, muonVertex);
                //VertexDistance3D distanceComputer;
                std::pair<bool, Measurement1D> ip2D = helper::signedTransverseImpactParameter(_tsos_pf, DstarVertex, muonVertex);                             
                Float_t dRDstarPiTrack = reco::deltaR(DstarCand.vector.Eta(), DstarCand.vector.Phi(), pf.eta(), pf.phi());                  

                Bool_t isAssociate = static_cast<bool>(pf.vertexRef()->z()==muonVertex.position().z());
                Float_t deltaZtoPV = pf.vz() - muonVertex.position().z();

                nBranches_->track_genmatched_doca.push_back(_cur3DIP_pf.second.value()); 
                nBranches_->track_genmatched_docaerror.push_back(_cur3DIP_pf.second.error()); 
                nBranches_->track_genmatched_docasigma.push_back(_cur3DIP_pf.second.significance()); 
                nBranches_->track_genmatched_tracks_dR_Dstar.push_back(dRDstarPiTrack); 
                nBranches_->track_genmatched_doca2D.push_back(ip2D.second.value()); 
                nBranches_->track_genmatched_doca2Derror.push_back(ip2D.second.error()); 
                nBranches_->track_genmatched_docasigma.push_back(ip2D.second.significance()); 
                nBranches_->track_genmatched_eta.push_back(pf.eta()); 
                nBranches_->track_genmatched_pt.push_back(pf.pt()); 
                nBranches_->track_genmatched_phi.push_back(pf.phi()); 
                nBranches_->track_genmatched_isAssociatedToPV.push_back(isAssociate); 
                nBranches_->track_genmatched_dzToPV.push_back(deltaZtoPV); 
            }


        }


        for( unsigned p=0; p < genParticles_->size(); ++p)
        {
            if(TMath::Abs((*genParticles_)[p].pdgId())!=15) continue; // Start here
            if(TMath::Abs((*genParticles_)[p].status())!=2) continue;

            std::cout << "\t Tau found with # of daughters = " << (*genParticles_)[p].numberOfDaughters() << " with mother = " << (*genParticles_)[p].mother(0)->pdgId() << std::endl;


            // calculate visible pt ...

            std::vector<TLorentzVector> gp;
            Bool_t matched = false;
            Int_t nprong = 0;

            for(int idd = 0; idd < (int)(*genParticles_)[p].numberOfDaughters(); idd++)
            {
                std::cout << "\t\t -> " << (*genParticles_)[p].daughter(idd)->pdgId() << " (pT, eta, phi) = "
                    << (*genParticles_)[p].daughter(idd)->pt() << " "
                    << (*genParticles_)[p].daughter(idd)->eta() << " "
                    << (*genParticles_)[p].daughter(idd)->phi() << std::endl;


                if(TMath::Abs((*genParticles_)[p].daughter(idd)->pdgId())==12 ||
                    TMath::Abs((*genParticles_)[p].daughter(idd)->pdgId())==14 ||
                    TMath::Abs((*genParticles_)[p].daughter(idd)->pdgId())==16) continue;


                TLorentzVector _genvis_;
                _genvis_.SetPtEtaPhiM((*genParticles_)[p].daughter(idd)->pt(),
                    (*genParticles_)[p].daughter(idd)->eta(),
                    (*genParticles_)[p].daughter(idd)->phi(),
                    (*genParticles_)[p].daughter(idd)->mass());

                genvis += _genvis_; // TODO: find replacement for this 

                //bool matched = false; 

                if(TMath::Abs((*genParticles_)[p].daughter(idd)->pdgId())==211)
                {
                    nprong += 1;
                   // check matching to reco PF objects
                    Float_t min_dr = 999;

                    for(int kkk = 0; kkk < numOfch; kkk ++)
                    {   
                        // Put the track quantities stuff here

                        pat::PackedCandidate _pf = pfcollection[kkk];

                        if(_pf.pdgId()!=(*genParticles_)[p].daughter(idd)->pdgId()) continue;

                        Float_t _dR = reco::deltaR(_genvis_.Eta(), _genvis_.Phi(), _pf.eta(), _pf.phi());

                        if(_dR < min_dr && _dR < 0.015 && _pf.pt()/_genvis_.Pt() < 1.15 && _pf.pt()/_genvis_.Pt() > 0.85)
                        {
                           //       if(_dR < min_dr && _dR < 0.1){
                            min_dr = _dR; 
                            matched = true; 
                            std::cout << "Gen matched pion! " << std::endl; 
                        }

                        if (matched) 
                        {
                            // TODO: refactor to recycle the information from before 
                            RefCountedKinematicVertex DstarVertex = DstarCand.vertex; 
                            reco::TransientTrack  _track = (*builder).build(_pf.pseudoTrack());
                            TrajectoryStateOnSurface _tsos_pf = extrapolator.extrapolate(_track.impactPointState(), DstarVertex->position()); 
                            std::pair<bool, Measurement1D> _cur3DIP_pf = helper::signedImpactParameter3D(_tsos_pf, DstarVertex, muonVertex);
                            //VertexDistance3D distanceComputer;
                            std::pair<bool, Measurement1D> ip2D = helper::signedTransverseImpactParameter(_tsos_pf, DstarVertex, muonVertex);                             
                            Float_t dRDstarPiTrack = reco::deltaR(DstarCand.vector.Eta(), DstarCand.vector.Phi(), _pf.eta(), _pf.phi());                  

                            Bool_t isAssociate = static_cast<bool>(_pf.vertexRef()->z()==muonVertex.position().z());
                            Float_t deltaZtoPV = _pf.vz() - muonVertex.position().z();

                            nBranches_->track_genmatched_doca.push_back(_cur3DIP_pf.second.value()); 
                            nBranches_->track_genmatched_docaerror.push_back(_cur3DIP_pf.second.error()); 
                            nBranches_->track_genmatched_docasigma.push_back(_cur3DIP_pf.second.significance()); 
                            nBranches_->track_genmatched_tracks_dR_Dstar.push_back(dRDstarPiTrack); 
                            nBranches_->track_genmatched_doca2D.push_back(ip2D.second.value()); 
                            nBranches_->track_genmatched_doca2Derror.push_back(ip2D.second.error()); 
                            nBranches_->track_genmatched_docasigma.push_back(ip2D.second.significance()); 
                            nBranches_->track_genmatched_eta.push_back(_pf.eta()); 
                            nBranches_->track_genmatched_pt.push_back(_pf.pt()); 
                            nBranches_->track_genmatched_phi.push_back(_pf.phi()); 
                            nBranches_->track_genmatched_isAssociatedToPV.push_back(isAssociate); 
                            nBranches_->track_genmatched_dzToPV.push_back(deltaZtoPV); 
                        }
                    }

                //    Float_t min_dr2 = 999;
                //    for( size_t iii = 0; iii < packedpfcandidates_->size(); ++iii ){
                //
                //      pat::PackedCandidate pf = (*packedpfcandidates_)[iii];
                //
                //      if(pf.pdgId()!=(*genParticles_)[p].daughter(idd)->pdgId()) continue;
                //
                //      Float_t _dR = reco::deltaR(
                //                     _genvis_.Eta(), _genvis_.Phi(),
                //                     pf.eta(), pf.phi()
                //                     );
                //      if(_dR < min_dr2 && _dR < 0.1){
                //        min_dr2 = _dR;
                //      }
                //    }
                //
                //    if(min_dr2!=999) std::cout << "pf matched !!!" << std::endl;


                    //////////////////////////////////////
                    //if(min_dr == 999) matched = false;
                //    else std::cout << "matched!" << std::endl;
                //    else{
                    gp.push_back(_genvis_);
                //    }
                }
            }


            if(nprong==3) isgen3 += 1;

            //////////////////////////
            // check decay mod. To do this, take matching with tau-genjet.
            //////////////////////////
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

            vec_ppdgId.push_back((*genParticles_)[p].mother(0)->pdgId());
            vec_gentaudm.push_back(taugendm);
            vec_gentaup4.push_back(genvis);





            if(gp.size()==3)
            {
                std::cout << "\t -----> This has been registered with mother = " << (*genParticles_)[p].mother(0)->pdgId() << std::endl;
                gps.push_back(gp);
                ppdgId.push_back((*genParticles_)[p].mother(0)->pdgId());
                vec_gentau3pp4.push_back(genvis);

                //  if(TMath::Abs((*genParticles_)[p].mother(0)->pdgId())==541){
                //isgen3matched = matched;
                if(matched) isgen3matched += 1;

            //  }
            //      }else{

            //      }
            }

             //    std::cout << "\t # of gen. taus with 3prong = " << gps.size() << std::endl;

        }
    }
    // end if isMC 

    std::vector<taucand> cands;

    for(int iii = 0; iii < numOfch; iii ++)
    {
        if(iii==kidx || iii==pidx || iii==sidx) continue;

        pat::PackedCandidate pf1 = pfcollection[iii];

        if(useDNN_==true && mydnn[iii] < c_dnn) continue;
        npf_after_dnn++;

        //      const reco::Track pf1_track = pf1.pseudoTrack();

        for(int jjj = iii+1; jjj < numOfch; jjj ++)
        {
            if(jjj==kidx || jjj==pidx || jjj==sidx) continue;

            pat::PackedCandidate pf2 = pfcollection[jjj];
            if(useDNN_==true && mydnn[jjj] < c_dnn) continue;
            //  const reco::Track pf2_track = pf2.pseudoTrack();

            for(int kkk = jjj+1; kkk < numOfch; kkk ++)
            {
                if(kkk==kidx || kkk==pidx || kkk==sidx) continue;

                pat::PackedCandidate pf3 = pfcollection[kkk];
                if(useDNN_==true && mydnn[kkk] < c_dnn) continue;

           //     const reco::Track pf3_track = pf3.pseudoTrack();


                Int_t tau_charge = pf1.charge() + pf2.charge() + pf3.charge();

                if(TMath::Abs(tau_charge)!=1) continue;


                TLorentzVector tlv_pion1;
                TLorentzVector tlv_pion2;
                TLorentzVector tlv_pion3;

                tlv_pion1.SetPtEtaPhiM(pf1.pt(), pf1.eta(), pf1.phi(), pf1.mass());
                tlv_pion2.SetPtEtaPhiM(pf2.pt(), pf2.eta(), pf2.phi(), pf2.mass());
                tlv_pion3.SetPtEtaPhiM(pf3.pt(), pf3.eta(), pf3.phi(), pf3.mass());

                TLorentzVector tlv_tau_pre = tlv_pion1 + tlv_pion2 + tlv_pion3;
                if(tlv_tau_pre.Pt() < 3) continue;

                //  Float_t taumass = tlv_tau_pre.M();
                //  if(!(taumass > 0.2 && taumass < 1.5)) continue;


                /* reconstruct taus*/

                std::vector<RefCountedKinematicParticle> tauParticles;

                tauParticles.push_back(pFactory.particle(mytracks[iii], pion_mass, chi, ndf, pion_sigma));
                tauParticles.push_back(pFactory.particle(mytracks[jjj], pion_mass, chi, ndf, pion_sigma));
                tauParticles.push_back(pFactory.particle(mytracks[kkk], pion_mass, chi, ndf, pion_sigma));


                //reconstructing a tau decay
                RefCountedKinematicTree tauTree = kpvFitter.fit(tauParticles);


                if(tauTree->isEmpty() || !tauTree->isValid() || !tauTree->isConsistent()) continue;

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

               // 6.1.2020 commented out
                if(TMath::Prob(tau_vertex->chiSquared(), tau_vertex->degreesOfFreedom()) <= c_vprob) continue;


                std::vector< RefCountedKinematicParticle > tau_children = tauTree->finalStateParticles();

                math::PtEtaPhiMLorentzVector tau1_fit = daughter_p4(tau_children, 0);
                math::PtEtaPhiMLorentzVector tau2_fit = daughter_p4(tau_children, 1);
                math::PtEtaPhiMLorentzVector tau3_fit = daughter_p4(tau_children, 2);
               //
               //     math::PtEtaPhiMLorentzVector tlv_tau = tau1_fit + tau2_fit + tau3_fit;

                Candidate Taucand;
                Taucand = helper::calculateIPvariables(extrapolator, tau_part, tau_vertex, muonVertex);

               //     if(Taucand.fls3d < 3) continue;

               // 6.1.2020 commented out
                if(Taucand.fls3d < flightSigThres) continue;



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



                std::vector<RefCountedKinematicParticle> allParticles;
                allParticles.push_back(pFactory.particle(mytracks[iii], pion_mass, chi, ndf, pion_sigma)); // TODO: why using again the pions and not the tau? 
                allParticles.push_back(pFactory.particle(mytracks[jjj], pion_mass, chi, ndf, pion_sigma));
                allParticles.push_back(pFactory.particle(mytracks[kkk], pion_mass, chi, ndf, pion_sigma));
                //allParticles.push_back(tau_part); 

                RefCountedKinematicParticle Ds_part_rec = DstarCand.particle; // TODO: clean 
                allParticles.push_back(Ds_part_rec);

                RefCountedKinematicTree bcTree = kpvFitter.fit(allParticles);

                if(bcTree->isEmpty() || !bcTree->isValid() || !bcTree->isConsistent()) continue;

                RefCountedKinematicParticle bc_part = bcTree->currentParticle();
                if(!bc_part->currentState().isValid()) continue;


                RefCountedKinematicVertex bc_vertex = bcTree->currentDecayVertex();
                if(!bc_vertex->vertexIsValid()) continue;

               //     if(TMath::Prob(bc_vertex->chiSquared(), bc_vertex->degreesOfFreedom()) <=0.1) continue;


               //     const auto& Taucand = bc_children.at(0);
               //     const auto& JPcand = bc_children.at(1);

                Candidate Bcand;
                Bcand = helper::calculateIPvariables(extrapolator, bc_part, bc_vertex, muonVertex);


                std::vector< RefCountedKinematicParticle > bc_children = bcTree->finalStateParticles();

               //     const auto& state = fitted_children.at(i)->currentState();

                math::PtEtaPhiMLorentzVector tt1_fit = daughter_p4(bc_children, 0);
                math::PtEtaPhiMLorentzVector tt2_fit = daughter_p4(bc_children, 1);
                math::PtEtaPhiMLorentzVector tt3_fit = daughter_p4(bc_children, 2);

                math::PtEtaPhiMLorentzVector tlv_tau_fit = tt1_fit + tt2_fit + tt3_fit;

               // calculation of the isolation

                if(tlv_tau_fit.Pt() < 3.) continue;


                Float_t iso = 0;
                Int_t ntracks = 0;
                Float_t iso_mindoca = 999;


                for(int itrk = 0; itrk < numOfch;  itrk++)
                {
                    if(itrk==iii || itrk==jjj || itrk==kkk) continue;
                    if(itrk==kidx || itrk==pidx || itrk==sidx) continue;

                    iso += pfcollection[itrk].pt();

                    TrajectoryStateOnSurface tsos_pf = extrapolator.extrapolate(mytracks[itrk].impactPointState(), bc_vertex->position());


                    VertexDistance3D a3d_pf;

                    std::pair<bool,Measurement1D> cur3DIP_pf = BsDstarTauNuNtuplizer::absoluteImpactParameter(tsos_pf, bc_vertex, a3d_pf);

                    Float_t pvip_pf = cur3DIP_pf.second.value();

                   //    std::cout << itrk << ": Distance of closest apporach to the bc vertex = " << pvip << std::endl;

                    if(pvip_pf < 0.03) ntracks+=1;

                    if(iso_mindoca > pvip_pf) iso_mindoca = pvip_pf;
                }



                Float_t max_dr_3prong = -1;

                Float_t dR_12 = reco::deltaR(tau1_fit.Eta(), tau1_fit.Phi(), tau2_fit.Eta(), tau2_fit.Phi());
                Float_t dR_13 = reco::deltaR(tau1_fit.Eta(), tau1_fit.Phi(), tau3_fit.Eta(), tau3_fit.Phi());
                Float_t dR_23 = reco::deltaR(tau2_fit.Eta(), tau2_fit.Phi(), tau3_fit.Eta(), tau3_fit.Phi());

                if(max_dr_3prong < dR_12) max_dr_3prong = dR_12;
                if(max_dr_3prong < dR_13) max_dr_3prong = dR_13;
                if(max_dr_3prong < dR_23) max_dr_3prong = dR_23;


                //  std::cout << "\t tau1 (pt, eta, phi) = "  << tau1_fit.Pt()  << "  " << tau1_fit.Eta() <<  " " << tau1_fit.Phi() << std::endl;
                //  std::cout << "\t tau2 (pt, eta, phi) = "  << tau2_fit.Pt()  << "  " << tau2_fit.Eta() <<  " " << tau2_fit.Phi() << std::endl;
                //  std::cout << "\t tau3 (pt, eta, phi) = "  << tau3_fit.Pt()  << "  " << tau3_fit.Eta() <<  " " << tau3_fit.Phi() << std::endl;
                // check gen. info.


                Bool_t isRight = false;
                Bool_t isRight1 = false;
                Bool_t isRight2 = false;
                Bool_t isRight3 = false;
                Float_t dr1 = 999;
                Float_t dr2 = 999;
                Float_t dr3 = 999;
                Float_t ptres1 = 999;
                Float_t ptres2 = 999;
                Float_t ptres3 = 999;

                Int_t pid = -999;
                Float_t matched_gentaupt = -999;


                if(isMC)
                {
                    for(unsigned int mmm=0; mmm < gps.size(); mmm++)
                    {

                        Bool_t isRight1_ = false;
                        Bool_t isRight2_ = false;
                        Bool_t isRight3_ = false;

                        std::vector<TLorentzVector> tlvs = gps[mmm];

                        for(unsigned int nnn=0; nnn < tlvs.size(); nnn++)
                        {
                            if(reco::deltaR(tau1_fit.Eta(), tau1_fit.Phi(), tlvs[nnn].Eta(), tlvs[nnn].Phi()) < 0.015 &&
                                tau1_fit.Pt()/tlvs[nnn].Pt() > 0.85 &&
                                tau1_fit.Pt()/tlvs[nnn].Pt() < 1.15)
                            {
                                isRight1_ = true;
                                dr1 = reco::deltaR(tau1_fit.Eta(), tau1_fit.Phi(), tlvs[nnn].Eta(), tlvs[nnn].Phi());
                                ptres1 = tau1_fit.Pt()/tlvs[nnn].Pt();
                      //        std::cout << "\t\t\t gen. Nr" << mmm << " (" << tlvs[nnn].Pt() << ", " << tlvs[nnn].Eta()  << ", " << tlvs[nnn].Phi() << ") is matched with PF index = " << iii << ", with (pt,eta,phi) = " << tau1_fit.Pt() << ", " << tau1_fit.Eta() << ", " << tau1_fit.Phi() <<  std::endl;
                      //        std::cout << "\t\t\t fitted pt respoinse = " << (tau1_fit.Pt()/tlvs[nnn].Pt()) << ", delta_R = " << reco::deltaR(tau1_fit.Eta(), tau1_fit.Phi(), tlvs[nnn].Eta(), tlvs[nnn].Phi())  << std::endl;
                      //        std::cout << "\t\t\t original pt respoinse = " << (pf1.pt()/tlvs[nnn].Pt()) << ", delta_R = " << reco::deltaR(pf1.eta(), pf1.phi(), tlvs[nnn].Eta(), tlvs[nnn].Phi())  << std::endl;
                            }

                            if(reco::deltaR(tau2_fit.Eta(), tau2_fit.Phi(), tlvs[nnn].Eta(), tlvs[nnn].Phi()) < 0.015 &&
                                tau2_fit.Pt()/tlvs[nnn].Pt() > 0.85 &&
                                tau2_fit.Pt()/tlvs[nnn].Pt() < 1.15)
                            {
                                isRight2_ = true;
                                dr2 = reco::deltaR(tau2_fit.Eta(), tau2_fit.Phi(), tlvs[nnn].Eta(), tlvs[nnn].Phi());
                                ptres2 = tau2_fit.Pt()/tlvs[nnn].Pt();
                                //      std::cout << "\t\t\t gen. Nr" << mmm << " (" << tlvs[nnn].Pt() << ", " << tlvs[nnn].Eta()  << ", " << tlvs[nnn].Phi() << ") is matched with PF index = " << jjj << ", with (pt,eta,phi) = " << tau2_fit.Pt() << ", " << tau2_fit.Eta() << ", " << tau2_fit.Phi() <<  std::endl;
                                //      std::cout << "\t\t\t fitted pt respoinse = " << (tau2_fit.Pt()/tlvs[nnn].Pt()) << ", delta_R = " << reco::deltaR(tau2_fit.Eta(), tau2_fit.Phi(), tlvs[nnn].Eta(), tlvs[nnn].Phi())  << std::endl;
                                //      std::cout << "\t\t\t original pt respoinse = " << (pf2.pt()/tlvs[nnn].Pt()) << ", delta_R = " << reco::deltaR(pf2.eta(), pf2.phi(), tlvs[nnn].Eta(), tlvs[nnn].Phi())  << std::endl;
                            }


                            if(reco::deltaR(tau3_fit.Eta(), tau3_fit.Phi(), tlvs[nnn].Eta(), tlvs[nnn].Phi()) < 0.015 &&
                                tau3_fit.Pt()/tlvs[nnn].Pt() > 0.85 &&
                                tau3_fit.Pt()/tlvs[nnn].Pt() < 1.15)
                            {
                                isRight3_ = true;
                                dr3 = reco::deltaR(tau3_fit.Eta(), tau3_fit.Phi(), tlvs[nnn].Eta(), tlvs[nnn].Phi());
                                ptres3 = tau3_fit.Pt()/tlvs[nnn].Pt();
                      //        std::cout << "bgen. Nr" << mmm << " is matched with PF index = " << kkk << std::endl;

                        //      std::cout << "\t\t\t gen. Nr" << mmm << " (" << tlvs[nnn].Pt() << ", " << tlvs[nnn].Eta()  << ", " << tlvs[nnn].Phi() << ") is matched with PF index = " << kkk << ", with (pt,eta,phi) = " << tau3_fit.Pt() << ", " << tau3_fit.Eta() << ", " << tau3_fit.Phi() <<  std::endl;
                        //      std::cout << "\t\t\t fitted pt respoinse = " << (tau3_fit.Pt()/tlvs[nnn].Pt()) << ", delta_R = " << reco::deltaR(tau3_fit.Eta(), tau3_fit.Phi(), tlvs[nnn].Eta(), tlvs[nnn].Phi())  << std::endl;
                        //      std::cout << "\t\t\t original pt respoinse = " << (pf3.pt()/tlvs[nnn].Pt()) << ", delta_R = " << reco::deltaR(pf3.eta(), pf3.phi(), tlvs[nnn].Eta(), tlvs[nnn].Phi())  << std::endl;

                            }

                        }

                        Bool_t isRight_ = isRight1_ && isRight2_ && isRight3_;
                        if(isRight1_) isRight1 = true;
                        if(isRight2_) isRight2 = true;
                        if(isRight3_) isRight3 = true;

                        if(isRight_)
                        {
                            isRight = true;
                            pid = ppdgId[mmm];
                            matched_gentaupt = vec_gentau3pp4[mmm].Pt();
                        }
                    }
                }


                Float_t sumofdnn = -1;
                if(useDNN_)
                {
                    sumofdnn = mydnn[iii] + mydnn[jjj] + mydnn[kkk];
               //     std::cout << "dnn output: "<< sumofdnn << " " <<  mydnn[iii] << " " << mydnn[jjj] << " " << mydnn[kkk] << std::endl;
                }



                taucand _cand_ = {
                    iii,
                    jjj,
                    kkk,
                    (Float_t) tlv_tau_fit.Pt(),
                    (Float_t) tlv_tau_fit.Eta(),
                    (Float_t) tlv_tau_fit.Phi(),
                    (Float_t) tlv_tau_fit.M(),
                    (Float_t) Taucand.lip,
                    (Float_t) Taucand.lips,
                    (Float_t) Taucand.pvip,
                    (Float_t) Taucand.pvips,
                    (Float_t) Taucand.fl3d,
                    (Float_t) Taucand.fls3d,
                    (Float_t) Taucand.alpha,
                    (Float_t) TMath::Prob(tau_vertex->chiSquared(), tau_vertex->degreesOfFreedom()),
                    (Float_t) tau_vertex->vertexState().position().x(),
                    (Float_t) tau_vertex->vertexState().position().y(),
                    (Float_t) tau_vertex->vertexState().position().z(),
                    (Float_t) max_dr_3prong,
                    (Int_t) tau_charge,
                    (Bool_t) isRight,
                    (Bool_t) isRight1,
                    (Bool_t) isRight2,
                    (Bool_t) isRight3,
                    (Float_t) dr1,
                    (Float_t) dr2,
                    (Float_t) dr3,
                    (Float_t) ptres1,
                    (Float_t) ptres2,
                    (Float_t) ptres3,
                    (Int_t) pid,
                    (Float_t) matched_gentaupt,
                    (Float_t) sumofdnn,
                    (Float_t) -1., //mydnn[iii],
                    (Float_t) -1., //mydnn[jjj],
                    (Float_t) -1., //mydnn[kkk],
                    (Float_t) TMath::Prob(bc_vertex->chiSquared(), bc_vertex->degreesOfFreedom()),
                    (Float_t) bc_vertex->vertexState().position().x(),
                    (Float_t) bc_vertex->vertexState().position().y(),
                    (Float_t) bc_vertex->vertexState().position().z(),
                    (Float_t) bc_part->currentState().globalMomentum().perp(),
                    (Float_t) bc_part->currentState().globalMomentum().eta(),
                    (Float_t) bc_part->currentState().globalMomentum().phi(),
                    (Float_t) bc_part->currentState().mass(),
                    (Float_t) Bcand.lip,
                    (Float_t) Bcand.lips,
                    (Float_t) Bcand.pvip,
                    (Float_t) Bcand.pvips,
                    (Float_t) Bcand.fl3d,
                    (Float_t) Bcand.fls3d,
                    (Float_t) Bcand.alpha,
                    (Float_t) iso,
                    (Float_t) ntracks,
                    (Float_t) iso_mindoca, 
                    //(Float_t) doca3d, 
                    //(Float_t) doca3de, 
                    //(Float_t) doca3ds, 
                    //(Float_t) dRDstarPiTrack, 
                };

               //   std::cout << cands.size() << std::endl;
               cands.push_back(_cand_);
            }
        }
    }

    std::cout << "Before sorting. " << std::endl; 
    sort(cands.begin(), cands.end());
    std::cout << "After sorting. " << std::endl; 

    //std::vector<taucand> result; 
    //if (cands.size() > 0) result.push_back(cands.at(0)); 

    return cands; 
}

void BsDstarTauNuNtuplizer::resetVectors() 
{
    vec_gentaudm.clear(); 
    vec_gentaup4.clear(); 
}

void BsDstarTauNuNtuplizer::resetVariables() 
{
    npf_after_dnn = 0; 
    npf_before_dnn = 0; 
    isgen3 = 0; 
    isgen3matched = 0; 
    npf_qr = 0; 
    resetVectors(); 
}


bool BsDstarTauNuNtuplizer::fillBranches(edm::Event const & event, const edm::EventSetup& iSetup)
{
    // std::cout << "---------------- event, run, lumi = " << event.id().event() << " " << event.id().run() << " " << event.id().luminosityBlock() << "----------------" << std::endl;

    nBranches_->cutflow->Increment("Initial"); 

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


    // Identifying the muon vertex 

    // Setting up TransienTrackBuilder and extrapolator 
    iSetup.get<TransientTrackRecord>().get("TransientTrackBuilder", builder); // TODO: move this into the constructor  no here it is only built if needed (more efficient)

    iSetup.get<IdealMagneticFieldRecord>().get(fieldHandle);    // TODO: put this at top 
    fMagneticField = fieldHandle.product();

    AnalyticalImpactPointExtrapolator extrapolator(fMagneticField); 


    const reco::TrackRef muonTrackRef = muoncollection[0].muonBestTrack();
    reco::TransientTrack muonTrack = (*builder).build(muonTrackRef);    
    

    // Looping over all vertices and finding the colosest in z 
    Float_t dzMuonVtx = 9999.;
    muonVertex = *(vertices_->begin());
    for( reco::VertexCollection::const_iterator vtx = vertices_->begin(); vtx != vertices_->end(); ++vtx)
    {
        Float_t localDz = TMath::Abs(vtx->position().z() - muoncollection[0].vz());

        //bool isFake = (vtx->chi2()==0 && vtx->ndof()==0);
        //if( !isFake && vtx->ndof()>=4. && vtx->position().Rho()<=2.0 && fabs(vtx->position().Z())<=24.0) {
        //  irstGoodVertex = vtx;
        //  reak;
        //}

        if(localDz < dzMuonVtx)
        {
            dzMuonVtx = localDz; 
            muonVertex = *vtx; 
        }
    }

    // now muonVertex contains the reco::Vertex closest in z to the muon vertex 



  /********************************************************************
   *
   * Step6: Tau selection
   *        Just select highest in pT but there might be better selection ...
   *
   ********************************************************************/

    event.getByToken(packedpfcandidatesToken_, packedpfcandidates_);
    event.getByToken(losttrackToken_, losttrack_); // not used? // TODO: remove 

    // This is for constructing D* meson
    std::vector<pat::PackedCandidate> pfcollection_pre;
    std::vector<reco::TransientTrack> mytracks_pre;

    // This is for constructing tau
    std::vector<pat::PackedCandidate> pfcollection;
    std::vector<reco::TransientTrack> mytracks; 

    // TODO: why different collections? 

    Float_t ptsum = 0.;

    std::cout << "Before GenMatching. " << std::endl; 
    if(isMC) doGenMatching(event, pfcollection); 
    std::cout << "After GenMatching. " << std::endl; 

    if (genB0.size() > 0) std::cout << "Gen matched B0 pdgid: " << genB0.at(0)->pdgId() << " as expected, 511 for B0. " << std::endl; 


    // Filter pat::PackedCandidates 

    for( size_t ii = 0; ii < packedpfcandidates_->size(); ++ii )
    {

        pat::PackedCandidate pf = (*packedpfcandidates_)[ii];

        // Quality cuts 
        if(pf.pt() < 0.5) continue; 
        if(TMath::Abs(pf.eta()) > 2.5) continue; 
        if(!pf.hasTrackDetails()) continue; 

        // PID cut 
        if(TMath::Abs(pf.pdgId())!=211) continue; 

        // Require tracks within a dz windows of the trigger muon vertex 
        Float_t precut_dz = pf.vz() - muonVertex.position().z();
        if(TMath::Abs(precut_dz) > dzThres) continue; 

        // Track quality cuts 
        Bool_t hpflag = pf.trackHighPurity();
        if(!hpflag) continue;
        if(pf.pseudoTrack().hitPattern().numberOfValidPixelHits() < 0) continue;
        if(pf.pseudoTrack().hitPattern().numberOfValidHits() < 3) continue;
        if(pf.pseudoTrack().normalizedChi2() > 100) continue;
        

        pfcollection_pre.push_back(pf); // TODO: create a map of ref to PackedCandidate and the transient track 
        reco::TransientTrack  tt_track = (*builder).build(pf.pseudoTrack());
        mytracks_pre.push_back(tt_track);

        ptsum += pf.pt();

    }

    //    for( size_t ii = 0; ii < packedpfcandidates_->size(); ++ii ){
    //
    //      pat::PackedCandidate pf = (*packedpfcandidates_)[ii];
    //
    //      pfcollection_pre.push_back(pf);
    //    }

    

    std::vector<D0Candidate> D0cands = reconstructD0Candidate(event, pfcollection_pre, mytracks_pre, extrapolator); 

    

    if(D0cands.empty()) return false;
    
    nBranches_->cutflow_perevt->Fill(3); 
    nBranches_->cutflow->Increment("D0 reco"); 
    

    //  std::cout << "D0 candidate found with mass = " << Dstarcand.D0.vector.M() << std::endl;

    /********************************************************************
    *
    * Step4: Construct D* meson
    *
    ********************************************************************/

    DstarCandidate Dstarcand = reconstructDstarCandidate(pfcollection_pre, mytracks_pre, D0cands, extrapolator); 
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

    

    if(Dstarcand.pt==-1) return false;
    nBranches_->cutflow_perevt->Fill(4);

    nBranches_->cutflow->Increment("Dstar reco"); 

    std::cout << "(D0, Ds) candidates found with mass = (" << Dstarcand.D0.vector.M() << " " << Dstarcand.vector.M() << ")" << std::endl; 
    //std::cout << "Starts to build tau candidate out of " << numOfch << " pion candidates" << std::endl; // TODO: reenable 

    std::vector<Float_t> mydnn; 

    if(useDNN_)
    {
        ///////////////////////////////
        filterPFcandidatesDNN(pfcollection, mytracks, mydnn); 

    }
    else // If use DNN 
    {
        pfcollection = pfcollection_pre; 
        mytracks = mytracks_pre; 
    }

    // Compute IP and doca to Dstar vertex 
    for( size_t i = 0; i < pfcollection.size(); ++i) 
    {
        pat::PackedCandidate pf = pfcollection.at(i); 

        // Accessing the Dstar vertex 
        RefCountedKinematicVertex DstarVertex = Dstarcand.vertex; 
        helper::printout(DstarVertex); 

        // Computing the IP to the Dstar vertex 
        reco::TransientTrack  _track = (*builder).build(pf.pseudoTrack());
        TrajectoryStateOnSurface _tsos_pf = extrapolator.extrapolate(_track.impactPointState(), DstarVertex->position()); 
        std::pair<bool, Measurement1D> _cur3DIP_pf = helper::signedImpactParameter3D(_tsos_pf, DstarVertex, muonVertex);
        //VertexDistance3D distanceComputer;
        std::pair<bool, Measurement1D> ip2D = helper::signedTransverseImpactParameter(_tsos_pf, DstarVertex, muonVertex);

        Float_t doca3d = _cur3DIP_pf.second.value();
        Float_t doca3de = _cur3DIP_pf.second.error();
        Float_t doca3ds = _cur3DIP_pf.second.significance(); 

        std::cout << "Doca 3D: " << doca3d << std::endl; 

        //if (abs(doca3d) > 0.03) continue; // TODO: change to a plot -0.04 < 0.06 + => point of closest approach after SV, - before 

        // TODO: check deltaR Dstar pi track 
        Float_t dRDstarPiTrack = reco::deltaR(Dstarcand.vector.Eta(), Dstarcand.vector.Phi(), pf.eta(), pf.phi());  

        Bool_t isAssociate = static_cast<bool>(pf.vertexRef()->z()==muonVertex.position().z());
        Float_t deltaZtoPV = pf.vz() - muonVertex.position().z();

        // Delta z between track and chosen PV  < 0.12 cm for J/Psi (already implemented above)


        // Pick highest in pT, look at B distribution

        // compute q^2 look at Yuta J/Psi tau ntupliser

        // B mass as function of Dstar mass 2D plot 

        // mass square like other analysis 

        // Check if raw from B-parked (subset about 1%)  use real dataset 

        nBranches_->tau_doca.push_back(doca3d); 
        nBranches_->tau_docaerror.push_back(doca3de); 
        nBranches_->tau_docasigma.push_back(doca3ds); 
        nBranches_->tau_tracks_dR_Dstar.push_back(dRDstarPiTrack); 
        nBranches_->tau_doca2D.push_back(ip2D.second.value()); 
        nBranches_->tau_doca2Derror.push_back(ip2D.second.error()); 
        nBranches_->tau_docasigma.push_back(ip2D.second.significance()); 
        nBranches_->track_eta.push_back(pf.eta()); 
        nBranches_->track_pt.push_back(pf.pt()); 
        nBranches_->track_phi.push_back(pf.phi()); 
        nBranches_->track_isAssociatedToPV.push_back(isAssociate); 
        nBranches_->track_dzToPV.push_back(deltaZtoPV); 

        // TODO: implement doca2d, dz, pvAssociationQuality, pt, eta, phi 

    }


    std::vector<taucand> cands = reconstructTauCandidate(event, pfcollection, mytracks, Dstarcand, mydnn, extrapolator); 
    Int_t numOfch = static_cast<size_t>(pfcollection.size()); 

    

    //  std::vector<Int_t> dict_idx;
    Int_t ncomb = 0;

//  bool isRight_bS = false;
//  bool isRight_aS = false;
//  int isRight_bS_ith = -1;
//  int isRight_aS_ith = -1;
//  int isRight_bS_n = 0;
//  int isRight_aS_n = 0;

    if(cands.size()==0) return false;
    nBranches_->cutflow_perevt->Fill(5);

    nBranches_->cutflow->Increment("Tau reco"); 

  //    std::cout << "step1" << std::endl;

    for(int ic=0; ic < (int)cands.size() or ic < 1; ic++)
    {
  		Int_t _idx1 = cands[ic].cand_tau_id1;
  		Int_t _idx2 = cands[ic].cand_tau_id2;
  		Int_t _idx3 = cands[ic].cand_tau_id3;
	    //
	    //      bool flag_overlap = false;
	    //      for(int idc=0; idc<(int) dict_idx.size(); idc++){
	    //
	    //	if(_idx1 == dict_idx[idc] ||
	    //	   _idx2 == dict_idx[idc] ||
	    //	   _idx3 == dict_idx[idc])
	    //
	    //	  flag_overlap = true;
	    //      }
	    //
	    //      if(cands[ic].cand_tau_isRight==true){
	    //	isRight_bS = true;
	    //	isRight_bS_ith = ic;
	    //	isRight_bS_n += 1;
	    //      }
	    //
	    //
	    //      if(flag_overlap) continue;
	    //
	    //      if(cands[ic].cand_tau_isRight==true){
	    //	isRight_aS = true;
	    //	isRight_aS_ith = ncomb;
	    //	isRight_aS_n += 1;
	    //      }

	    //    std::cout << "\t ----> kept ! " << std::endl;
	    //      dict_idx.push_back(_idx1);
	    //      dict_idx.push_back(_idx2);
	    //      dict_idx.push_back(_idx3);

  		ncomb += 1;


    	/********************************************************************
     	*
     	* Step9: Filling normal branches
     	*
     	********************************************************************/

    	// if the candidate has less than 2 GeV, remove it.
    	//      if(cands[ic].cand_tau_pt < 2.) continue;


		nBranches_->BsDstarTauNu_tau_pt.push_back(cands[ic].cand_tau_pt);
		nBranches_->BsDstarTauNu_tau_eta.push_back(cands[ic].cand_tau_eta);
		nBranches_->BsDstarTauNu_tau_phi.push_back(cands[ic].cand_tau_phi);
		nBranches_->BsDstarTauNu_tau_mass.push_back(cands[ic].cand_tau_mass);

		std::vector<Float_t> rhomass;
		pat::PackedCandidate pf1 = pfcollection[_idx1];
		pat::PackedCandidate pf2 = pfcollection[_idx2];
		pat::PackedCandidate pf3 = pfcollection[_idx3];

		TLorentzVector tlv_pion1;
		TLorentzVector tlv_pion2;
		TLorentzVector tlv_pion3;

		tlv_pion1.SetPtEtaPhiM(pf1.pt(), pf1.eta(), pf1.phi(), pf1.mass());
		tlv_pion2.SetPtEtaPhiM(pf2.pt(), pf2.eta(), pf2.phi(), pf2.mass());
		tlv_pion3.SetPtEtaPhiM(pf3.pt(), pf3.eta(), pf3.phi(), pf3.mass());


		if(pf1.charge()*pf2.charge() == -1)
		{
			//	std::cout << "this is 1" << std::endl;
			TLorentzVector tlv_rho = tlv_pion1 + tlv_pion2;
			rhomass.push_back(tlv_rho.M());
		}

		if(pf1.charge()*pf3.charge() == -1)
		{
			//	std::cout << "this is 2" << std::endl;
			TLorentzVector tlv_rho = tlv_pion1 + tlv_pion3;
			rhomass.push_back(tlv_rho.M());
		}

		if(pf2.charge()*pf3.charge() == -1)
		{
			//	std::cout << "this is 3" << std::endl;
			TLorentzVector tlv_rho = tlv_pion2 + tlv_pion3;
			rhomass.push_back(tlv_rho.M());
		}

		//      std::cout << "rho masses size = " << rhomass.size() << " "  << rhomass.at(0) << " " << rhomass.at(1) << std::endl;

		nBranches_->BsDstarTauNu_tau_rhomass1.push_back(rhomass.at(0));
		nBranches_->BsDstarTauNu_tau_rhomass2.push_back(rhomass.at(1));


		//      nBranches_->BsDstarTauNu_tau_rhomass1.push_back(-1);
		//      nBranches_->BsDstarTauNu_tau_rhomass2.push_back(-1);

		nBranches_->BsDstarTauNu_tau_q.push_back(cands[ic].cand_tau_charge);
		nBranches_->BsDstarTauNu_tau_vx.push_back(cands[ic].cand_tau_vx);
		nBranches_->BsDstarTauNu_tau_vy.push_back(cands[ic].cand_tau_vy);
		nBranches_->BsDstarTauNu_tau_vz.push_back(cands[ic].cand_tau_vz);

		nBranches_->BsDstarTauNu_tau_max_dr_3prong.push_back(cands[ic].cand_tau_max_dr_3prong);
		nBranches_->BsDstarTauNu_tau_lip.push_back(cands[ic].cand_tau_lip);
		nBranches_->BsDstarTauNu_tau_lips.push_back(cands[ic].cand_tau_lips);
		nBranches_->BsDstarTauNu_tau_pvip.push_back(cands[ic].cand_tau_pvip);
		nBranches_->BsDstarTauNu_tau_pvips.push_back(cands[ic].cand_tau_pvips);
		nBranches_->BsDstarTauNu_tau_fl3d.push_back(cands[ic].cand_tau_fl3d);
		nBranches_->BsDstarTauNu_tau_fls3d.push_back(cands[ic].cand_tau_fls3d);
		nBranches_->BsDstarTauNu_tau_alpha.push_back(cands[ic].cand_tau_alpha);
		nBranches_->BsDstarTauNu_tau_vprob.push_back(cands[ic].cand_tau_vprob);
		nBranches_->BsDstarTauNu_tau_isRight.push_back(cands[ic].cand_tau_isRight);
		nBranches_->BsDstarTauNu_tau_matched_ppdgId.push_back(cands[ic].cand_tau_matched_ppdgId);
		nBranches_->BsDstarTauNu_tau_matched_gentaupt.push_back(cands[ic].cand_tau_matched_gentaupt);
		nBranches_->BsDstarTauNu_tau_sumofdnn.push_back(cands[ic].cand_tau_sumofdnn);
		nBranches_->BsDstarTauNu_tau_pfidx1.push_back(cands[ic].cand_tau_id1);
		nBranches_->BsDstarTauNu_tau_pfidx2.push_back(cands[ic].cand_tau_id2);
		nBranches_->BsDstarTauNu_tau_pfidx3.push_back(cands[ic].cand_tau_id3);


		nBranches_->BsDstarTauNu_tau_pi1_pt.push_back(tlv_pion1.Pt());
		nBranches_->BsDstarTauNu_tau_pi1_eta.push_back(tlv_pion1.Eta());
		nBranches_->BsDstarTauNu_tau_pi1_phi.push_back(tlv_pion1.Phi());
		nBranches_->BsDstarTauNu_tau_pi1_mass.push_back(tlv_pion1.M());

		nBranches_->BsDstarTauNu_tau_pi2_pt.push_back(tlv_pion2.Pt());
		nBranches_->BsDstarTauNu_tau_pi2_eta.push_back(tlv_pion2.Eta());
		nBranches_->BsDstarTauNu_tau_pi2_phi.push_back(tlv_pion2.Phi());
		nBranches_->BsDstarTauNu_tau_pi2_mass.push_back(tlv_pion2.M());

		nBranches_->BsDstarTauNu_tau_pi3_pt.push_back(tlv_pion3.Pt());
		nBranches_->BsDstarTauNu_tau_pi3_eta.push_back(tlv_pion3.Eta());
		nBranches_->BsDstarTauNu_tau_pi3_phi.push_back(tlv_pion3.Phi());
		nBranches_->BsDstarTauNu_tau_pi3_mass.push_back(tlv_pion3.M());


		nBranches_->BsDstarTauNu_B_pt.push_back(cands[ic].cand_b_pt);
		nBranches_->BsDstarTauNu_B_eta.push_back(cands[ic].cand_b_eta);
		nBranches_->BsDstarTauNu_B_phi.push_back(cands[ic].cand_b_phi);
		nBranches_->BsDstarTauNu_B_mass.push_back(cands[ic].cand_b_mass);
		nBranches_->BsDstarTauNu_B_vprob.push_back(cands[ic].cand_b_vprob);
		nBranches_->BsDstarTauNu_B_lip.push_back(cands[ic].cand_b_lip);
		nBranches_->BsDstarTauNu_B_lips.push_back(cands[ic].cand_b_lips);
		nBranches_->BsDstarTauNu_B_pvip.push_back(cands[ic].cand_b_pvip);
		nBranches_->BsDstarTauNu_B_pvips.push_back(cands[ic].cand_b_pvips);
		nBranches_->BsDstarTauNu_B_fls3d.push_back(cands[ic].cand_b_fls3d);
		nBranches_->BsDstarTauNu_B_fl3d.push_back(cands[ic].cand_b_fl3d);
		nBranches_->BsDstarTauNu_B_alpha.push_back(cands[ic].cand_b_alpha);

		std::vector<RefCountedKinematicParticle> allParticles4doc;

		allParticles4doc.push_back(pFactory.particle(muonTrack, muon_mass, chi, ndf, muon_sigma));
		allParticles4doc.push_back(pFactory.particle(mytracks[cands[ic].cand_tau_id1], pion_mass, chi, ndf, pion_sigma));
		allParticles4doc.push_back(pFactory.particle(mytracks[cands[ic].cand_tau_id2], pion_mass, chi, ndf, pion_sigma));
		allParticles4doc.push_back(pFactory.particle(mytracks[cands[ic].cand_tau_id3], pion_mass, chi, ndf, pion_sigma));


		nBranches_->BsDstarTauNu_B_maxdoca.push_back(getMaxDoca(allParticles4doc));
		nBranches_->BsDstarTauNu_B_mindoca.push_back(getMinDoca(allParticles4doc));
		nBranches_->BsDstarTauNu_B_vx.push_back(cands[ic].cand_b_vx);
		nBranches_->BsDstarTauNu_B_vy.push_back(cands[ic].cand_b_vy);
		nBranches_->BsDstarTauNu_B_vz.push_back(cands[ic].cand_b_vz);

		nBranches_->BsDstarTauNu_B_iso.push_back(cands[ic].cand_b_iso);
		nBranches_->BsDstarTauNu_B_iso_ntracks.push_back(cands[ic].cand_b_iso_ntracks);
		nBranches_->BsDstarTauNu_B_iso_mindoca.push_back(cands[ic].cand_b_iso_mindoca);


		TLorentzVector Tlv_B;
		TLorentzVector Tlv_Ds;
		TLorentzVector Tlv_tau;

		//nBranches_->BsDstarTauNu_B_pt.push_back(cands[ic].cand_b_pt);
		//nBranches_->BsDstarTauNu_B_eta.push_back(cands[ic].cand_b_eta);
		//nBranches_->BsDstarTauNu_B_phi.push_back(cands[ic].cand_b_phi);
		//nBranches_->BsDstarTauNu_B_mass.push_back(cands[ic].cand_b_mass);

		Tlv_B.SetPtEtaPhiM(cands[ic].cand_b_pt,
	 		cands[ic].cand_b_eta,
	 		cands[ic].cand_b_phi,
	 		cands[ic].cand_b_mass);

		Tlv_Ds.SetPtEtaPhiM(Dstarcand.particle->currentState().globalMomentum().perp(),
	 		Dstarcand.particle->currentState().globalMomentum().eta(),
	 		Dstarcand.particle->currentState().globalMomentum().phi(),
	 		Dstarcand.particle->currentState().mass());


		Tlv_tau.SetPtEtaPhiM(cands[ic].cand_tau_pt,
			cands[ic].cand_tau_eta,
			cands[ic].cand_tau_phi,
			cands[ic].cand_tau_mass);


		Float_t mm2 = (Tlv_B - Tlv_Ds - Tlv_tau).M2();
		//    std::cout << "check:" << (Tlv_B - Tlv_Ds - Tlv_tau).M() << " " << mm2 << std::endl;

		Float_t q2 = (Tlv_B - Tlv_Ds).M2();
		nBranches_->BsDstarTauNu_B_mm2.push_back(mm2);
		nBranches_->BsDstarTauNu_B_q2.push_back(q2);

		//    std::cout << "before:" << Tlv_tau.Px() << " " << Tlv_tau.Py() << " " << Tlv_tau.Pz() << " " << Tlv_tau.M() << " " << Tlv_tau.E() << std::endl;
		Tlv_tau.Boost( -Tlv_B.BoostVector() );
		//    std::cout << "after:" << Tlv_tau.Px() << " " << Tlv_tau.Py() << " " << Tlv_tau.Pz() << " " << Tlv_tau.M() << " " << Tlv_tau.E()<< std::endl;

		nBranches_->BsDstarTauNu_B_Es.push_back(Tlv_tau.E());

		Float_t ptback = cands[ic].cand_b_pt*mass_B0/cands[ic].cand_b_mass;
		nBranches_->BsDstarTauNu_B_ptback.push_back(ptback);



	}





	nBranches_->BsDstarTauNu_mu1_pt.push_back(muoncollection[0].pt());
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
		//	nBranches_->BsDstarTauNu_bbPV_refit_vx.push_back(myVertex.position().x());
		//	nBranches_->BsDstarTauNu_bbPV_refit_vy.push_back(myVertex.position().y());
		//	nBranches_->BsDstarTauNu_bbPV_refit_vz.push_back(myVertex.position().z());
		//      }else{
	nBranches_->BsDstarTauNu_bbPV_refit_vx.push_back(-1);
	nBranches_->BsDstarTauNu_bbPV_refit_vy.push_back(-1);
	nBranches_->BsDstarTauNu_bbPV_refit_vz.push_back(-1);
		//      }

	nBranches_->BsDstarTauNu_bbPV_vx.push_back(muonVertex.position().x());
	nBranches_->BsDstarTauNu_bbPV_vy.push_back(muonVertex.position().y());
	nBranches_->BsDstarTauNu_bbPV_vz.push_back(muonVertex.position().z());


		//////////////////////////////

	nBranches_->BsDstarTauNu_D0_pt.push_back(Dstarcand.D0.particle->currentState().globalMomentum().perp());
	nBranches_->BsDstarTauNu_D0_eta.push_back(Dstarcand.D0.particle->currentState().globalMomentum().eta());
	nBranches_->BsDstarTauNu_D0_phi.push_back(Dstarcand.D0.particle->currentState().globalMomentum().phi());
	nBranches_->BsDstarTauNu_D0_mass.push_back(Dstarcand.D0.particle->currentState().mass());
	nBranches_->BsDstarTauNu_D0_vprob.push_back(TMath::Prob(Dstarcand.D0.particle->chiSquared(), Dstarcand.D0.particle->degreesOfFreedom()));
	nBranches_->BsDstarTauNu_D0_lip.push_back(Dstarcand.D0.lip);
	nBranches_->BsDstarTauNu_D0_lips.push_back(Dstarcand.D0.lips);
	nBranches_->BsDstarTauNu_D0_pvip.push_back(Dstarcand.D0.pvip);
	nBranches_->BsDstarTauNu_D0_pvips.push_back(Dstarcand.D0.pvips);
	nBranches_->BsDstarTauNu_D0_fl3d.push_back(Dstarcand.D0.fl3d);
	nBranches_->BsDstarTauNu_D0_fls3d.push_back(Dstarcand.D0.fls3d);
	nBranches_->BsDstarTauNu_D0_alpha.push_back(Dstarcand.D0.alpha);
	nBranches_->BsDstarTauNu_D0_vx.push_back(Dstarcand.D0.vertex->vertexState().position().x());
	nBranches_->BsDstarTauNu_D0_vy.push_back(Dstarcand.D0.vertex->vertexState().position().y());
	nBranches_->BsDstarTauNu_D0_vz.push_back(Dstarcand.D0.vertex->vertexState().position().z());
	nBranches_->BsDstarTauNu_D0_unfit_pt.push_back(Dstarcand.D0.vector.Pt());
	nBranches_->BsDstarTauNu_D0_unfit_mass.push_back(Dstarcand.D0.vector.M());
	nBranches_->BsDstarTauNu_D0_ptfrac.push_back(Dstarcand.D0.particle->currentState().globalMomentum().perp()/ptsum);

	nBranches_->BsDstarTauNu_Ds_pt.push_back(Dstarcand.particle->currentState().globalMomentum().perp());
	nBranches_->BsDstarTauNu_Ds_eta.push_back(Dstarcand.particle->currentState().globalMomentum().eta());
	nBranches_->BsDstarTauNu_Ds_phi.push_back(Dstarcand.particle->currentState().globalMomentum().phi());
	nBranches_->BsDstarTauNu_Ds_mass.push_back(Dstarcand.particle->currentState().mass());
	nBranches_->BsDstarTauNu_Ds_vprob.push_back(TMath::Prob(Dstarcand.particle->chiSquared(), Dstarcand.particle->degreesOfFreedom()));
	nBranches_->BsDstarTauNu_Ds_lip.push_back(Dstarcand.lip);
	nBranches_->BsDstarTauNu_Ds_lips.push_back(Dstarcand.lips);
	nBranches_->BsDstarTauNu_Ds_pvip.push_back(Dstarcand.pvip);
	nBranches_->BsDstarTauNu_Ds_pvips.push_back(Dstarcand.pvips);
	nBranches_->BsDstarTauNu_Ds_fl3d.push_back(Dstarcand.fl3d);
	nBranches_->BsDstarTauNu_Ds_fls3d.push_back(Dstarcand.fls3d);
	nBranches_->BsDstarTauNu_Ds_alpha.push_back(Dstarcand.alpha);
	nBranches_->BsDstarTauNu_Ds_vx.push_back(Dstarcand.vertex->vertexState().position().x());
	nBranches_->BsDstarTauNu_Ds_vy.push_back(Dstarcand.vertex->vertexState().position().y());
	nBranches_->BsDstarTauNu_Ds_vz.push_back(Dstarcand.vertex->vertexState().position().z());
	nBranches_->BsDstarTauNu_Ds_unfit_pt.push_back(Dstarcand.vector.Pt());
	nBranches_->BsDstarTauNu_Ds_unfit_mass.push_back(Dstarcand.vector.M());
	nBranches_->BsDstarTauNu_Ds_ptfrac.push_back(Dstarcand.particle->currentState().globalMomentum().perp()/ptsum);

	nBranches_->BsDstarTauNu_k_charge.push_back(Dstarcand.D0.qk);
	nBranches_->BsDstarTauNu_pi_charge.push_back(Dstarcand.D0.qp);
	nBranches_->BsDstarTauNu_spi_charge.push_back(Dstarcand.qsp);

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
	nBranches_->BsDstarTauNu_genPV_vx.push_back(genvertex.x());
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

	if(vec_gentaudm.size() >=1)
	{
		nBranches_->BsDstarTauNu_gentaupt.push_back(vec_gentaup4[0].Pt());
		nBranches_->BsTauTau_gentaudm.push_back(vec_gentaudm[0]);
	}
	else
	{
		nBranches_->BsDstarTauNu_gentaupt.push_back(-1);
		nBranches_->BsTauTau_gentaudm.push_back(-1);
	}

	nBranches_->IsBsDstarTauNu.push_back(1.);
	nBranches_->BsDstarTauNu_nCandidates.push_back(ncomb);





	// B Candidate Kinematic fit passed

	return true;




}


void BsDstarTauNuNtuplizer::printout(const RefCountedKinematicVertex& myVertex)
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

void BsDstarTauNuNtuplizer::printout(const RefCountedKinematicParticle& myParticle)
{
  	std::cout << "Particle:" << std::endl;
  	//accessing the reconstructed Bs meson parameters:
  	//SK: uncomment if needed  AlgebraicVector7 bs_par = myParticle->currentState().kinematicParameters().vector();

  	//and their joint covariance matrix:
  	//SK:uncomment if needed  AlgebraicSymMatrix77 bs_er = myParticle->currentState().kinematicParametersError().matrix();
  	std::cout << "\t Momentum at vertex: " << myParticle->currentState().globalMomentum() << std::endl;
  	std::cout << "\t Parameters at vertex: " << myParticle->currentState().kinematicParameters().vector() << std::endl;
}

void BsDstarTauNuNtuplizer::printout(const RefCountedKinematicTree& myTree)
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
