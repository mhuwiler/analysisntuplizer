#!/usr/bin/env python

import os
import sys
import time
from datetime import datetime
from argparse import ArgumentParser
import ROOT
import numpy as np
import json


conversionDict = {"BsDstarTauNu_tau_pt": "v_t_tau_pt", 
		"BsDstarTauNu_tau_eta": "v_t_tau_eta", 
		"BsDstarTauNu_tau_phi": "v_t_tau_phi", 
		"BsDstarTauNu_tau_lip": "v_t_tau_lip", 
		"BsDstarTauNu_tau_lips": "v_t_tau_lipsig", 
		"BsDstarTauNu_tau_fl3d": "v_t_tau_fl", 
		"BsDstarTauNu_tau_fls3d": "v_t_tau_fsig", 
		"BsDstarTauNu_tau_vprob": "v_t_tau_vprob", 
		"BsDstarTauNu_tau_alpha": "v_t_tau_alpha", 
		"BsDstarTauNu_tau_pvip": "v_t_tau_pvip", 
		"BsDstarTauNu_tau_pvips": "v_t_tau_pvipsig", 
		"BsDstarTauNu_tau_pi1_pt": "v_t_tau_pi1pt", 
		"BsDstarTauNu_tau_pi1_eta": "v_t_tau_pi1eta", 
		"BsDstarTauNu_tau_pi1_phi": "v_t_tau_pi1phi", 
		"BsDstarTauNu_tau_pi2_pt": "v_t_tau_pi2pt", 
		"BsDstarTauNu_tau_pi2_eta": "v_t_tau_pi2eta", 
		"BsDstarTauNu_tau_pi2_phi": "v_t_tau_pi2phi", 
		"BsDstarTauNu_tau_pi3_pt": "v_t_tau_pi3pt", 
		"BsDstarTauNu_tau_pi3_eta": "v_t_tau_pi3eta", 
		"BsDstarTauNu_tau_pi3_phi": "v_t_tau_pi3phi", 
		"BsDstarTauNu_B_pt": "v_t_B_pt", 
		"BsDstarTauNu_B_eta": "v_t_B_eta", 
		"BsDstarTauNu_B_phi": "v_t_B_phi", 
		"BsDstarTauNu_B_vprob": "v_t_B_vprob", 
		"BsDstarTauNu_B_fl3d": "v_t_B_fl", 
		"BsDstarTauNu_B_fls3d": "v_t_B_fsig", 
		"BsDstarTauNu_B_lip": "v_t_B_lip", 
		"BsDstarTauNu_B_lips": "v_t_B_lipsig", 
		"BsDstarTauNu_B_pvip": "v_t_B_pvip", 
		"BsDstarTauNu_B_pvipsig": "v_t_B_pvipsig", 
		"BsDstarTauNu_B_alpha": "v_t_B_alpha", 
		}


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
	newname = quantity
	if quantity in conversionDict: 
		newname = conversionDict[quantity]
	histo = frame.Histo1D(newname)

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


if __name__ == "__main__":

	parser = ArgumentParser(description="CheckFiles")
	parser.add_argument('--file', action="store", type=str, default="monitoring.json", help="Which time list you want to analyse")
	parser.add_argument('--out', action="store", type=str, default="monitoringupdate.json", help="Which time list you want to analyse")
	parser.add_argument("--tree", dest="tree", action="store", default="ntuplizer/tree", help="Turn on debug output")
	parser.add_argument("--debug", dest="debug", action="store_true", default=False, help="Turn on debug output")
	parser.add_argument("--name", dest="name", action="store", type=str, default="Default", help="Production name")
	parser.add_argument("--min", dest="min", action="store", type=int, default=0, help="The first file of the chunk to test")
	parser.add_argument("--max", dest="max", action="store", type=int, default=10000, help="The last file of the chunk to test")

	options = parser.parse_args()


	monitoringfile = open(options.file, "r")
	data = monitoringfile.read()

	
	# Open file and check histograms 

	# Here we use native ROOT in order to reduce dependencies 
	

	for item, new in conversionDict.items(): 
		data = data.replace("\"{}\"".format(item), "\"{}\"".format(new))

	with open(options.out, "w") as outputfile: 
		outputfile.write(data)

monitoringfile.close()


	#HoldUntilKeyPress()

