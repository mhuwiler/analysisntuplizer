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

def GetReference(frame, quantity, checks = ["mean", "stddev", "count"]): 
	params = {}

	histo = frame.Histo1D(quantity)


	if "mean" in checks : params["mean"] = histo.GetMean()
	if "stddev" in checks : params["stddev"] = histo.GetStdDev()
	if "count" in checks: params["count"] = histo.GetEntries()
	if "integral" in checks : params["integral"] = histo.Integral()

	print "Tau pt (mean), (sigma), (nentries): {}, {}, {}".format(params["mean"], params["stddev"], params["count"])

	return params



tolerance = 0.05

variables = ["BsDstarTauNu_tau_pt"]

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

	checks = {}

	for item in variables: 
		element = GetReference(frame, item)
		checks[item] = element

	print checks

	with open("monitoring.json", "w") as monitoringfile: 
		json.dump(checks, monitoringfile)


	#HoldUntilKeyPress()

