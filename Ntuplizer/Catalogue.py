
#!/usr/bin/env python


class Sample: 
	def __init__(self, fileCollection, splitting, genmatchscheme, GT="something"): 
		if (isinstance(fileCollection, list)): 
			self.FILES = fileCollection
		elif (isinstance(fileCollection, Sample)): 
			self.FILES = fileCollection.FILES
		else: 
			print "ERROR: Constructor requires either another Sample or a list of files."
		self.splitting = splitting
		self.genmatchscheme = genmatchscheme
		self.GT = GT
		
	def __add__(self, other): 
		if (isinstance(other, Sample)): 
			assert(other.GT == self.GT)
			self.FILES += other.FILES
		elif (isinstance(other, list)): 
			self.FILES += other
		else: 
			print "ERROR: Operator + requires either another Sample or a list of files."
		return self

# Signal MC productions
import FirstProductionB0
SignalB0First = FirstProductionB0.FILES
import SecondProductionB0
SignalB0Second = SecondProductionB0.FILES
import FirstProductionB0bar
SignalB0bar = FirstProductionB0bar.FILES

import ProductionOfficialRequestSample
import ProductionOfficialReleaseAndSample
import ProductionSignalStefanosNo1
import ProductionOfficialReleaseAndSample_No2
import ProductionOfficialReleaseAndSample_small_1
import OfficialRequest
import OfficialRequestSmall # First 10 files from OfficialRequest.py
SignalSampleRelease = ProductionOfficialReleaseAndSample.FILES + ProductionSignalStefanosNo1.FILES + ProductionOfficialReleaseAndSample_No2.FILES + ProductionOfficialReleaseAndSample_small_1.FILES

SignalOldSample = ProductionOfficialReleaseAndSample.FILES

SignalOfficialProd = OfficialRequest.FILES

SignalInclusive = SignalOfficialProd + SignalSampleRelease + ProductionOfficialRequestSample.FILES

SignalOfficialProdSample = OfficialRequest.FILES

# Feb 2022 private production campaign 
import MCprod.PrivateProdMH1 as pp1
import MCprod.PrivateProdMH2_newfilter as pp2
import MCprod.PrivateProdSL1 as pp3
import MCprod.PrivateProdSA1 as pp4
import MCprod.PrivateProdSA2 as pp5
import MCprod.PrivateProdLN1 as pp6
import MCprod.PrivateProdMH3 as pp7
import MCprod.PrivateProdMH4 as pp8

PrivateProd = pp1.FILES + pp2.FILES + pp3.FILES + pp4.FILES + pp5.FILES + pp6.FILES + pp7.FILES + pp8.FILES

import MCprod.ProdOfficialMC50M as official50M

SignalOfficialProd50M = official50M.FILES

import MCprod.SignalOfficialMCTopUp as officialTopUp100M

SignalOfficialProd100M = officialTopUp100M.FILES # This is the top up of 100M without neutrino eta restriction

# What we actually want to do is use half of it together with the first prod (eta rerstricted) for training and half of it for validation 
import MCprod.SignalOfficialMCTopUp_part1 as officialTopUppart1 # divided into the following two subsets
import MCprod.SignalOfficialMCTopUp_part2 as officialTopUppart2
import MCprod.SignalOfficialMCTopUp_part1_train as officialTopUppart1train
import MCprod.SignalOfficialMCTopUp_part1_test as officialTopUppart1test
import MCprod.ProdOfficialMC50M_train as official50Mtrain
import MCprod.ProdOfficialMC50M_test as official50Mtest

SignalOfficialProdTrain = official50Mtrain.FILES + officialTopUppart1train.FILES #official50M.FILES + officialTopUppart1.FILES
SignalOfficialProdTest = official50Mtest.FILES + officialTopUppart1test.FILES
SignalOfficialProdSample = officialTopUppart2.FILES


# Restricted phase space for NN training 
import MCprod.PrivateProdTightAL1 as rps1
import MCprod.PrivateProdTightAL2 as rps2
import MCprod.PrivateProdTightAL3 as rps3

SignalRestrictedPhasespace = rps1.FILES + rps2.FILES + rps3.FILES

# Corrected neutrino eta
import MCprod.PrivateProdNeutrinoAL1 as nueta1
import MCprod.PrivateProdNeutrinoAL2 as nueta2
import MCprod.PrivateProdNeutrinoAL3 as nueta3

