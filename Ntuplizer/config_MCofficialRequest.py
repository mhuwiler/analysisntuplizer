#cmsRun  config_generic_opt_skimmed.py  RunPeriod="Fall17" # for MC
#cmsRun  config_generic_opt_skimmed.py  RunPeriod="Run2017B" # for Data from 2017
#cmsRun  config_generic_opt_skimmed.py  RunPeriod="Run2018B" # for Data from 2018
#cmsRun  config_generic_opt_skimmed.py  RunPeriod="Autumn18" # for MC from 2018
#cmsRun  config_generic_opt_skimmed.py  RunPeriod="Summer16" # for MC from 2016


###### Process initialization ##########

import FWCore.ParameterSet.Config as cms

process = cms.Process("Ntuple")

process.load("Configuration.StandardSequences.MagneticField_cff")
process.load('Configuration.Geometry.GeometryRecoDB_cff')

process.load("SimGeneral.HepPDTESSource.pythiapdt_cfi")


####### Config parser ##########

from FWCore.ParameterSet.VarParsing import VarParsing

options = VarParsing ('analysis')

options.register('outfilename', default="flatTuple.root", mult=VarParsing.multiplicity.singleton, mytype=VarParsing.varType.string)
options.register('sample', default="Sig", mult=VarParsing.multiplicity.singleton, mytype=VarParsing.varType.string)
options.register('genmatch', default="true", mult=VarParsing.multiplicity.singleton, mytype=VarParsing.varType.bool)
options.register('N', default=-1, mult=VarParsing.multiplicity.singleton, mytype=VarParsing.varType.int)
options.register('nThreads', default=4, mult=VarParsing.multiplicity.singleton, mytype=VarParsing.varType.int)
options.register('wrongsign', default=False, mult=VarParsing.multiplicity.singleton, mytype=VarParsing.varType.bool)
options.register( 'RunPeriod',
                  '',
                  VarParsing.multiplicity.singleton, # singleton or list
                  VarParsing.varType.string,          # string, int, or float
                  "RunNumber (Default Run2017B)")

options.register( 'runUpToEarlyF',
                  'false',
                  VarParsing.multiplicity.singleton, # singleton or list                                                                                                                                 
                  VarParsing.varType.bool,          # string, int, or float                                                                                                                        
                  "false")# https://twiki.cern.ch/twiki/bin/view/CMSPublic/SWGuideAboutPythonConfigFile
options.register('min', default=-999, mult=VarParsing.multiplicity.singleton, mytype=VarParsing.varType.int)
options.register('max', default=-999, mult=VarParsing.multiplicity.singleton, mytype=VarParsing.varType.int)
options.register('filelist', default=[], mult=VarParsing.multiplicity.list, mytype=VarParsing.varType.string)


if __name__ == "__main__": # Do this only if it is the main file (to prevent interference with options of caller)
  options.parseArguments()
####

print "Using options: "
print options 


process.TFileService = cms.Service("TFileService",
                                    fileName = cms.string(options.outfilename)
                                   )

#from EXOVVNtuplizerRunII.Ntuplizer.ntuplizerOptions_data_cfi import config
from EXOVVNtuplizerRunII.Ntuplizer.ntuplizerOptions_generic_cfi import config

config["SAMPLE"] = options.sample # Get from registry
config["USEDNN"] = False
config["useGenDstar"] = False

isMC = bool(options.genmatch) #False #(not ("data" in config["SAMPLE"]))
wrongSign = bool(options.wrongsign)
config["USEJSON"] = False # Otherwise no MC event gets processed 
print "Flag isMC: {}".format(isMC)
config["wrongSign"] = wrongSign 
print "WS: {}".format(wrongSign)

# change from its original value
#config["DZCUT"] = 0.25
#config["FSIGCUT"] = 3
#config["VPROBCUT"] = 0.1
#config["DNNCUT"] = 0.2


#options.maxEvents = -1 #100000
#options.maxEvents = -1

#data file
     
