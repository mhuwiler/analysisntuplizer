#!/bin/bash

PRODNAME=FullMC_$(date "+%Y_%m_%d__%H_%M_%S")


PROCESSBKG=false
PROCESSSIG=false
PROCESSOTHERSIG=false
PROCESSSPECIALSIG=false
REGULARARGUMENTS=()
MODEDEFINED=false

while [[ "$1" != "" ]]; do # Looping over all arguments, see shift
	if [[ $1 == "--BKG" ]]; then 
		PROCESSBKG=true
		MODEDEFINED=true
	elif [[ $1 == "--SIG" ]]; then 
		PROCESSSIG=true
		MODEDEFINED=true
	elif [[ $1 == "--FULLSIG" ]]; then 
		PROCESSSIG=true
		PROCESSSPECIALSIG=true
		MODEDEFINED=true
	elif [[ $1 == "--ALL" ]]; then 
		PROCESSSIG=true
		PROCESSSPECIALSIG=true
		PROCESSBKG=true
		MODEDEFINED=true
	elif [[ $1 == "--FULL" ]]; then 
		PROCESSSIG=true
		PROCESSBKG=true
		MODEDEFINED=true
	else 
		REGULARARGUMENTS+=($1)
	fi

	shift
done

if [[ ${#REGULARARGUMENTS[@]} -ge 1 ]]; then
		PRODNAME=${REGULARARGUMENTS[0]}
fi

if [ $MODEDEFINED = false ]; then
	PROCESSSIG=true
	PROCESSBKG=true
fi

if [ $PROCESSSIG = true ]; then 
	echo "Processing Sig"
	python SubmitMCprod.py --sample Sig --match --name $PRODNAME 
	sleep 2
	python SubmitMCprod.py --sample SigTest --match --name $PRODNAME 
	sleep 2
fi

if [ $PROCESSSPECIALSIG =  true ]; then 
	echo "Processing Sig for training"
	python SubmitMCprod.py --sample SigTrain --match --name $PRODNAME 
	sleep 2
fi

if [ $PROCESSBKG = true ]; then 
	echo "Processing backgrounds"
	python SubmitMCprod.py --sample B0toDstarDs --match --name $PRODNAME --fast
	sleep 2
	python SubmitMCprod.py --sample B0toDstarDsstar --match --name $PRODNAME --fast
	sleep 2
	python SubmitMCprod.py --sample B0toDstarDs1 --match --name $PRODNAME --fast
	sleep 2
	python SubmitMCprod.py --sample B0toDstarDs0star --match --name $PRODNAME --fast
	sleep 2
	python SubmitMCprod.py --sample B0toDstarD --match --name $PRODNAME --fast
	sleep 2
	python SubmitMCprod.py --sample B0toDstarD0K --match --name $PRODNAME --fast
	sleep 2
	python SubmitMCprod.py --sample B0toDstarD0Kstar --match --name $PRODNAME --fast
	sleep 2
	python SubmitMCprod.py --sample B0toDstarDsX --match --name $PRODNAME --fast
	sleep 2
	# Other B backgrounds
	python SubmitMCprod.py --sample ButoDstarXc --match --name $PRODNAME --fast
	sleep 2
	python SubmitMCprod.py --sample ButoDstarDK --match --name $PRODNAME --fast
	sleep 2
	python SubmitMCprod.py --sample BstoDD --match --name $PRODNAME --fast
	sleep 2
	# prompt
	python SubmitMCprod.py --sample B0toDstara1 --match --name $PRODNAME --fast
	sleep 2
	python SubmitMCprod.py --sample B0toDstar3pi --match --name $PRODNAME --fast
	sleep 2
	python SubmitMCprod.py --sample B0toDstar5pi --match --name $PRODNAME --fast
	sleep 2
	python SubmitMCprod.py --sample B0toDstar3pipi0 --match --name $PRODNAME --fast
	sleep 2
fi