SignalNeutrinoEta = nueta1.FILES + nueta2.FILES + nueta3.FILES

# Backgroundproductions
import ProductionDstarDsFirstSample
BackgroundDsDstar = ProductionDstarDsFirstSample.FILES

## Background samples 

# DstarDsIncl
import MCprod.PrivateProdDstarDsInclMH1 as DstarDs1f
import MCprod.PrivateProdDstarDsInclSL1 as DstarDs2
import MCprod.PrivateProdDstarDsInclMH2 as DstarDs3
import MCprod.PrivateProdDstarDsInclSL2 as DstarDs4
# With updated Br and FF from Belle II DEC file 
#import MCprod.PrivateProdDstarDsInclBelle1 as DstarDsNew1
import MCprod.PrivateProdDstarDsInclBelle1 as DstarDsNew1
import MCprod.PrivateProdDstarDsInclBelle2 as DstarDsNew2
import MCprod.PrivateProdDstarDsInclBelle3 as DstarDsNew3
import MCprod.PrivateProdDstarDsInclNewFilter as DstarDsFilter
import MCprod.PrivateProdDstarDsInclNewFilter2 as DstarDsFilter2
import MCprod.PrivateProdDstarDsInclNewFragOldFilter as DstarDsLegacy
import MCprod.PrivateProdDstarDsInclNewFragOldFilter2 as DstarDsLegacy2
import MCprod.PrivateProdDstarDsInclNewFilter3 as DstarDsFilter3
import MCprod.PrivateProdDstarDsInclNewFilter4 as DstarDsFilter4
import MCprod.PrivateProdDstarDsInclNewFilter5 as DstarDsFilter5
import MCprod.PrivateProdDstarDsInclNewFilter6 as DstarDsFilter6
import MCprod.PrivateProdDstarDsInclOldFrag as DstarDsFrag
import MCprod.PrivateProdDstarDsInclOldFragNewFilter as DstarDsFragFilter


BackgroundDstarDsInclOld = DstarDsNew2.FILES #DstarDs1f.FILES + DstarDs2.FILES + DstarDs3.FILES + DstarDs4.FILES


# DstarDsEtaPi
import MCprod.BkgDstarDsEtaRhoMH1 as BkgDstarDsEtaRhoMH1

BackgroundDstarDsEtaRho = BkgDstarDsEtaRhoMH1.FILES

import MCprod.PrivateProdDstarDsEtaPiPrelimLargeMH as BkgDstarDsEtaRhoNoMuFilterPrelimLarge
import MCprod.PrivateProdDstarDsEtaPiPrelimSmallGroupedMH as BkgDstarDsEtaRhoNoMuFilterPrelimSmall

BackgroundDstarDsEtaRhoNoMuFilter = BkgDstarDsEtaRhoNoMuFilterPrelimLarge.FILES + BkgDstarDsEtaRhoNoMuFilterPrelimSmall.FILES


# DstarDsstarIncl
import MCprod.PrivateProdDstarDsstarInclMH1 as DstarDsstar1
import MCprod.PrivateProdDstarDsstarInclBJK1 as DstarDsstar2
# With updated Br and FF from Belle II DEC file 
import MCprod.PrivateProdDstarDsstarInclBelle1 as DstarDsstarNew1
import MCprod.PrivateProdDstarDsstarInclBelle2 as DstarDsstarNew2
import MCprod.PrivateProdDstarDsstarInclNewFilter as DstarDsstarFilter
import MCprod.PrivateProdB0DstarDsstarInclEffCalc as B0DstarDsstarIncl

BackgroundDstarDsstarInclOld = DstarDsstar1.FILES + DstarDsstar2.FILES


# DstarDs1Incl
import MCprod.PrivateProdDstarDs1Incl as DstarDs1
import MCprod.PrivateProdDstarDs1InclNewFilter as DstarDs1NewFilter1
import MCprod.PrivateProdDstarDs1InclNewFilter2 as DstarDs1NewFilter2

BackgroundDstarDs1Incl = DstarDs1NewFilter1.FILES + DstarDs1NewFilter2.FILES #DstarDs1.FILES


# Dstar3piNonres
import MCprod.PrivateProdDstar3piNonresMH1 as Dstar3pi1

BackgroundDstar3piNonres = Dstar3pi1.FILES