#options.inputFiles ='file:/work/pmatorra/JpsiAnalysis/2018/CMSSW_10_2_10/src/EXOVVNtuplizerRunII/Ntuplizer/miniAOD_99.root'
#options.inputFiles = '/store/user/cgalloni/BJpsiX_MuMu_230819/Autumn18_10_2_9_miniAOD/190823_131752/0000/miniAOD_57.root'
#options.inputFiles = '/store/user/cgalloni/BcJpsiMuNu_020519/Fall18_10_2_9-MINIAODSIM_noDuplCheck/190506_100026/0000/miniAOD_99.root'
#options.inputFiles = '/store/mc/RunIIAutumn18MiniAOD/BuToKJpsi_ToMuMu_probefilter_SoftQCDnonD_TuneCP5_13TeV-pythia8-evtgen/MINIAODSIM/PUPoissonAve20_BParking_102X_upgrade2018_realistic_v15-v2/120000/FDD42175-87DC-D648-860B-F240C5E2CB91.root'
#options.inputFiles ='/store/user/cgalloni/BJpsiX_MuMu_270819/Autumn18_10_2_9_miniAOD/190827_143312/0005/miniAOD_5000.root'
#options.inputFiles = '/store/user/cgalloni/BcJpsiTauNu_020519/Fall18_10_2_9-MINIAODSIM_noDuplCheck_020519/190505_141436/0000/miniAOD_99.root'
#options.inputFiles = '/BcToJPsiTauNu_TuneCP5_13TeV-bcvegpy2-pythia8-evtgen/RunIIAutumn18MiniAOD-102X_upgrade2018_realistic_v15-v1/MINIAODSIM'
#options.inputFiles = '/store/mc/RunIIAutumn18MiniAOD/BsToTauTau_MuFilter_SoftQCDnonD_TuneCP5_13TeV-pythia8-evtgen/MINIAODSIM/PUPoissonAve20_BParking_102X_upgrade2018_realistic_v15-v1/280000/FD3C4F1A-A2ED-AE43-A68E-76E59838E891.root'
#options.inputFiles = '/store/mc/RunIIAutumn18MiniAOD/BsToTauTau_MuFilter_SoftQCDnonD_TuneCP5_13TeV-pythia8-evtgen/MINIAODSIM/PUPoissonAve20_BParking_102X_upgrade2018_realistic_v15-v1/130000/8FBE3385-2FB7-D641-9E58-D9EA5C5D4224.root'
#options.inputFiles = 'file:/scratch/ytakahas/E342DC18-5142-1545-B077-D4405CE0BF05.root'

#import DASToole.Dataset as Dataset
import BtoDstarTauNuMCfilesSecond
import BtoDstarTauNuMCfilesSecondLarge
import FirstProductionB0bar
import ProductionOfficialRequestSample
import ProductionOfficialReleaseAndSample
import ProductionDstarDsFirstSample
import Catalogue
#import BsTauTauMCfiles

sample = Catalogue.samples[config["SAMPLE"]]
files = sample.FILES #Catalogue.PrivateProd Catalogue.SignalOldSample # Setting multiple times actually appends to options 
print files

if (len(options.filelist)!=0): 
  options.inputFiles = options.filelist

else: 
  if not ((options.min == -999) or (options.max == -999)): 
    numfiles = len(files)
    assert(options.min < numfiles), "ERROR: chunk of files out of range! You requested to process files {} to {} out of {} files.".format(options.min, options.max, numfiles)
    maxidx = options.max+1 if (options.max+1 < numfiles) else numfiles # Last value in range not visited
    print "Runing on files {} to {}.".format(options.min, maxidx)
    #if (options.min == maxidx): maxidx+=1 # Dirty hack to fix single file case 
    options.inputFiles = [files[i] for i in range(options.min, maxidx)]
    options.N = -1
    #print options.inputFiles 

  else: 
    options.inputFiles = files
    

