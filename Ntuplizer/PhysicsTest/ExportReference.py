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

	print "{} (mean), (sigma), (nentries): {}, {}, {}".format(quantity, params["mean"], params["stddev"], params["count"])

	return params



tolerance = 0.05

variables = ["BsDstarTauNu_tau_pt", "BsDstarTauNu_tau_eta", "BsDstarTauNu_tau_phi", "BsDstarTauNu_tau_lip", "BsDstarTauNu_tau_lips", "BsDstarTauNu_tau_pvip", "BsDstarTauNu_tau_pvips", "BsDstarTauNu_tau_fl3d", "BsDstarTauNu_tau_fls3d", "BsDstarTauNu_tau_alpha", "BsDstarTauNu_tau_vprob", "BsDstarTauNu_tau_pi1_pt", "BsDstarTauNu_tau_pi1_eta", "BsDstarTauNu_tau_pi1_phi", "BsDstarTauNu_tau_pi2_pt", "BsDstarTauNu_tau_pi2_eta", "BsDstarTauNu_tau_pi2_phi", "BsDstarTauNu_tau_pi3_pt", "BsDstarTauNu_tau_pi3_eta", "BsDstarTauNu_tau_pi3_phi", "track_doca", "track_docasigma", "track_dR_Dstar", "track_pvAssociationQuality", "track_pt", "track_eta", "track_phi", "track_charge", "track_isAssociatedToPV", "track_dzToPV", "track_genmatched_doca", "track_genmatched_docasigma", "track_genmatched_dR_Dstar", "track_genmatched_pvAssociationQuality", "track_genmatched_pt", "track_genmatched_eta", "track_genmatched_phi", "track_genmatched_charge", "track_genmatched_isAssociatedToPV", "track_genmatched_dzToPV", "BsDstarTauNu_Ds_pt", "BsDstarTauNu_Ds_eta", "BsDstarTauNu_Ds_phi", "BsDstarTauNu_Ds_vprob", "BsDstarTauNu_Ds_lip", "BsDstarTauNu_Ds_lips", "BsDstarTauNu_Ds_pvip", "BsDstarTauNu_Ds_pvips", "BsDstarTauNu_Ds_fl3d", "BsDstarTauNu_Ds_fls3d", "BsDstarTauNu_Ds_alpha", "BsDstarTauNu_Ds_vx", "BsDstarTauNu_Ds_vy", "BsDstarTauNu_Ds_vz", "BsDstarTauNu_Ds_unfit_pt", "BsDstarTauNu_Ds_unfit_mass", "BsDstarTauNu_D0_eta", "BsDstarTauNu_D0_phi", "BsDstarTauNu_D0_vprob", "BsDstarTauNu_D0_lip", "BsDstarTauNu_D0_lips", "BsDstarTauNu_D0_pvip", "BsDstarTauNu_D0_pvips", "BsDstarTauNu_D0_fl3d", "BsDstarTauNu_D0_fls3d", "BsDstarTauNu_D0_alpha", "BsDstarTauNu_D0_vx", "BsDstarTauNu_D0_vy", "BsDstarTauNu_D0_vz", "BsDstarTauNu_D0_unfit_pt", "BsDstarTauNu_D0_ptfrac", "BsDstarTauNu_B_pt", "BsDstarTauNu_B_eta", "BsDstarTauNu_B_phi", "BsDstarTauNu_B_vprob", "BsDstarTauNu_B_lip", "BsDstarTauNu_B_lips", "BsDstarTauNu_B_pvip", "BsDstarTauNu_B_pvips", "BsDstarTauNu_B_fl3d", "BsDstarTauNu_B_fls3d", "BsDstarTauNu_B_alpha", "tau_pt", "tau_eta", "tau_phi", 
				#"tau_fullfit_pt", "tau_fullfit_eta", "tau_fullfit_phi", "tau_fullfit_mass", 
				"tau_mass", "tau_rhomass1", "tau_rhomass2", "tau_q", "tau_vx", "tau_vy", "tau_vz", "tau_pi1_pt", "tau_pi1_eta", "tau_pi1_phi", "tau_pi1_mass", "tau_pi1_charge", "tau_pi2_pt", "tau_pi2_eta", "tau_pi2_phi", "tau_pi2_mass", "tau_pi2_charge", "tau_pi3_pt", "tau_pi3_eta", "tau_pi3_phi", "tau_pi3_mass", "tau_pi3_charge", "tau_max_dr_3prong", "tau_lip", "tau_lips", "tau_pvip", "tau_pvips", "tau_fl3d", "tau_fls3d", "tau_alpha", "tau_vprob", "tau_isRight", "tau_matched_ppdgId", "tau_matched_gentaupt", "tau_sumofdnn", "tau_pfidx1", "tau_pfidx2", "tau_pfidx3", "tau_pi1_dnn", "tau_pi2_dnn", "tau_pi3_dnn"]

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
		json.dump(checks, monitoringfile, ensure_ascii=False, encoding="utf8")


	#HoldUntilKeyPress()