# Dstara1
import MCprod.PrivateProdDstara1PrelimSmall as Dstara1small 
import MCprod.PrivateProdDstara1PrelimSmall2 as Dstara1small2 
import MCprod.PrivateProdDstara1PrelimLarge as Dstara1large 
import MCprod.PrivateProdDstara1PrelimLarge2 as Dstara1large2 
import MCprod.PrivateProdDstara1PrelimLarge3 as Dstara1large3 
import MCprod.PrivateProdDstara1PrelimLarge4 as Dstara1large4 
import MCprod.PrivateProdDstara1NewFilter as Dstara1Filter1

BackgroundDstara1 = Dstara1small.FILES + Dstara1small2.FILES + Dstara1large.FILES + Dstara1large2.FILES + Dstara1large3.FILES + Dstara1large4.FILES


# DstarDs0star
import MCprod.PrivateProdDstarDs0starIncl as DstarDs0star1
import MCprod.PrivateProdDstarDs0starIncl2 as DstarDs0star2

BackgroundDstarDs0star = DstarDs0star2.FILES #DstarDs0star1.FILES


# DstarDsX 
import MCprod.PrivateProdDstarDsXIncl1 as DstarDsX1
import MCprod.PrivateProdBtoDstarXcIncl as DstarXc

BackgroundDstarDsXIncl = DstarXc.FILES #DstarDsX1.FILES


# BsDstarX 
import MCprod.PrivateProdBsIncl as BsIncl
import MCprod.PrivateProdBsInclNoLep as BsInclNoLep
import MCprod.PrivateProdBsDDMix as BsDDIncl
import MCprod.PrivateProdBsDDMix2 as BsDDIncl2
import MCprod.PrivateProdBsDDMix3 as BsDDIncl3
import MCprod.PrivateProdBsDDMix4 as BsDDIncl4
import MCprod.PrivateProdBsDDMix5 as BsDDIncl5
import MCprod.PrivateProdBsDDMix6 as BsDDIncl6
import MCprod.PrivateProdBsDDMix7 as BsDDIncl7

BackgroundBsIncl = BsDDIncl3.FILES + BsDDIncl4.FILES + BsDDIncl5.FILES + BsDDIncl6.FILES + BsDDIncl7.FILES #BsDDIncl.FILES + BsDDIncl2.FILES


# BuDstarXc 
import MCprod.PrivateProdBuDXcIncl as BuDXc1
import MCprod.PrivateProdBuDXcIncl2 as BuDXc2
import MCprod.PrivateProdBuDXcIncl3 as BuDXc3
import MCprod.PrivateProdBuDXcIncl4 as BuDXc4
import MCprod.PrivateProdBuDXcInclNewFilter as BuDXcFilter1


BackgroundBuDXcIncl = BuDXcFilter1.FILES #BuDXc3.FILES + BuDXc4.FILES #uDXc1.FILES + BuDXc2.FILES


import MCprod.PrivateProdB0DDXIncl as B0DD

BackgroundB0DD = B0DD.FILES


# Inclusive backgrounds 

import MCprod.PrivateProdFullInclusive as FullIncl1
import MCprod.PrivateProdFullInclusiveTight as FullInclTight
import MCprod.PrivateProdFullInclusiveUpdated as FullInclUpdate

BackgroundFullInclusive = FullIncl1.FILES
BackgroundFullInclusiveTight = FullInclTight.FILES

BackgroundFullInclusiveUpdate = FullInclUpdate.FILES


import InclusiveMuMCfiles as InclusiveMu

BackgroundInclusive = InclusiveMu.FILES

# ---- New campaign ------

import MCprod.PrivateProdB0DstarDsInclEffCalc as B0DstarDsIncl

import MCprod.PrivateProdB0DstarDsDalitz as B0DstarDsDalitz

import OfficialMC.B0toDstarDsFiles as OfficialDstarDs

BackgroundB0toDstarDsIncl =  B0DstarDsIncl.FILES 

OfficialB0toDstarDsIncl = OfficialDstarDs.FILES

BackgroundDstarDsDalitz = B0DstarDsDalitz.FILES

import MCprod.PrivateProdB0DstarDsstarInclEffCalc as B0DstarDsstarIncl

import OfficialMC.B0toDstarDsstarFiles as OfficialDstarDs

BackgroundB0toDstarDsstarIncl = B0DstarDsstarIncl.FILES

OfficialB0toDstarDsstarIncl = OfficialDstarDs.FILES



import MCprod.PrivateProdB0toDstarDs1InclNewFrag as B0toDstarDs1Incl1

