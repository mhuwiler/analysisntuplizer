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

def getCurrentDate(): 
	from datetime import datetime
	return datetime.today().strftime("%d_%m_%y__%H_%M_%S")

def getVariables(file): 
	debug=False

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

				dotest = var.getAttribute("ci")

				usevar = (dotest != "0") and (vartype != "s")
				
				if (both): 
					branch = "pttau_"+branch # Adding a prefix to the max tau pt branches
					if (usevar): variablenames.append(vbranch)

				if (usevar): variablenames.append(branch)

	return variablenames


tolerance = 0.05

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

	variables = getVariables("../Variables.xml")

	print("Using the following variables for unit testing: {}".format(variables))

	os.system("if (! klist -s) then kinit mhuwiler@CERN.CH; fi;")

	for item in variables: 
		element = GetReference(frame, item)
		checks[item] = element

	print checks

	with open("monitoring.json", "w") as monitoringfile: 
		json.dump(checks, monitoringfile, ensure_ascii=False, encoding="utf8", sort_keys=False)

	print("Exporting new reference file")
	timestamp = getCurrentDate()
	#os.system(os.path.expandvars("xrdfs $EOS_MGM_URL// mv /eos/user/m/mhuwiler/DoctoralThesis/Analysis/data/usr/flatTupleReference.root /eos/user/m/mhuwiler/DoctoralThesis/Analysis/data/usr/flatTupleReference.root_bkp_{}".format(timestamp)))
	#os.system(os.path.expandvars("xrdcp {} $EOS_MGM_URL//eos/user/m/mhuwiler/DoctoralThesis/Analysis/data/usr/flatTupleReference.root".format(options.file)))
	#os.system(". ../bashext.sh; smartmounteos")
	#os.system("cp /eos/home-m/mhuwiler/DoctoralThesis/Analysis/data/usr/flatTupleReference.root /eos/home-m/mhuwiler/DoctoralThesis/Analysis/data/usr/flatTupleReference.root_{}".format(timestamp))
	#os.system("cp {} /eos/home-m/mhuwiler/DoctoralThesis/Analysis/data/usr/flatTupleReference.root".format(options.file))
	os.system("scp lxplus7.cern.ch://eos/home-m/mhuwiler/DoctoralThesis/Analysis/data/usr/flatTupleReference.root lxplus7.cern.ch://eos/home-m/mhuwiler/DoctoralThesis/Analysis/data/usr/flatTupleReference.root_{}".format(timestamp))
	os.system("scp {} lxplus7.cern.ch://eos/home-m/mhuwiler/DoctoralThesis/Analysis/data/usr/flatTupleReference.root".format(options.file))


	#HoldUntilKeyPress()

