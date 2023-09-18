#!/usr/bin/env python

import os
import sys
import time
from datetime import datetime
import parse
from argparse import ArgumentParser
import ROOT
import numpy as np
from collections import OrderedDict
import json
from xml.dom.minidom import parse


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

	print(quantity)
	histo = frame.Histo1D(quantity)


	if "mean" in checks : params["mean"] = histo.GetMean()
	if "stddev" in checks : params["stddev"] = histo.GetStdDev()
	if "count" in checks: params["count"] = histo.GetEntries()
	if "integral" in checks : params["integral"] = histo.Integral()

	print "{} (mean), (sigma), (nentries): {}, {}, {}".format(quantity, params["mean"], params["stddev"], params["count"])

	return params

def getVariables(): 
	file = "../Variables.xml"
	debug=True

	variablenames = []

	with open(file) as variables: 
		document = parse(variables)

		candidates = {"tau" : True, "B" : True, "D0" : False, "Dstar" : False}

		for candidate, both in candidates.items(): 
			element = document.getElementById(candidate)

			objectvars = element.getElementsByTagName("Variable")

			for var in objectvars: 
				#if (options.debug): print("Attributes: name={} type={}".format(var.getAttribute("name"), var.getAttribute("type")))
				name = var.getAttribute("name")

				assert(name), "Variable has no field \"name\""
				vartype = var.getAttribute("type")

				branch = var.getAttribute("branch")
				if (not branch): 
					branch = "{}_{}".format(candidate, name)
					if (debug): print("Using variable name as branch name: {}".format(branch))

				vbranch = var.getAttribute("vbranch")
				if (not vbranch): 
					vbranch = "v_"+branch
					if (debug): print("Using variable default name as vbranch name: {}".format(vbranch))
				
				if (both): 
					branch = "pttau_"+branch # Adding a prefix to the max tau pt branches
					variablenames.append(vbranch)

				variablenames.append(branch)

	return variablenames


tolerance = 0.05

variables = ["v_tau_pt", "v_tau_eta", "v_tau_phi", "v_tau_lip", "v_tau_lipsig", "v_tau_pvip", "v_tau_pvipsig", "v_tau_fl", "v_tau_fsig", "v_tau_alpha", "v_tau_vprob", "v_tau_pi1pt", "v_tau_pi1eta", "v_tau_pi1phi", "v_tau_pi2pt", "v_tau_pi2eta", "v_tau_pi2phi", "v_tau_pi3pt", "v_tau_pi3eta", "v_tau_pi3phi", "track_doca", "track_docasigma", "track_dR_Dstar", "track_pvAssociationQuality", "track_pt", "track_eta", "track_phi", "track_charge", "track_isAssociatedToPV", "track_dzToPV", "track_genmatched_doca", "track_genmatched_docasigma", "track_genmatched_dR_Dstar", "track_genmatched_pvAssociationQuality", "track_genmatched_pt", "track_genmatched_eta", "track_genmatched_phi", "track_genmatched_charge", "track_genmatched_isAssociatedToPV", "track_genmatched_dzToPV", "BsDstarTauNu_Ds_pt", "BsDstarTauNu_Ds_eta", "BsDstarTauNu_Ds_phi", "BsDstarTauNu_Ds_vprob", "BsDstarTauNu_Ds_lip", "BsDstarTauNu_Ds_lips", "BsDstarTauNu_Ds_pvip", "BsDstarTauNu_Ds_pvips", "BsDstarTauNu_Ds_fl3d", "BsDstarTauNu_Ds_fls3d", "BsDstarTauNu_Ds_alpha", "BsDstarTauNu_Ds_vx", "BsDstarTauNu_Ds_vy", "BsDstarTauNu_Ds_vz", "BsDstarTauNu_Ds_unfit_pt", "BsDstarTauNu_Ds_unfit_mass", "BsDstarTauNu_D0_eta", "BsDstarTauNu_D0_phi", "BsDstarTauNu_D0_vprob", "BsDstarTauNu_D0_lip", "BsDstarTauNu_D0_lips", "BsDstarTauNu_D0_pvip", "BsDstarTauNu_D0_pvips", "BsDstarTauNu_D0_fl3d", "BsDstarTauNu_D0_fls3d", "BsDstarTauNu_D0_alpha", "BsDstarTauNu_D0_vx", "BsDstarTauNu_D0_vy", "BsDstarTauNu_D0_vz", "BsDstarTauNu_D0_unfit_pt", "BsDstarTauNu_D0_ptfrac", "v_B_pt", "v_B_eta", "v_B_phi", "v_B_vprob", "v_B_lip", "v_B_lipsig", "v_B_pvip", "v_B_pvipsig", "v_B_fl", "v_B_fsig", "v_B_alpha", "tau_pt", "tau_eta", "tau_phi", 
				#"tau_fullfit_pt", "tau_fullfit_eta", "tau_fullfit_phi", "tau_fullfit_mass", 
				"tau_m", "tau_rhomass1", "tau_rhomass2", "tau_q", "tau_vx", "tau_vy", "tau_vz", "tau_pi1pt", "tau_pi1eta", "tau_pi1phi", "tau_pi1m", "tau_pi1q", "tau_pi2pt", "tau_pi2eta", "tau_pi2phi", "tau_pi2m", "tau_pi2q", "tau_pi3pt", "tau_pi3eta", "tau_pi3phi", "tau_pi3m", "tau_pi3q", "tau_legacyMaxdr", "tau_lip", "tau_lipsig", "tau_pvip", "tau_pvipsig", "tau_fl", "tau_fsig", "tau_alpha", "tau_vprob", "tau_match"]

if __name__ == "__main__":

	parser = ArgumentParser(description="CheckFiles")
	parser.add_argument('--file', action="store", type=str, default="flatTuple.root", help="Which time list you want to analyse")
	parser.add_argument("--tree", dest="tree", action="store", default="ntuplizer/tree", help="Turn on debug output")

	options = parser.parse_args()

	
	# Open file and check histograms 

	# Here we use native ROOT in order to reduce dependencies 
	file = ROOT.TFile.Open(options.file, "r")

	tree = file.Get(options.tree)

	frame = ROOT.RDataFrame(tree)

	checks = OrderedDict()

	variables = getVariables()

	print(variables)

	for item in variables: 
		element = GetReference(frame, item)
		checks[item] = element

	print checks

	with open("monitoring.json", "w") as monitoringfile: 
		json.dump(checks, monitoringfile, ensure_ascii=False, encoding="utf8", sort_keys=False)


	#HoldUntilKeyPress()

