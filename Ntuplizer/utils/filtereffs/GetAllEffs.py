#!/usr/bin/env python
from __future__ import division, print_function


import os


sourcecommand = ". ~/.bashrc; . $CMSSW_BASE/src/EXOVVNtuplizerRunII/Ntuplizer/bashext.sh;"


if __name__ == "__main__":

	from argparse import ArgumentParser
	parser = ArgumentParser(description="GetAllEffs")
	parser.add_argument("--username", dest="username", action="store", type=str, default="mhuwiler", help="Which username the files were stored with")
	parser.add_argument("--destination", dest="destination", action="store", type=str, default="/work/mhuwiler/data/Analysis/filtereffs/", help="Where to create temporary folder for gen logs")
	parser.add_argument("--num", dest="num", action="store", type=int, default=200, help="Number of gen logs to use for average")

	options = parser.parse_args()


	from masterProds import masterprods as masterproductions
	for key, element in masterproductions.iteritems():
		os.system(sourcecommand+"getgeneff {} {} {} {}".format(element, options.num, options.username, options.destination))

