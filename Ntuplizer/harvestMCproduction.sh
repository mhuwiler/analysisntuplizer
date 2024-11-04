#!/bin/bash


if [[ $# -lt 2 ]]; then
		echo -e "ERROR: too few arguments! Usage:\n harvestMCproduction.sh [production name] [version]"
		return 1
fi

PRODNAME=${1}

VERSION=${2}

DEST=""
if [[ $# -ge 3 ]]; then
	DEST=${3}
fi


PRODLOCATION=/pnfs/psi.ch/cms/trivcat/store/user/mhuwiler/Analysis/submit/

. bashext.sh

#USEXROOTD=true # enfore usage of a given protocol


haddsample() 
(
	cd ${PRODLOCATION}production${1}${2}
	haddall
	push ${3}
	sleep 5
)





SAMPLES=( Sig SigTest SigTrain B0toDstarDs B0toDstarDsstar B0toDstarDs1 B0toDstarDs0star B0toDstarD B0toDstarD0K B0toDstarD0Kstar B0toDstarDsX ButoDstarXc ButoDstarDK BstoDD B0toDstara1 B0toDstar3pi B0toDstar3pipi0 B0toDstar5pi)


#smartmounteos 

for item in ${SAMPLES[@]}; do
	haddsample $item $PRODNAME $VERSION
	if [ "$DEST" != "" ]; then
		push $DEST
	fi
done
