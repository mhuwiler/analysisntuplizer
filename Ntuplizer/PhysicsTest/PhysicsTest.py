#!/usr/bin/env python

import os
import sys
import time
from datetime import datetime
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
	deviate = 0
	if "mean" in check: 
		deviate += not (abs(mean - check["mean"]) < tolerance)
	if "stddev" in check: 
		deviate += not (abs(sigma - check["stddev"]) < tolerance)
	if "count" in check: 
		deviate += not (count == check["count"])
	# TODO: maybe make this a function 
	if "integral" in check: 
		deviate += not (integral == params["integral"]) 

	if (deviate): 
		return False

	return True


def InitialiseWebfolder(webfolder): 
	os.system("mkdir -p "+webfolder)
	webenginesource = "/eos/user/m/mhuwiler/software/php-plots/"
	os.system(os.path.expandvars("xrdcp -r $EOS_MGM_URL/"+webenginesource+"res "+webfolder+" &>> xrdtransfers.txt"))
	os.system(os.path.expandvars("xrdcp $EOS_MGM_URL/"+webenginesource+"index.php "+webfolder))
	os.system(os.path.expandvars("xrdcp $EOS_MGM_URL/"+webenginesource+"example/htaccess "+webfolder+"/htaccessbase"))
	time.sleep(1)
	#os.system("mv {} {}".format(webfolder+"htaccess", webfolder+"htaccessbase"))
	with open(webfolder+"/htaccessbase", "r") as permissionfile: 
		content = permissionfile.read()
		content = content.replace("<me>/<my-project>/", webfolder)
		file = open(webfolder+"/.htaccess", "w")
		file.write(content)
		file.close()
	os.system("cp "+webfolder+"/.htaccess "+webfolder+"/htaccess")


def PrintDifferences(frame, variables, folder, reference): 
	file = ROOT.TFile.Open(reference, "r")
	tree = file.Get(options.tree)
	#tree.Print()
	referenceframe = ROOT.RDataFrame(tree)

	for quantity in variables: 
		histo = frame.Histo1D(str(quantity))
		reference = referenceframe.Histo1D(str(quantity))
		reference.Print()

		canvas = ROOT.TCanvas(quantity, quantity, 800, 600)
		ref = reference.DrawCopy("HIST")
		ref.SetName(quantity+"_reference")
		ref.SetTitle(quantity+"_reference")
		ref.SetLineColor(4)
		ref.SetFillColor(4)
		ref.SetFillStyle(3003)
		hist = histo.DrawCopy("HIST SAME")
		hist.SetLineColor(2)
		hist.SetFillColor(2)
		hist.SetFillStyle(3356)
		canvas.Draw()
		os.system("mkdir -p "+folder)
		time.sleep(2)
		canvas.Print(folder+"/"+quantity+".png")
		canvas.Print(folder+"/"+quantity+".root")


def getCurrentDate(): 
	from datetime import datetime
	return datetime.today().strftime("%y_%m_%d__%H_%M_%S")+"/"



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
	parser.add_argument("--out", dest="out", action="store", type=str, default="/eos/home-m/mhuwiler/www/Analysis/ci-cd/", help="Production name") #/eos/home-m/mhuwiler/www/Analysis/ci-cd/
	parser.add_argument('--ref', dest="reference", action="store", type=str, default="/eos/user/m/mhuwiler/DoctoralThesis/Analysis/data/usr/flatTupleReference.root", help="Which time list you want to analyse")


	options = parser.parse_args()

	
	ROOT.gROOT.SetBatch(1)


	# Open file and check histograms 

	# Here we use native ROOT in order to reduce dependencies 
	file = ROOT.TFile.Open(options.file, "r")

	tree = file.Get(options.tree)

	frame = ROOT.RDataFrame(tree)


	differences = []
	for item, check in monitoring.items(): 
		agree = CheckHisto(frame, item, check)

		if (not agree): 
			differences.append(item)

	
	#basefolder = "./plots/"
	#suffix = "ci-cd/" #"ci-cd/"+getCurrentDate()

	if (len(differences)!=0): 
		folder = getCurrentDate() #"./plots/" #basefolder+suffix

		print("\nDiscrepancy found in the following variables:")
		for item in differences: 
			print("\t"+item)
		print("\n")

		# Copy the reference locally from EOS folder
		#os.system(os.path.expandvars("xrdcp $EOS_MGM_URL/{} . &>> xrdtransfers.txt".format(options.reference)))
		#reference = os.path.basename(options.reference)
		#time.sleep(10) # leave time for xrd copy to take place
		reference = "$EOS_MGM_URL/"+options.reference

		PrintDifferences(frame, differences, folder, reference)


		InitialiseWebfolder(folder)

		# Copying the plots and website to eos web location
		#os.system(os.path.expandvars("xrdfs $EOS_MGM_URL mkdir -p /eos/user/m/mhuwiler/www/Analysis/{}".format(suffix)))
		os.system(os.path.expandvars("xrdcp -r {} $EOS_MGM_URL//eos/user/m/mhuwiler/www/Analysis/ci-cd/ &>> xrdtransfers.txt".format(folder)))

		time.sleep(2)

		os.system("rm -r {}".format(folder))

		print("\nPlots of failing distributions found at: https://mhuwiler.web.cern.ch/Analysis/ci-cd/{}?match=&depth=3\n".format(folder))

		with open("plots.webloc", "w") as shortcut: 
			shortcut.write("""
<?xml version="1.0" encoding="UTF-8"?>
<!DOCTYPE plist PUBLIC "-//Apple//DTD PLIST 1.0//EN" "http://www.apple.com/DTDs/PropertyList-1.0.dtd">
<plist version="1.0">
<dict>
	<key>URL</key>
	<string>https://mhuwiler.web.cern.ch/Analysis/ci-cd/{}/?match=&amp;depth=3</string>
</dict>
</plist>
			""".format(folder))

	assert(len(differences)==0), "Some distributions changed."

monitoringfile.close()


	#HoldUntilKeyPress()

