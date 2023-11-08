#!/bin/bash

if [[ $# -lt 2 ]]; then
	echo "ERROR: You need to provide at least the sample, and the name for the production (2 arguments) to the script, e.g.: . submitToGrid.sh D2 productionName"
	return 10
fi

SAMPLE=${1}
NAME=${2}

set -- ""
. /cvmfs/cms.cern.ch/crab3/crab.sh

python submit_all_opt.py -d Grid -c config_MCofficialRequest.py -f samples/ParkingBPHUL${SAMPLE}.txt --isData -s "${NAME}"
