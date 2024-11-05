#!/bin/bash


T2LOCATION=root://storage01.lcg.cscs.ch/pnfs/lcg.cscs.ch/cms/trivcat/ #${T2STORE}
EOS_MGM_URL=root://eosuser.cern.ch/

USEXROOTD=true

smartmounteos() 
{
	if [ ! -d /eos/home-m/mhuwiler/ ]; then
        mounteos
        sleep 2s
	fi
}

smartproxy() 
{
	TIMETHRESHOLD=50
	if [[ $(voms-proxy-info --all | grep timeleft | cut -d ":" -f 2 | tr -s " \t" | sort -n | head -n 1) -le $TIMETHRESHOLD ]]; then
		proxy
	fi
}

push() 
{
	FILE=all.root
	VERSION=${1}
	DESTNAME=${2}
	PRODNAME=$(cat "./RootFile.txt")
	if [ ! -z $PRODNAME ]; then
		FILE=${PRODNAME}.root
		DESTNAME=$FILE
	fi

	DESTINATION=/eos/user/m/mhuwiler/DoctoralThesis/Analysis/data/${VERSION} #/eos/home-m/mhuwiler/DoctoralThesis/Analysis/data/${VERSION}

	echo "Copying file '${FILE}' to eos with version '${VERSION}' and destination name '${DESTNAME}'"

	if [ $USEXROOTD = true ]; then
		smartproxy

		xrdfs $EOS_MGM_URL mkdir -p /${DESTINATION}/

		xrdcp -f $FILE $EOS_MGM_URL/$DESTINATION/$DESTNAME

	else
		smartmounteos

		mkdir -p $DESTINATION

		cp $FILE $DESTINATION/$DESTNAME
	fi
}

