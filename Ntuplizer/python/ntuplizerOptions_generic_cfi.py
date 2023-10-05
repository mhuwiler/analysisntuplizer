import FWCore.ParameterSet.Config as cms

config = dict()

#--------- general ----------#

#--------- Set Just one to true ----------#
config["SAMPLE"] = "data"
isMC = (not ("data" in config["SAMPLE"]))
#-----------------------------------------#

#--------- For D0 and Dstar ----------#
config["DZCUT"] = 0.12 # this is fixed !!
config["FSIGCUT"] = 3
config["VPROBCUT"] = 0.1
config["useGenDstar"] = False
config["D0MassWindow"] = 0.04
config["DstarMassWindow"] = 0.03
#--------- For taus ----------#
config["USEDNN"] = False # Deprecated
config["DNNCUT"] = 0. #0.1443 #TODO: optimize # Deprecated 
config["FSIGCUTTAU"] = 1
config["VPROBCUTTAU"] = 0.05
config["TAU_CHARGE"] = 1
#--------- General ----------#
config["verbosity"] = 1
config["wrongSign"] = False


config["USEJSON"] = True #not (config["RUNONMC"])
config["JSONFILE"] = "JSON/Cert_314472-325175_13TeV_Legacy2018_Collisions18_JSON.txt" # data 2018 # TODO: update
# JSON/Cert_314472-325175_13TeV_Legacy2018_Collisions18_JSON_MuonPhys.txt
config["USENOHF"] = False # TODO: drop


#--------- basic sequences ----------#
config["DOGENPARTICLES"] = (True and isMC) # TODO: Why true and ?
config["DOGENEVENT"] = (True and isMC)
config["DOPILEUP"] = (True and isMC)
config["DOVERTICES"] = True
config["DOMISSINGET"] = True
config["DOCUTFLOW"] = True

# TODO: cleanup this 
config["DOJPSIMU"] = False
config["DOJPSITAU"] = False
config["DOBSTAUTAU"] = False
config["DOBSTAUTAUFH"] = False
config["DOBSTAUTAUFH_mr"] = False # mass regression
config["DOBSDSTARTAUNU"] = True
config["ISTRUTH"] = False

config["DOGENHIST"] = (True and isMC);


config["DNNFILE"] = "data/DNN/RDFirst/DUMMY" #"data/DNN/BcJPsi/DUMMY"
config["DNNFILE_PERPF"] = "data/DNN/RDFirst/DUMMY" #"data/DNN/BcJPsi/TAU_UL18/DUMMY"
config["DNNFILE_PEREVT"] = "data/DNN/BcJPsi/TAU_class/DUMMY" #"data/DNN/BcJPsi/TAU_class/DUMMY"
config["BWEIGHTFILE"] = "data/BWEIGHT/decay_weight.root"


#--------- JEC ----------#

config["CORRMETONTHEFLY"] = False  # at the moment JEC available just for MC Fall17

