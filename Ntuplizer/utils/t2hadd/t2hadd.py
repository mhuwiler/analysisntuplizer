#!/usr/bin/env python

import os
import sys
import time
from datetime import datetime
import parse
from argparse import ArgumentParser
import ROOT
import numpy as np
import subprocess
import XRootD
import math
#import FirstProductionB0bar
#from config_generic_opt_skimmed import files as filecollection

MAXDEPTH=10
MAXARGSLIMIT=5000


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

def SplitFileList(filelist): 
	resultlist = []
	for i in xrange(0, len(filelist), MAXARGSLIMIT):
		#yield filelist[i:i + MAXARGSLIMIT]
		resultlist.append(filelist[i:i + MAXARGSLIMIT])
	return resultlist

def HaddFilesInteractive(filestohadd, name): 
	filestohadd.insert(0, name)
	if options.force: filestohadd.insert(0, "-f")
	if options.noerror: filestohadd.insert(0, "-k")
	filestohadd.insert(0, "100")
	filestohadd.insert(0, "-n")
	filestohadd.insert(0, haddcommand)

	print "Number of arguments: {}".format(len(filestohadd))

	from threading  import Thread	

	try:
	    from queue import Queue, Empty
	except ImportError:
	    from Queue import Queue, Empty  # python 2.x	

	ON_POSIX = 'posix' in sys.builtin_module_names	

	def enqueue_output(out, queue):
	    for line in iter(out.readline, b''):
	        queue.put(line)
	    out.close()	

	print filestohadd

	p = subprocess.Popen(filestohadd, stdout=subprocess.PIPE, bufsize=1, close_fds=ON_POSIX)
	q = Queue()
	t = Thread(target=enqueue_output, args=(p.stdout, q))
	t.daemon = True # thread dies with the program
	t.start()	

	# ... do other things here	

	feedback = "" 

	while(t.is_alive()): 
		# read line without blocking
		try:  line = q.get_nowait() # or q.get(timeout=.1)
		except Empty:
		    pass
		else: # got line
		    print line 
		    feedback += line

	print feedback
	return

def ListRemoteDir(dir): 
	filelist = subprocess.check_output([lscommand, remotefolder], env=modifiedenv)

if __name__ == "__main__":

	parser = ArgumentParser(description="CheckFiles")
	parser.add_argument('path', action="store", type=str, help="Which time list you want to analyse")
	parser.add_argument("--server", dest="server", action="store", type=str, default="root://storage01.lcg.cscs.ch/", help="Turn on debug output")
	parser.add_argument("--name", dest="basename", action="store", type=str, default="test", help="Turn on debug output")
	parser.add_argument("--pattern", dest="pattern", action="store", type=str, default="", help="Turn on debug output")
	parser.add_argument("--debug", dest="debug", action="store_true", default=False, help="Turn on debug output")
	parser.add_argument("--force", dest="force", action="store_true", default=False, help="Turn on debug output")
	parser.add_argument("--skiperror", dest="noerror", action="store_true", default=False, help="Turn on debug output")
	parser.add_argument('-b', "--batch", dest="batch", action="store_true", default=False, help="Turn on debug output")
	parser.add_argument("--min", dest="min", action="store", type=int, default=0, help="The first file of the chunk to test")
	parser.add_argument("--max", dest="max", action="store", type=int, default=-1, help="The last file of the chunk to test")

	filename = "ParkingBPH1Run2018B.root"

	options = parser.parse_args()

	#xrdprefix = 
	#remotefolder="/pnfs/lcg.cscs.ch/cms/trivcat/store/user/mhuwiler/DATA/BtoDstarTauNu/TauSelection/TestMCOfficialSubmission/ParkingBPH1/" #0000/

	# Hardcoded commands
	lscommand = "gfal-ls"
	haddcommand = "hadd" #+filename+" "

	modifiedenv = os.environ.copy()
	modifiedenv["LD_LIBRARY_PATH"]=''
	modifiedenv["PYTHONPATH"]=''

	filestohadd = []
	#filelist = subprocess.check_output([lscommand, remotefolder], env=modifiedenv) #os.popen(lscommand+" "+remotefolder).read()	

	#filelist = filelist.rstrip("\n")
	#filelist = filelist.split("\n")	

	#if options.debug: print filelist

	from XRootD.client.flags import DirListFlags, OpenFlags, MkDirFlags, QueryCode	

	xrdclient = XRootD.client.FileSystem(options.server)

	
	def check_nth_bit(num, n):
		return (num>>n)&1


	def GetListOfFiles(folder, level=0): 
		filestohadd = []
		statuses, filelist = xrdclient.dirlist(folder, DirListFlags.STAT) # Works 

		#TODO: check status

		print "Status: {} {} {} {}".format(statuses.message, statuses.ok, statuses.error, statuses.fatal)

		if options.debug: print filelist	

		#directorytree = {}	

		for item in filelist: 
			file = folder+"/"+item.name
			print file
			print "Level: {}".format(level)
			flags = item.statinfo.flags
			isdir = check_nth_bit(flags, 1)
			isother = check_nth_bit(flags, 2)
			print "Info: name {}, type {}".format(item.name, isdir)
			#print file
			#content = subprocess.check_output([lscommand, file], env=modifiedenv)
			#content = content.rstrip("\n")
			#content = content.split("\n")
			#print "Content: {}".format(content)
			if ((not isdir) and (not isother)): #isinstance(content, str)
			 	if (".root" in item.name): 
			 		print "Is file "
			 		if ((options.pattern == "") or (options.pattern in item.name)): 
			 			filestohadd.append(options.server+file)
			elif isdir: 
				if (level<MAXDEPTH): # Safeguard against infinite loops 
					filestohadd+=GetListOfFiles(file, level+1)
				else: 
					print "WARNING: Stopping going down the directory tree! More than {} levels... ".format(MAXDEPTH)
				pass

		return filestohadd

	filestohadd = GetListOfFiles(options.path)

	if (options.max != -1): 
		filestohadd = filestohadd[0:options.max]

	print filestohadd

#	for file in filelist: 
#		if ".root" in file: 
#			filestohadd.append(remotefolder+file)

	#if options.debug: print filestohadd

	#allfiles = " ".join(filestohadd)

	#command = haddcommand+allfiles

	#print command

	#os.system(command)

	print "Starting to add files ... "

	if (not options.batch): HoldUntilKeyPress()

	if (len(filestohadd) > MAXARGSLIMIT): 
		# need to split into smaller chunks to not hit the max arguments limit
		filestohadd_split = SplitFileList(filestohadd)
		print filestohadd_split
		print "Number of chunks: {}".format(len(filestohadd_split))

		intermediatefiles = []
		for i, item in enumerate(filestohadd_split): 
			name = options.basename.replace(".root", "")+"_chunk{}.root".format(i)
			intermediatefiles.append(name)
			print "Length of list: {}".format(len(item))
			print "Name: {}".format(name)
			if (not options.batch): HoldUntilKeyPress()
			HaddFilesInteractive(item, name)

		HaddFilesInteractive(intermediatefiles, options.basename)
			
	else: 
		#if (not options.batch): HoldUntilKeyPress()
		HaddFilesInteractive(filestohadd, options.basename)


	


	

