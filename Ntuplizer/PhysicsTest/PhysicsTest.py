#!/usr/bin/env python

import os
import sys
import time
from datetime import datetime
import parse
from argparse import ArgumentParser
import ROOT
import numpy as np
import json


def stripLine(line, pattern): 
	line = line.replace(pattern, "")
	t = time.strptime(line, "%H:%M:%S")
	dt = datetime.fromtimestamp(time.mktime(t))
	timevalue = dt.hour + dt.minute/60.
	return timevalue



def PromptYesNo(answerasbool=False): 
	# Inspired from Fabrice Couderc 
	rep = ''
	while not rep in [ 'yes', 'no' ]:
		rep = raw_input( "(type 'yes' or 'no'): " ).lower()
	if (answerasbool): 
		if (rep == 'yes'): 
			return True
		else: 
			return False
	return rep

def HoldUntilKeyPress(otherThanEnter=False): 
	# Inspired from Fabrice Couderc 
	rep = ''
	if otherThanEnter: 
		while rep in [ "" ]:
			rep = raw_input( "Press a key to continue... " ).lower()
	else:
		rep = raw_input( "Press a key to continue... " ).lower()
	
	return

def CheckHisto(frame, quantity, check): 
	print quantity
	print check
	histo = frame.Histo1D(str(quantity))

	mean = histo.GetMean()

	sigma = histo.GetStdDev()

	count = histo.GetEntries()

	integral = histo.Integral()

	print "{} (mean), (sigma), (nentries): {}, {}, {}".format(quantity, mean, sigma, count)

	# Do the checks 
	if "mean" in check: 
		assert(abs(mean - check["mean"]) < tolerance)
	if "stddev" in check: 
		assert(abs(sigma - check["stddev"]) < tolerance)
	if "count" in check: 
		assert(count == check["count"])
	# TODO: maybe make this a function 
	if "integral" in check: 
		assert(integral == params["integral"]) 

	return



tolerance = 0.05

monitoringfile = open("monitoring.json", "r")
monitoring = json.load(monitoringfile, encoding="utf8")

if __name__ == "__main__":

	parser = ArgumentParser(description="CheckFiles")
	parser.add_argument('--file', action="store", type=str, default="flatTuple.root", help="Which time list you want to analyse")
	parser.add_argument("--tree", dest="tree", action="store", default="ntuplizer/tree", help="Turn on debug output")
	parser.add_argument("--debug", dest="debug", action="store_true", default=False, help="Turn on debug output")
	parser.add_argument("--name", dest="name", action="store", type=str, default="Default", help="Production name")
	parser.add_argument("--min", dest="min", action="store", type=int, default=0, help="The first file of the chunk to test")
	parser.add_argument("--max", dest="max", action="store", type=int, default=10000, help="The last file of the chunk to test")

	options = parser.parse_args()

	
	# Open file and check histograms 

	# Here we use native ROOT in order to reduce dependencies 
	file = ROOT.TFile.Open(options.file, "r")

	tree = file.Get(options.tree)

	frame = ROOT.RDataFrame(tree)

	for item, check in monitoring.items(): 
		CheckHisto(frame, item, check)

monitoringfile.close()


	#HoldUntilKeyPress()

