#!/usr/bin/env python

import os
import sys
import time
from datetime import datetime
import parse
from argparse import ArgumentParser
import ROOT
import numpy as np
import math
import Catalogue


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

if __name__ == "__main__":

	parser = ArgumentParser(description="CheckFiles")
	parser.add_argument("--debug", dest="debug", action="store_true", default=False, help="Turn on debug output")
	parser.add_argument("--name", dest="name", action="store", type=str, default="Default", help="Production name")
	parser.add_argument("--sample", dest="sample", action="store", type=str, default="Sig", help="Which sample to submit")
	parser.add_argument("--GT", dest="globalTag", action="store", type=str, default="", help="Which Global Tag to use")
	parser.add_argument("--fast", dest="fast", action="store_true", default=False, help="Use the fast queue")
	parser.add_argument("--long", dest="long", action="store_true", default=False, help="Use the long queue")
	parser.add_argument("--match", dest="match", action="store_true", default=False, help="Do gen matching")
	parser.add_argument("--max", dest="max", action="store", type=int, default=-1, help="Max number of files to process")
	parser.add_argument("--WS", dest="WS", action="store_true", default=False, help="Running a WS production")

	options = parser.parse_args()

	assert(not (("data" in options.sample) and (options.match))), "Error: genmatching is not available for data: {}".format(options.sample)

	foldername = options.sample+options.name
	if (options.WS): foldername+="WS"
	prodname = os.path.expandvars("/pnfs/psi.ch/cms/trivcat/store/user/${{USER}}/Analysis/submit/production{}/".format(foldername)) #"TauCutflowNoCuts"

	thisSample = Catalogue.samples[options.sample] # Get the sample from the catalogue 
	allfiles = thisSample.FILES #config_MCfrag.files #FirstProductionB0bar.FILES #FirstProductionB0.FILES
	numfiles = len(allfiles)
	if (options.max > 0): 
		numfiles = options.max

	#chunksize = int(math.ceil(float(numfiles)/float(numjobs)))

	chunksize = thisSample.splitting #50 #15
	#globalTag = thisSample.GT

	#if (options.globalTag != ""): 
	globalTag = options.globalTag # The option is just to override the default global tag querried in the config file

	print chunksize

	os.system("mkdir -p "+prodname)
	with open(prodname+"RootFile.txt", "w") as namefile: # TODO: Fix as this filename is also defined in submitMCprod.sh and needs to match 
		samplename = options.sample
		if (options.WS): samplename+="WS"
		namefile.write(samplename)

	currentmax = 0

	if options.fast: 
		chunksize = max(1, chunksize/5)
		submitscript = "submitMCprodFast.sh"
	else: 
		submitscript = "submitMCprod.sh"

	while (currentmax < numfiles): 
		minnumber = currentmax
		currentmax = minnumber+chunksize

		print "Submitting preselection jobs for {} with files between {} and {} with genmatching status {}, wrong sign status {}, global tag {}, with production name '{}'.".format(options.sample, minnumber, currentmax-1, options.match, options.WS, globalTag, prodname)
		if options.fast:
			assert(not options.long), "ERROR: The options '--fast' and '--long' are exclusive."
			os.system("sbatch submitMCprodFast.sh {} {} {} {} {} {}".format(minnumber, currentmax-1, prodname, options.sample, options.match, options.WS, globalTag))
		elif options.long: 
			assert(not options.fast), "ERROR: The options '--fast' and '--long' are exclusive."
			os.system("sbatch submitMCprodLong.sh {} {} {} {} {} {}".format(minnumber, currentmax-1, prodname, options.sample, options.match, options.WS, globalTag))
		else: 
			os.system("sbatch submitMCprod.sh {} {} {} {} {} {}".format(minnumber, currentmax-1, prodname, options.sample, options.match, options.WS, globalTag)) # TODO: implement matching option downstream

	if (options.debug): HoldUntilKeyPress()