import OfficialMC.B0toDstarDs1Files as OfficialDstarDs1

BackgroundB0toDstarDs1 = B0toDstarDs1Incl1.FILES

OfficialB0toDstarDs1 = OfficialDstarDs1.FILES


import MCprod.PrivateProdB0toDstarDs0starNewFrag as B0toDstarDs0star1

BackgroundB0toDstarDs0star = B0toDstarDs0star1.FILES


import MCprod.PrivateProdB0toDstarDIncl as B0toDstarDIncl1

BackgroundB0toDstarDIncl = B0toDstarDIncl1.FILES


import MCprod.PrivateProdB0toDstarD0Kstar as B0toDstarD0Kstar1

BackgroundB0toDstarD0Kstar = B0toDstarD0Kstar1.FILES 


import MCprod.PrivateProdB0toDstarD0KNewFrag as B0toDstarD0K1

import OfficialMC.B0toDstarD0KFiles as OfficialDstarD0K

BackgroundB0toDstarD0K = B0toDstarD0K1.FILES 

OfficialB0toDstarD0K = OfficialDstarD0K.FILES


import MCprod.PrivateProdB0toDstarDsX as B0toDstarDsX1

BackgroundB0toDstarDsX = B0toDstarDsX1.FILES


import MCprod.PrivateProdBstoDDMixInclusiveLatestFilter as BstoDDMix1

BackgroundBstoDDMix = BstoDDMix1.FILES


import MCprod.PrivateProdButoDstarXcInclNewFrag as ButoDstarXc1

BackgroundButoDstarXc = ButoDstarXc1.FILES


import MCprod.PrivateProdButoDstarDK as ButoDstarDK1

BackgroundButoDstarDK = ButoDstarDK1.FILES


import MCprod.PrivateProdB0toDstar3piNewFrag as B0toDstar3pi1

BackgroundB0toDstar3pi = B0toDstar3pi1.FILES


import MCprod.PrivateProdB0toDstar3pipi0 as B0toDstar3pipi0

BackgroundB0toDstar3pipi0 = B0toDstar3pipi0.FILES


import MCprod.LocalPrivateProdB0toDstar3piAlternative as B0toDstar3piAlternative

BackgroundB0toDstar3piAlternative = B0toDstar3piAlternative.FILES


import MCprod.PrivateProdB0toDstar5pi as B0toDstar5pi1

BackgroundB0toDstar5pi = B0toDstar5pi1.FILES


import MCprod.PrivateProdB0toDstarKpipi as B0toDstarKpipi
import MCprod.PrivateProdB0toDstarKpipilocal as B0toDstarKpipilocal

BackgroundB0toDstarKpipi = B0toDstarKpipi.FILES + B0toDstarKpipilocal.FILES


import MCprod.PrivateProdB0toDstarKKstar as B0toDstarKKstar

BackgroundB0toDstarKKstar = B0toDstarKKstar.FILES


import MCprod.PrivateProdB0toDstarRho0pi as B0toDstarRho0pi
import MCprod.PrivateProdB0toDstarRho0pisecond as B0toDstarRho0pisecond
import MCprod.PrivateProdB0toDstarRho0pifirst as B0toDstarRho0pifirst

BackgroundB0toDstarRho0pi = B0toDstarRho0pi.FILES # + B0toDstarRho0pisecond.FILES + B0toDstarRho0pifirst.FILES


import MCprod.PrivateProdButoDstarpipipipi0 as ButoDstarpipipipi0

BackgroundButoDstarpipipipi0 = ButoDstarpipipipi0.FILES


import MCprod.PrivateProdButoDstarpipipi as ButoDstarpipipi

BackgroundButoDstarpipipi = ButoDstarpipipi.FILES


import MCprod.PrivateProdButoDstarpipipi0 as ButoDstarpipipi0

BackgroundButoDstarpipipi0 = ButoDstarpipipi0.FILES


# data 
import ParkingBPH1Run2018DUL as PakringULD1

dataD1 = PakringULD1.FILES


#Official prod
import MCprod.B0toDstarDsFiles as B0toDstarDsOfficial
import MCprod.B0toDstarDsstarFiles as B0toDstarDsstarOfficial
import MCprod.B0toDstarD0KFiles as B0toDstarD0KOfficial
import MCprod.B0toDstarDs1Files as B0toDstarDs1Official
import MCprod.B0toDstarInclusive as B0toDstarX