process.options  = cms.untracked.PSet( 
                     wantSummary = cms.untracked.bool(True),
                     SkipEvent = cms.untracked.vstring('ProductNotFound'),
                     allowUnscheduled = cms.untracked.bool(True),
                     )

process.options.numberOfThreads=cms.untracked.uint32(options.nThreads)

process.maxEvents = cms.untracked.PSet( 
  input = cms.untracked.int32(options.N) 
  #output = cms.untracked.int32(10000) 
)

if isMC:
  process.source = cms.Source("PoolSource",
                              fileNames = cms.untracked.vstring(options.inputFiles),
                              skipBadFiles = cms.untracked.bool(True), 
#                              eventsToProcess = cms.untracked.VEventRange('1:417:334860'),
                              duplicateCheckMode = cms.untracked.string("noDuplicateCheck"),                              
                              ) 
else:                    
  process.source = cms.Source("PoolSource",
                              fileNames = cms.untracked.vstring(options.inputFiles),
                              skipBadFiles = cms.untracked.bool(True), 
                              duplicateCheckMode = cms.untracked.string("noDuplicateCheck"),
                              ) 

print " process source filenames %s" %(process.source) 
######## Sequence settings ##########

hltFiltersProcessName = 'RECO'
if isMC or config["JSONFILE"].find('reMiniAOD') != -1:
  hltFiltersProcessName = 'PAT'

# ####### Logger ##########
process.load("FWCore.MessageLogger.MessageLogger_cfi")

process.MessageLogger.cerr.threshold = 'INFO'
process.MessageLogger.categories.append('Ntuple')
process.MessageLogger.cerr.INFO = cms.untracked.PSet(
    limit = cms.untracked.int32(1)
)

process.MessageLogger.cerr.FwkReport.reportEvery = 1000

####### Define conditions ##########
#process.load("Configuration.StandardSequences.FrontierConditions_GlobalTag_cff")

   
######### read JSON file for data ##########					                                                             
if (not(isMC) and config["USEJSON"]):

  import FWCore.PythonUtilities.LumiList as LumiList
  import FWCore.ParameterSet.Types as CfgTypes
  process.source.lumisToProcess = CfgTypes.untracked(CfgTypes.VLuminosityBlockRange())
  myLumis = LumiList.LumiList(filename = config["JSONFILE"]).getCMSSWString().split(',')
  process.source.lumisToProcess.extend(myLumis) 

  

####### Redo Jet clustering sequence ##########
betapar = cms.double(0.0)
fatjet_ptmin = 100.0

from RecoJets.Configuration.RecoPFJets_cff import *
from RecoJets.JetProducers.AnomalousCellParameters_cfi import *
from RecoJets.JetProducers.PFJetParameters_cfi import *

from PhysicsTools.PatAlgos.tools.helpers import *
pattask = getPatAlgosToolsTask(process)
                                                                                                          
process.chs = cms.EDFilter("CandPtrSelector",
  src = cms.InputTag('packedPFCandidates'),
  cut = cms.string('fromPV')
)

process.ak4PFJetsCHS = ak4PFJetsCHS.clone( src = 'chs' )
process.ak4PFJetsCHS.doAreaFastjet = True


from PhysicsTools.SelectorUtils.tools.vid_id_tools import *

####### Ntuplizer initialization ##########
jetsAK4 = "slimmedJets"


METS = "slimmedMETs"
METS_EGclean = "slimmedMETsEGClean"
METS_MEGclean = "slimmedMETsMuEGClean"
METS_uncorr = "slimmedMETsUncorrected" 

jecLevelsForMET = []

  
process.load('Configuration.StandardSequences.FrontierConditions_GlobalTag_condDBv2_cff')
from Configuration.AlCa.GlobalTag import GlobalTag


GT = '102X_upgrade2018_realistic_v18' #TODO: update GT

print "*************************************** GLOBAL TAG *************************************************" 
print GT
print "****************************************************************************************************" 

