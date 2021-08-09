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
	parser.add_argument("--prefix", dest="prefix", action="store", type=str, default="root://t3dcachedb03.psi.ch//pnfs/psi.ch/cms/trivcat", help="The prefix to be added to the filenames")
	parser.add_argument("--debug", dest="debug", action="store_true", default=False, help="Turn on debug output")
	parser.add_argument("--min", dest="min", action="store", type=int, default=0, help="The first file of the chunk to test")
	parser.add_argument("--max", dest="max", action="store", type=int, default=10000, help="The last file of the chunk to test")
	#parser.add_argument("--save", dest="save", action="store", type=str, default="", help="Save histogram under provided name")

	options = parser.parse_args()

	allfiles = FirstProductionB0.FILES
	print "Number of files: {}".format(len(allfiles))
	maxidx = options.max if (options.max < len(allfiles)) else len(allfiles)
	print "Checking files with indices between {} and {} ...".format(options.min, maxidx)
	files = [allfiles[i] for i in range(options.min, maxidx)]
	if (options.debug): print files

	for file in files: 
		filename = options.prefix+file
		#print filename
		os.system("root -b -q "+filename+" -e \"Events->GetEntries()\"")

	if (options.debug): HoldUntilKeyPress()

