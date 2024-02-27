#!/bin/bash

if [[ $# -lt 2 ]]; then
	echo "ERROR: You need to provide at least the sample, and the name for the production (2 arguments) to the script, e.g.: . submitDataProdAutomatic.sh D productionName"
	return 10
fi

cmsenv
voms-proxy-init  --voms cms --valid 190:00:00

FILENAME=SendToMarc_$(date "+%Y_%m_%d__%H_%M_%S").txt

echo "" > $FILENAME

SAMPLE=${1}
NAME=${2}

. submitToGrid.sh $1 $2 | tee -a $FILENAME


while IFS="" read -r p || [ -n "$p" ]
do
  	printf '%s\n' "$p"
  	IFS='/' tokens=( $p ) # Separate the string according to '/' 
	if [[ ${#tokens[@]} -ne 4 ]]; then # If the array does not contain 2 elements 
		echo "ERROR: Incomplete dataset path path: $p"
		#exit 1
	fi
	#NAME="${tokens[0]}" # Setting CONFIGFILE as the second element of the array
	crab status -d Grid/crab_${tokens[1]}_${tokens[2]}_ParkingBPHUL${SAMPLE}_${NAME} | tee -a $FILENAME
	IFS=""
done < samples/ParkingBPHUL${SAMPLE}.txt



