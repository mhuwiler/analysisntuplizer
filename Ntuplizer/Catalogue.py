#!/usr/bin/env python


class Sample: 
	def __init__(self, fileCollection): 
		if (isinstance(fileCollection, list)): 
			self.FILES = fileCollection
		elif (isinstance(fileCollection, Sample)): 
			self.FILES = fileCollection.FILES
		else: 
			print "ERROR: Constructor requires either another Sample or a list of files."
		
	def __add__(self, other): 
		if (isinstance(other, Sample)): 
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
SignalSampleRelease = Sample(ProductionOfficialReleaseAndSample.FILES)

SignalInclusive = SignalSampleRelease+Sample(ProductionOfficialRequestSample.FILES)

# Backgroundproductions
import ProductionDstarDsFirstSample
BackgroundDsDstar = ProductionDstarDsFirstSample.FILES