process.GlobalTag = GlobalTag(process.GlobalTag, GT)      			    

                                                                       
################## Ntuplizer ###################
process.ntuplizer = cms.EDAnalyzer("Ntuplizer",
    sample	      = cms.string(Catalogue.samples[config["SAMPLE"]].genmatchscheme),
    useDNN	      = cms.bool(config["USEDNN"]),
    doGenParticles    = cms.bool(config["DOGENPARTICLES"]),
    doGenEvent	      = cms.bool(config["DOGENEVENT"]),
    doPileUp	      = cms.bool(config["DOPILEUP"]),
    doCutFlow         = cms.bool(config["DOCUTFLOW"]),
    doVertices	      = cms.bool(config["DOVERTICES"]),
    doMissingEt       = cms.bool(config["DOMISSINGET"]),
    doGenHist         = cms.bool(config["DOGENHIST"]),
    dzcut             = cms.double(config['DZCUT']),
    fsigcut           = cms.double(config['FSIGCUT']),
    fsigcuttau           = cms.double(config['FSIGCUTTAU']),
    vprobcut          = cms.double(config['VPROBCUT']),
    vprobcuttau          = cms.double(config['VPROBCUTTAU']),
    dnncut            = cms.double(config['DNNCUT']),
    D0MassWindow      = cms.double(config["D0MassWindow"]), 
    DstarMassWindow   = cms.double(config["DstarMassWindow"]), 
    tau_charge        = cms.uint32(config['TAU_CHARGE']),
    wrongSign         = cms.bool(config["wrongSign"]), 
    useGenDstar       = cms.bool(config["useGenDstar"]), 
    dnnfile           = cms.string(config['DNNFILE_PERPF']),
    verbosity         = cms.uint32(config["verbosity"]),
    vertices = cms.InputTag("offlineSlimmedPrimaryVertices"),
    beamSpot = cms.InputTag("offlineBeamSpot"),
    taus = cms.InputTag("slimmedTaus"),
    muons = cms.InputTag("slimmedMuons"),
    electrons = cms.InputTag("slimmedElectrons"),
    #ebRecHits = cms.InputTag("reducedEgamma","reducedEBRecHits"),

#    eleHEEPId51Map = cms.InputTag("egmGsfElectronIDs:heepElectronID-HEEPV51"),
#    eleHEEPIdMap = cms.InputTag("egmGsfElectronIDs:heepElectronID-HEEPV60"),
#    eleVetoIdMap = cms.InputTag("egmGsfElectronIDs:cutBasedElectronID-Spring15-25ns-V1-standalone-veto"),
#    eleLooseIdMap = cms.InputTag("egmGsfElectronIDs:cutBasedElectronID-Spring15-25ns-V1-standalone-loose"),
#    eleMediumIdMap = cms.InputTag("egmGsfElectronIDs:cutBasedElectronID-Spring15-25ns-V1-standalone-medium"),
#    eleTightIdMap = cms.InputTag("egmGsfElectronIDs:cutBasedElectronID-Spring15-25ns-V1-standalone-tight"),

#    eleVetoIdMap = cms.InputTag("egmGsfElectronIDs:cutBasedElectronID-Fall17-94X-V1-veto"),
#    eleLooseIdMap = cms.InputTag("egmGsfElectronIDs:cutBasedElectronID-Fall17-94X-V1-loose"),
#    eleMediumIdMap = cms.InputTag("egmGsfElectronIDs:cutBasedElectronID-Fall17-94X-V1-medium"),
#    eleTightIdMap = cms.InputTag("egmGsfElectronIDs:cutBasedElectronID-Fall17-94X-V1-tight"),

#    eleHLTIdMap = cms.InputTag("egmGsfElectronIDs:cutBasedElectronHLTPreselection-Summer16-V1"), 
#    eleHEEPIdMap = cms.InputTag("egmGsfElectronIDs:heepElectronID-HEEPV70"),
                                   
#    eleMVAMediumIdMap = cms.InputTag("egmGsfElectronIDs:mvaEleID-Fall17-noIso-V1-wp90"),
#    eleMVATightIdMap  = cms.InputTag("egmGsfElectronIDs:mvaEleID-Fall17-noIso-V1-wp80"),
#    mvaValuesMap     = cms.InputTag("electronMVAValueMapProducer:ElectronMVAEstimatorRun2Fall17NoIsoV1Values"),
#    mvaCategoriesMap = cms.InputTag("electronMVAValueMapProducer:ElectronMVAEstimatorRun2Spring16GeneralPurposeV1Categories"),
    #dupCluster          = cms.InputTag("particleFlowEGammaGSFixed:dupECALClusters"),
    #hitsNotReplaced     = cms.InputTag("ecalMultiAndGSGlobalRecHitEB:hitsNotReplaced"),
    genparticles = cms.InputTag("prunedGenParticles"),
    gentaus = cms.InputTag("tauGenJets"),
    PUInfo = cms.InputTag("slimmedAddPileupInfo"),
    genEventInfo = cms.InputTag("generator"),
    externallheProducer = cms.InputTag("externalLHEProducer"),
    HLT = cms.InputTag("TriggerResults","","HLT"),
    triggerobjects = cms.InputTag("slimmedPatTrigger"),
    triggerprescales = cms.InputTag("patTrigger"),
    #noiseFilter = cms.InputTag('TriggerResults','', hltFiltersProcessName),

    packedpfcandidates = cms.InputTag('packedPFCandidates'),
    SecondaryVertices = cms.InputTag('slimmedSecondaryVertices'),
    losttrack = cms.InputTag('lostTracks'),

    # For MET ntuplizer
    mets = cms.InputTag(METS),
    jecpath = cms.string(''),
    corrMetPx = cms.string("+0.1166 + 0.0200*Nvtx"),
    corrMetPy = cms.string("+0.2764 - 0.1280*Nvtx"),
    jecAK4forMetCorr = cms.vstring( jecLevelsForMET ),
    mets_puppi = cms.InputTag("slimmedMETsPuppi"),
    mets_mva = cms.InputTag("MVAMET","MVAMET"),
    jetsForMetCorr = cms.InputTag(jetsAK4),
    rho = cms.InputTag("fixedGridRhoFastjetAll"),
)

