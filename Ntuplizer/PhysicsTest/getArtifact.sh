#!/bin/bash

# Useful resources:

# https://stackoverflow.com/questions/53837426/gitlab-how-can-i-programatically-download-the-artifacts-issued-at-end-of-ci-pip
# https://stackoverflow.com/questions/71051029/download-the-latest-artifacts-of-failed-gitlab-pipeline

LASTSUCCESSFUL=0
MINIMUM=0
NUMBER=20

while [ "$1" != "" ]; do # Looping over all arguments, see shift
	if [[ $1 == "-s" ]]; then # We want the last successful pipeline 
		LASTSUCCESSFUL=1
	elif [[ $1 =~ "--min" ]]; then # If the argument contains 'config='
		shift 
		MINIMUM=$1 
		echo $MINIMUM
	else 
		echo "WARNING: Unknown argument: $1"
	fi

	shift

done

START=$(( ${MINIMUM}*3 ))
STOP=$(($START+$NUMBER))
echo $START


#curl --location --header "PRIVATE-TOKEN: glpat-CTEZEUmavbjRJxk_RQYk" "https://gitlab.cern.ch/api/v4/projects/mhuwiler%2FEXOVVNtuplizerRunII/jobs/artifacts/majorRefactoring/download?job=26662974"

for i in $(eval echo {$START..$STOP}); do # there are 3 jobs per pipeline so the numbers need to be multiplied by 3 
	LAST_PIPELINE_ID=$(curl -s --header "PRIVATE-TOKEN: $(echo $CITOKEN | base64 -d )" "https://gitlab.cern.ch/api/v4/projects/mhuwiler%2FEXOVVNtuplizerRunII/pipelines?per_page=100" | jq ".[${i}].id") #jq ".[]| select(.status==\"success\").id" | head -n 1
	COMMIT=$(curl -s --header "PRIVATE-TOKEN: $(echo $CITOKEN | base64 -d )" "https://gitlab.cern.ch/api/v4/projects/mhuwiler%2FEXOVVNtuplizerRunII/pipelines?per_page=100" | jq -r ".[${i}].sha")
	if [ $LASTSUCCESSFUL -ne "0" ]; then
		LAST_PIPELINE_ID=$(curl -s --header "PRIVATE-TOKEN: $(echo $CITOKEN | base64 -d )" "https://gitlab.cern.ch/api/v4/projects/mhuwiler%2FEXOVVNtuplizerRunII/pipelines?per_page=100" | jq "[.[] | select(.status==\"success\")] | .[${i}] | .id") #jq "[.[] | select(.status==\"success\")] | first | .id"
		COMMIT=$(curl -s --header "PRIVATE-TOKEN: $(echo $CITOKEN | base64 -d )" "https://gitlab.cern.ch/api/v4/projects/mhuwiler%2FEXOVVNtuplizerRunII/pipelines?per_page=100" | jq -r "[.[] | select(.status==\"success\")] | .[${i}] | .sha")
	fi
	echo $LAST_PIPELINE_ID

	JOB_ID=$(curl -s --header "PRIVATE-TOKEN: glpat-CTEZEUmavbjRJxk_RQYk" https://gitlab.cern.ch/api/v4/projects/mhuwiler%2FEXOVVNtuplizerRunII/pipelines/$LAST_PIPELINE_ID/jobs | jq '.[] | select(.name=="run_code") | .id')
	echo $JOB_ID

	curl -L -f --header "PRIVATE-TOKEN: glpat-CTEZEUmavbjRJxk_RQYk" "https://gitlab.cern.ch/api/v4/projects/mhuwiler%2FEXOVVNtuplizerRunII/jobs/${JOB_ID}/artifacts" --output artifacts.zip

	if [ $? -eq 0 ]; then
		DATE=$(date +"%Y_%m_%d__%H_%M_%S")
		NAME=flatTuple_${DATE}_${COMMIT}.root
		echo $NAME
		unzip artifacts.zip
		mv CMSSW_11_1_0/src/EXOVVNtuplizerRunII/Ntuplizer/flatTuple.root $NAME
		rm -r CMSSW_11_1_0/
		rm artifacts.zip
		return $?
	else 
		echo "Artifact not found, looking into previous job..."
	fi

done #26662974 

#curl -L -f --header "PRIVATE-TOKEN: glpat-CTEZEUmavbjRJxk_RQYk" "https://gitlab.cern.ch/api/v4/projects/mhuwiler%2FEXOVVNtuplizerRunII/jobs/artifacts/majorRefactoring/download?job=physics_test" #Working for latest if present? 

