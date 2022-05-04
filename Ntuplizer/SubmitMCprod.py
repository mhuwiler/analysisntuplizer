#!/usr/bin/env python

import os
import sys
import time
from datetime import datetime
import parse
from argparse import ArgumentParser
import ROOT
import numpy as np
import FirstProductionB0
import math
import SecondProductionB0
import FirstProductionB0bar
from config_MCofficialRequest import files as filecollection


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
	#parser.add_argument('filename', action="store", type=str, help="Which time list you want to analyse")
	parser.add_argument("--debug", dest="debug", action="store_true", default=False, help="Turn on debug output")
	parser.add_argument("--name", dest="name", action="store", type=str, default="Default", help="Production name")
	parser.add_argument("--min", dest="min", action="store", type=int, default=0, help="The first file of the chunk to test")
	parser.add_argument("--max", dest="max", action="store", type=int, default=10000, help="The last file of the chunk to test")

	options = parser.parse_args()

	numjobs = 50

	prodname = options.name #"TauCutflowNoCuts"

	allfiles = filecollection #config_MCfrag.files #FirstProductionB0bar.FILES #FirstProductionB0.FILES
	numfiles = len(allfiles)

	chunksize = int(math.ceil(float(numfiles)/float(numjobs)))

	chunksize = 50 #15

	print chunksize

	currentmax = 0

	while (currentmax < numfiles): 
		minnumber = currentmax
		currentmax = minnumber+chunksize

		print "Submitting preselection jobs for files between {} and {}, with production name '{}'.".format(minnumber, currentmax-1, prodname)
		os.system("sbatch submitMCprod.sh {} {} {}".format(minnumber, currentmax-1, prodname))

	if (options.debug): HoldUntilKeyPress()

