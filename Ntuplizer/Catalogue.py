#!/usr/bin/env python


class Sample(): 
	def __init__(self, fileCollection): 
		self.FILES = fileCollection

# Signal MC productions
import FirstProductionB0
SignalB0First = FirstProductionB0.FILES
import SecondProductionB0
SignalB0Second = SecondProductionB0.FILES
import FirstProductionB0bar
SignalB0bar = FirstProductionB0bar.FILES

import ProductionOfficialRequestSample
import ProductionOfficialReleaseAndSample
SignalSampleRelease = ProductionOfficialReleaseAndSample.FILES

SignalInclusive = SignalSampleRelease+ProductionOfficialRequestSample.FILES

# Backgroundproductions
import ProductionDstarDsFirstSample
BackgroundDsDstar = ProductionDstarDsFirstSample.FILES