pushcustom() 
{
	FILE=${1}
	VERSION=${2}
	
	DESTINATION=/eos/user/m/mhuwiler/DoctoralThesis/Analysis/data/${VERSION}

	NEEDCLEAN=false
	if [[ $# -ge 3 ]]; then
		#DESTINATION=$DESTINATION/${3}
		cp $FILE $3
		FILE=${3}
		NEEDCLEAN=true
	fi

	echo "Copying file '${FILE}' to eos with version ${VERSION}"

	if [ $USEXROOTD = true ]; then
		smartproxy

		xrdfs $EOS_MGM_URL mkdir -p /${DESTINATION}/

		xrdcp $FILE $EOS_MGM_URL/$DESTINATION
	else
		smartmounteos
		
		mkdir -p $DESTINATION	

		cp $FILE $DESTINATION
	fi

	if [ $USEXROOTD = true ]; then
		rm $FILE
	fi
}

getgenlog() 
{
	MAXNUM=200
	USERNAME=${USER}
	DEST=.
	if [[ $# -ge 2 ]]; then
		MAXNUM=${2}
	fi
	if [[ $# -ge 3 ]]; then
		USERNAME=${3}
	fi
	if [[ $# -ge 4 ]]; then
		DEST=${4}
	fi

	if [ -f "${DEST}/provenance.txt" ]; then
    	echo "The destination specified was already used. Are you sure you want to proceed?"
    	read -p "Do you want to proceed? (y/n) " yn
    	if [ $yn == y ]; then
    		rm -r ${DEST}
    	else 
    		echo "Aborting."
    		return 1
    	fi
	fi

	mkdir -p $DEST

	echo ${1} > ${DEST}/provenance.txt

	mkdir -p $DEST
	
	list=$(eval echo $T2LOCATION/store/user/${USERNAME}/production/Analysis/${1}/0000/gensim_{1..${MAXNUM}}.log)

	for file in $list; do 
		echo $file 
		gfal-copy -t 20 $file $DEST ; 
	done

	cat $DEST/gensim_* | grep "Filter efficiency (taking into account weights)" > $DEST/summaryfiltereffs.txt
}

getgeneff()
{
	MAXNUM=200
	USERNAME=${USER}
	DEST=/work/mhuwiler/data/Analysis/filtereffs/
	DATABASE=/eos/home-m/mhuwiler/DoctoralThesis/Analysis/normalisation/automatic/
	PROD=${1}
	if [[ $# -ge 2 ]]; then
		MAXNUM=${2}
	fi
	if [[ $# -ge 3 ]]; then
		USERNAME=${3}
	fi
	if [[ $# -ge 4 ]]; then
		DEST=${4}
	fi
	if [[ $# -ge 5 ]]; then
		DATABASE=${5}
	fi
	PRODUCTION=${PROD}

	IFS='/' tokens=( $PRODUCTION ) # Separate the string according to '/' 
	if [[ ${#tokens[@]} -ne 3 ]]; then # If the array does not contain 2 elements 
		echo "ERROR: Incomplete production path. "
		#exit 1
	fi
	NAME="${tokens[0]}" # Setting CONFIGFILE as the second element of the array
	IFS=" "

	DESTINATION=${DEST}/${NAME}

	getgenlog ${PROD} ${MAXNUM} ${USERNAME} ${DESTINATION}

	smartmounteos

	. utils/filtereffs/ProdNameMapping.sh
	#for sound in "${!PRODNAMEMAPPING[@]}"; do echo "$sound - ${PRODNAMEMAPPING[$sound]}"; done
	SAMPLE="${PRODNAMEMAPPING[$NAME]}"
	echo $SAMPLE
	if [[ ${SAMPLE} == "" ]]; then
		SAMPLE=${NAME}
	fi

	python utils/filtereffs/extractFilterEff.py --file ${DESTINATION}/summaryfiltereffs.txt --sample ${NAME} --out ${DATABASE}

}

pushgenlog() 
{
	NAME=""
	if [[ $# -ge 1 ]]; then
		NAME=${1}
	else
		result=${PWD##*/}          # to assign to a variable
		result=${result:-/}
		NAME=${result}
	fi

	smartmounteos	

	FILENAME=/eos/home-m/mhuwiler/DoctoralThesis/Analysis/normalisation/${NAME}.txt
	if [ -f "$FILENAME" ]; then
    	echo "$FILENAME exists."
    	read -p "Do you want to proceed? (y/n) " yn
    	if [ $yn == y ]; then
    		:
    	else 
    		echo "Aborting."
    		return 1
    	fi
	fi

	cp ./summaryfiltereffs.txt $FILENAME
}

getlumireport()
(
	#OLDDIR=${PWD}
	#OLDCMSENV=${CMSSW_BASE}
	#exec "cd /work/mhuwiler/software/Analysis/production/CMSSW_11_1_0/src/EXOVVNtuplizerRunII/Ntuplizer/Grid/${1}; crab report; cp results/processedLumis.json"
	cd /work/mhuwiler/software/Analysis/production/CMSSW_11_1_0/src/EXOVVNtuplizerRunII/Ntuplizer/Grid/${1}
	cmsenv
	crab report
	ERA=""
	STREAM=""
	WS=""
	if [[ ${1} =~ "WS" ]]; then
		WS="WS"
	fi
	IFS='_-' tokens=( ${1} ) # Separate the string according to '/' 
	for item in "${tokens[@]}"
	do
  		#echo "Key for fruits array is: $item"
  		if [[ $item =~ "ParkingBPH" ]]; then
  			ERA=$(sed -e 's#.*ParkingBPH\(\)#\1#' <<< "$item")
  		fi
  		if [[ $item =~ "Run2018" ]]; then
  			STREAM=$(sed -e 's#.*Run2018\(\)#\1#' <<< "$item")
  		fi
	done
	IFS=" "
	smartmounteos
	cp results/processedLumis.json /eos/home-m/mhuwiler/DoctoralThesis/Analysis/data/${2}/processedLumisData${ERA}${STREAM}${WS}.json
	#cd $OLDCMSENV
	#cmsenv
	#cd $OLDDIR
)

haddprod() 
{
	USERNAME=${USER}
	PRODNAME=${1}
	DATASET=${2}

	DEST=""
	if [[ $# -ge 3 ]]; then
		DEST=${3}
	fi

	if [[ $# -ge 4 ]]; then
		USERNAME=${4}
	fi

	OLDDIR=${PWD}
	cd $CMSSW_BASE/src/EXOVVNtuplizerRunII/Ntuplizer/utils/t2hadd

	if [[ ${#DATASET} == 2 ]]; then
		STREAMNUMBER=${DATASET: -1:1}
		ERA=${DATASET: -2:1}
		
		sbatch submithadd.sh data${DATASET}${PRODNAME} /pnfs/lcg.cscs.ch/cms/trivcat//store/user/${USERNAME}/production/Analysis/data/ParkingBPH${STREAMNUMBER}/ParkingBPH${STREAMNUMBER}_Run2018${ERA}-UL2018_MiniAODv2-v1${PRODNAME} $DEST

	elif [[ ${#DATASET} == 1 ]]; then
		ERA=${DATASET}

		for STREAMNUMBER in 1 2 3 4 5; do
			sbatch submithadd.sh data${DATASET}${STREAMNUMBER}${PRODNAME} /pnfs/lcg.cscs.ch/cms/trivcat//store/user/${USERNAME}/production/Analysis/data/ParkingBPH${STREAMNUMBER}/ParkingBPH${STREAMNUMBER}_Run2018${ERA}-UL2018_MiniAODv2-v1${PRODNAME} $DEST
		done
	else
		echo "Invalid dataset name: "${DATASET}
	fi


	cd $OLDDIR
}

haddMC() 
{
	USERNAME=${USER}
	PRODNAME=${1}
	DATASET=${2}

	if [[ $# -ge 3 ]]; then
		USERNAME=${3}
	fi

	OLDDIR=${PWD}
	cd $CMSSW_BASE/src/EXOVVNtuplizerRunII/Ntuplizer/utils/t2hadd
	

	sbatch submithadd.sh data${DATASET}${PRODNAME} /pnfs/lcg.cscs.ch/cms/trivcat//store/user/${USERNAME}/production/Analysis/data/${DATASET}/${DATASET}${PRODNAME}

	cd $OLDDIR
}

rmcheckpoints() 
{
	grep -v "^ *Checkpoint" ${1} > stripped.tmp
	mv stripped.tmp ${1}
}

build() 
{
	NCORES=${1:-"4"}
	python GenerateCode.py
	scram b -j ${NCORES}
}

lsprod()
{
	USERNAME=""
	while [[ "$1" =~ "--" ]]; do # Looping over all arguments, see shift
		if [[ $1 =~ "--user" ]]; then # If the argument contains 'config='
			shift
			USERNAME=$1
			shift # Shifting down all command line arguments by 1 entry
		fi
	done
	echo ${USERNAME}
	if [ -z "$USERNAME" ]; then
		USERNAME=${USER}
	fi
	DIR="$T2LOCATION/store/user/${USERNAME}/production/Analysis/$1"
	echo "Listing directory: $DIR"
	COMMAND="LD_LIBRARY_PATH='' PYTHONPATH=''  gfal-ls $COMMAND"
	LD_LIBRARY_PATH='' PYTHONPATH=''  gfal-ls $DIR
}

getprod()
{
	FOLDER="$CMSSW_BASE/src/EXOVVNtuplizerRunII/Ntuplizer/MCprod/"
	USERNAME=""
	while [[ "$1" =~ "--" ]]; do # Looping over all arguments, see shift
		if [[ $1 =~ "--user" ]]; then # If the argument contains 'config='
			shift
			USERNAME=$1
			shift # Shifting down all command line arguments by 1 entry
		fi
	done
	echo ${USERNAME}
	if [ -z "$USERNAME" ]; then
		USERNAME=${USER}
	fi
	PRODUCTION="$1"
	PRODSUFFIX="$2"

	PRODSTRING=$PRODUCTION
	IFS='/' tokens=( $PRODSTRING ) # Separate the string according to '/' 
	if [[ ${#tokens[@]} -ne 3 ]]; then # If the array does not contain 2 elements 
		echo "ERROR: Incomplete production path. "
		#exit 1
	fi
	NAME="${tokens[0]}" # Setting CONFIGFILE as the second element of the array
	IFS=" "

	FILENAME=${FOLDER}PrivateProd${NAME}${PRODSUFFIX}.py
	if [ -f "$FILENAME" ]; then
    	echo "$FILENAME exists."
    	read -p "Do you want to proceed? (y/n) " yn
    	if [ $yn == y ]; then
    		:
    	else 
    		echo "Aborting."
    		return 1
    	fi
	fi
	echo $PRODUCTION
	echo $USERNAME
	echo $FILENAME

	sed "s#{production}#${PRODUCTION}#" $FOLDER/PrivateProdExample.py > $FOLDER/intermediate.py # here using # as separator for sed command
	sed "s/{username}/${USERNAME}/" $FOLDER/intermediate.py > $FILENAME
	rm $FOLDER/intermediate.py

	testprod PrivateProd$NAME$PRODSUFFIX
	
}

testprod() 
{
	FOLDER="$CMSSW_BASE/src/EXOVVNtuplizerRunII/Ntuplizer/MCprod/"
	line=$(head -n 1 $FOLDER/$1.py) 
	filename=`echo "$line" | cut -d'"' -f 2`

	FILENUMBER=1
	if [[ $# -ge 2 ]]; then
		FILENUMBER=${2}
	fi
	newfilename=$(echo $filename | sed "s/MINIAOD_.*.root/MINIAOD_${FILENUMBER}.root/g") 
	echo $newfilename
	LD_LIBRARY_PATH='' PYTHONPATH=''  gfal-ls $T2LOCATION/$newfilename
	if [ $? -ne 0 ]; then
		echo "ERROR: File not existing.  "
		return $?
	fi
}

checkfile() 
{
	root -q ${1} -e "ntuplizer->cd(); tree->GetEntries()"
}

cancelafter() 
{
	squeue -u $USER | awk '{if (NR!=1 && $1 > '$1') {print $1}}' | xargs -n 1 scancel
}

cancelbefore() 
{
	squeue -u $USER | awk '{if (NR!=1 && $1  '$1') {print $1}}' | xargs -n 1 scancel
}

queuefull() 
{
	squeue -u $USER -o '%.18i %.9P %.8j %.8u %.2t %.10M %.6D %16R %V %12p %10y'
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

alias cdlatest='cd "$(ls -td -- */ | head -n 1)"'

export SE=/pnfs/psi.ch/cms/trivcat/store/user/mhuwiler/Analysis/submit
export Ana=/eos/home-m/mhuwiler/DoctoralThesis/Analysis/scripts/Ana

