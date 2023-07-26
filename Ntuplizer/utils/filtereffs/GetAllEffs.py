#!/usr/bin/env python
from __future__ import division, print_function


import os


sourcecommand = ". ~/.bashrc; . $CMSSW_BASE/src/EXOVVNtuplizerRunII/Ntuplizer/bashext.sh;"


from masterProds import masterprods as masterproductions
for key, element in masterproductions.iteritems():
	os.system(sourcecommand+"getgeneff {} 10".format(element))

