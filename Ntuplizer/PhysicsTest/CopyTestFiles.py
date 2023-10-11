#!/usr/bin/env python

import os
import FilesForTesting as files

destination = "/eos/home-m/mhuwiler/data/Analysis/ci-cd/testfiles1"

for file in files.FILES: 
	os.system(os.path.expandvars("xrdcp $T2STORE/{} {}".format(file, destination)))