samples = {
	"Sig": Sample(SignalOfficialProdSample, 20, "Sig", "106X_upgrade2018_realistic_v16_L1v1"),
	"SigTest": Sample(SignalOfficialProdTrain, 20, "Sig", "106X_upgrade2018_realistic_v16_L1v1"),
	"SigTrain": Sample(SignalOfficialProdTrain, 20, "Sig", "106X_upgrade2018_realistic_v16_L1v1"),  
	"SigPart": Sample(SignalOfficialProdSample, 5, "mcpart", "106X_upgrade2018_realistic_v16_L1v1"),
	"BkgDstarDs": Sample(BackgroundDstarDsInclOld, 100, "B0toDstarDs"), 
	"BkgDstarDsPart": Sample(BackgroundDstarDsInclOld, 1000, "mcpart"), 
	"BkgDstarDsstar": Sample(BackgroundDstarDsstarInclOld, 250, "B0toDstarDsstar"), 
	"BkgDstarDsstarPart": Sample(BackgroundDstarDsstarInclOld, 250, "mcpart"), 
	"BkgDstarDs1": Sample(BackgroundDstarDs1Incl, 1000, "B0toDstarDs"), 
	"BkgDstarDs1Part": Sample(BackgroundDstarDs1Incl, 1000, "mcpart"), 
	"BkgDstar3pi": Sample(BackgroundDstar3piNonres, 50, "mcpart"), 
	"BkgDstarDsEtaRho": Sample(BackgroundDstarDsEtaRho, 250, "BB0toDstarDs"), 
	"BkgDstarDsEtaRhoNoMuFilter": Sample(BackgroundDstarDsEtaRho, 250, "B0toDstarDs"), 
	"data": Sample(rps1.FILES, 5, "data"),  
	"SigOld": Sample(SignalOfficialProd50M, 15, "Sig"),  
	"SigOldPart": Sample(SignalOfficialProd50M, 5, "mcpart"),
	"BkgDstara1": Sample(BackgroundDstara1, 250, "B0toDstara1"), 
	"BkgDstara1Part": Sample(BackgroundDstara1, 250, "mcpart"), 
	"dataD1": Sample(dataD1, 2, "data"), 
	#"BkgDstarDs0star": Sample(BackgroundDstarDs0starIncl, 250, "B0toDstarDs"), 
	"BkgDstarDsX": Sample(BackgroundDstarDsXIncl, 250, "B0toDstarDs"), 
	"BkgBsIncl": Sample(BackgroundBsIncl, 250, "mcpart"), 
	"BkgBsDD": Sample(BackgroundBsIncl, 1000, "mcpart"), 
	"BkgBuDXc": Sample(BackgroundBuDXcIncl, 100, "mcpart"), 
	"BkgB0DD": Sample(BackgroundB0DD, 100, "mcpart"), 
	"BkgDstarDsDalitz": Sample(BackgroundDstarDsDalitz, 100, "B0toDstarDs"), 
	"FullIncl": Sample(BackgroundFullInclusiveUpdate, 250, "mcpart", "106X_upgrade2018_realistic_v16_L1v1"), 
	"BkgIncl": Sample(BackgroundInclusive, 10, "mcpart"), # 106X_dataRun2_v32
	# ---- New campaign ---- 
	"data": Sample(dataD1, 1, "data", "106X_dataRun2_v35"), # For automatic global tag fetching 
	"B0toDstarDs": Sample(BackgroundB0toDstarDsIncl, 3000, "B0toDstarDs", "106X_upgrade2018_realistic_v16_L1v1"), 
	"B0toDstarDsstar": Sample(BackgroundB0toDstarDsstarIncl, 2500, "B0toDstarDsstar", "106X_upgrade2018_realistic_v16_L1v1"), 
	"B0toDstara1": Sample(BackgroundDstara1, 2500, "B0toDstara1", "106X_upgrade2018_realistic_v16_L1v1"), 
	"B0toDstarDs1": Sample(BackgroundB0toDstarDs1, 2500, "B0toDstarDs1", "106X_upgrade2018_realistic_v16_L1v1"), 
	"B0toDstarDs0star": Sample(BackgroundB0toDstarDs0star, 2500, "B0toDstarDs0star", "106X_upgrade2018_realistic_v16_L1v1"), 
	"B0toDstarD": Sample(BackgroundB0toDstarDIncl, 1000, "B0toDstarD", "106X_upgrade2018_realistic_v16_L1v1"), 
	"B0toDstarD0K": Sample(BackgroundB0toDstarD0K, 1000, "B0toDstarD0", "106X_upgrade2018_realistic_v16_L1v1"), 
	"B0toDstarD0Kstar": Sample(BackgroundB0toDstarD0Kstar, 1000, "B0toDstarD0", "106X_upgrade2018_realistic_v16_L1v1"),
	"B0toDstarDsX": Sample(BackgroundB0toDstarDsX, 100, "B0toDstarDs", "106X_upgrade2018_realistic_v16_L1v1"),
	"BstoDD": Sample(BackgroundBstoDDMix, 200, "BstoDD", "106X_upgrade2018_realistic_v16_L1v1"),
	"ButoDstarXc": Sample(BackgroundButoDstarXc, 2000, "ButoDstarD", "106X_upgrade2018_realistic_v16_L1v1"),
	"ButoDstarDK": Sample(BackgroundButoDstarDK, 2000, "ButoDstarD", "106X_upgrade2018_realistic_v16_L1v1"),
	"B0toDstar3pi": Sample(BackgroundB0toDstar3pi, 2000, "B0toDstar3pi", "106X_upgrade2018_realistic_v16_L1v1"), 
	"B0toDstar3pipi0": Sample(BackgroundB0toDstar3pipi0, 1000, "B0toDstar3pi", "106X_upgrade2018_realistic_v16_L1v1"), 
	"B0toDstar5pi": Sample(BackgroundB0toDstar5pi, 2000, "B0toDstar3pi", "106X_upgrade2018_realistic_v16_L1v1"), 
	"B0toDstarKpipi": Sample(BackgroundB0toDstarKpipi, 2000, "B0toDstar3pi", "106X_upgrade2018_realistic_v16_L1v1"), 
	"B0toDstarKKstar": Sample(BackgroundB0toDstarKKstar, 2000, "B0toDstarKKstar", "106X_upgrade2018_realistic_v16_L1v1"), 
	"B0toDstarrho0pi": Sample(BackgroundB0toDstarRho0pi, 2000, "B0toDstarrho0pi", "106X_upgrade2018_realistic_v16_L1v1"), 
	"ButoDstarpipipipi0": Sample(BackgroundButoDstarpipipipi0, 200, "B0toDstar3pi", "106X_upgrade2018_realistic_v16_L1v1"), 
	"ButoDstarpipipi": Sample(BackgroundButoDstarpipipi, 500, "B0toDstar3pi", "106X_upgrade2018_realistic_v16_L1v1"), 
	"ButoDstarpipipi0": Sample(BackgroundButoDstarpipipi0, 200, "B0toDstar3pi", "106X_upgrade2018_realistic_v16_L1v1"), 
	"B0toDstarDsOfficial": Sample(B0toDstarDsOfficial.FILES, 30, "B0toDstarDs", "106X_upgrade2018_realistic_v4"), 
	"B0toDstarDsstarOfficial": Sample(B0toDstarDsstarOfficial.FILES, 40, "B0toDstarDsstar", "106X_upgrade2018_realistic_v16_L1v1"), 
	"B0toDstarD0KOfficial": Sample(B0toDstarD0KOfficial.FILES, 50, "B0toDstarD0", "106X_upgrade2018_realistic_v16_L1v1"), 
	"B0toDstarDs1Official": Sample(B0toDstarDs1Official.FILES, 20, "B0toDstarDs1", "106X_upgrade2018_realistic_v16_L1v1"), 
	"B0toDstarXOfficial": Sample(B0toDstarX.FILES, 10, "B0toDD", "106X_upgrade2018_realistic_v16_L1v1"), 
	"CentralB0toDstarDs": Sample(OfficialB0toDstarDsIncl, 200, "B0toDstarDs", "106X_upgrade2018_realistic_v16_L1v1"), 
	"CentralB0toDstarDsstar": Sample(OfficialB0toDstarDsstarIncl, 200, "B0toDstarDsstar", "106X_upgrade2018_realistic_v16_L1v1"), 
	"CentralB0toDstarDs1": Sample(OfficialB0toDstarDs1, 200, "B0toDstarDs1", "106X_upgrade2018_realistic_v16_L1v1"), 
	"CentralB0toDstarD0K": Sample(OfficialB0toDstarD0K, 100, "B0toDstarD0", "106X_upgrade2018_realistic_v16_L1v1"), 
}


