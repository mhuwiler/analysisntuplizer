#!/bin/bash


push() 
{
	if [ ! -d /eos/home-m/mhuwiler/ ]; then
        mounteos
        sleep 1s
	fi
	FILE=all.root
	DESTNAME=${2}
	PRODNAME=$(cat "./RootFile.txt")
	if [ ! -z $PRODNAME ]; then
		FILE=${PRODNAME}.root
		DESTNAME=$FILE
	fi

	echo "Copying file '${FILE}' to eos with destination name '${DESTNAME}'"

	cp $FILE /eos/home-m/mhuwiler/DoctoralThesis/Analysis/data/${1}/$DESTNAME
}

pushcustom() 
{
	if [ ! -d /eos/home-m/mhuwiler/ ]; then
        mounteos
        sleep 1s
	fi
	FILE=${1}
	#DESTNAME=${2}
	

	echo "Copying file '${FILE}' to eos with version ${2}"

	cp $FILE /eos/home-m/mhuwiler/DoctoralThesis/Analysis/data/${2}/
}

build() 
{
	NCORES=${1:-"4"}
	python GenerateCode.py
	scram b -j ${NCORES}
}

lsprod()
{
	DIR="$T2STORE/store/user/mhuwiler/production/Analysis/$1"
	echo "Listing directory: $DIR"
	COMMAND="LD_LIBRARY_PATH='' PYTHONPATH=''  gfal-ls $COMMAND"
	LD_LIBRARY_PATH='' PYTHONPATH=''  gfal-ls $DIR
}

haddall()
{
	NAME=all.root
	PRODNAME=$(cat "./RootFile.txt")
	if [ ! -z $PRODNAME ]; then
		NAME=${PRODNAME}.root
	fi
	hadd $NAME flatTuple*
}

export SE=/pnfs/psi.ch/cms/trivcat/store/user/mhuwiler/Analysis/submit
export Ana=/eos/home-m/mhuwiler/DoctoralThesis/Analysis/scripts/Ana