process.load('RecoMET.METFilters.ecalBadCalibFilter_cfi')

"""
baddetEcallist = cms.vuint32(
    [872439604,872422825,872420274,872423218,
     872423215,872416066,872435036,872439336,
     872420273,872436907,872420147,872439731,
     872436657,872420397,872439732,872439339,
     872439603,872422436,872439861,872437051,
     872437052,872420649,872422436,872421950,
     872437185,872422564,872421566,872421695,
     872421955,872421567,872437184,872421951,
     872421694,872437056,872437057,872437313])


process.ecalBadCalibReducedMINIAODFilter = cms.EDFilter(
    "EcalBadCalibFilter",
    EcalRecHitSource = cms.InputTag("reducedEgamma:reducedEERecHits"),
    ecalMinEt        = cms.double(50.),
    baddetEcal    = baddetEcallist, 
    taggingMode = cms.bool(True),
    debug = cms.bool(True)#False
    )
"""




process.TransientTrackBuilderESProducer = cms.ESProducer("TransientTrackBuilderESProducer",
    ComponentName = cms.string('TransientTrackBuilder')
)

# TODO: disable this for speed
from Validation.Performance.IgProfInfo import customise
customise(process)


####### Final path ##########
process.p = cms.Path()

#process.p += process.ecalBadCalibReducedMINIAODFilter # TODO: keep? 

if isMC:
  process.load("PhysicsTools.JetMCAlgos.TauGenJets_cfi")
  process.tauGenJets.GenParticles = cms.InputTag('prunedGenParticles')
  process.p += process.tauGenJets


process.p += process.ntuplizer
process.p.associate(pattask)

print pattask

#  LocalWords:  tauIdMVAIsoDBoldDMwLT
