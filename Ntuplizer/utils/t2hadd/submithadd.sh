#! /bin/bash
# This is my batch script
#SBATCH --mem=2400
#SBATCH --account=t3
#SBATCH --cpus-per-task=8
#SBATCH --time=12:00:00
#SBATCH --partition=standard

# now start our executable
RANDOMSTRING=$(echo $RANDOM | md5sum | head -c 20; echo;)
PATTERN=""

PRODNAME=${1}
LOGFILE=/work/mhuwiler/software/Analysis/CMSSW_11_1_0/src/EXOVVNtuplizerRunII/Ntuplizer/runhadd$PRODNAME.log
FOLDER=/scratch/mhuwiler/Analysis/production/${RANDOMSTRING}/
FILENAME=${PRODNAME}.root
DESTINATION=/work/mhuwiler/software/Analysis/CMSSW_11_1_0/src/EXOVVNtuplizerRunII/Ntuplizer/submit/
PATTERN=${3}
NEVENTS=100000

# Usage: 
# sbatch submithadd.sh ProductionName /pnfs/lcg.cscs.ch/cms/trivcat//store/user/mhuwiler/DATA/BtoDstarTauNu/TauSelection/FirstRun/ParkingBPH2/ParkingBPH2_Run2018B-UL2018_MiniAODv2-v1ULFirstWithFix/220906_152308/

echo Starting job

mkdir -p $FOLDER

STARTTIME=$(date +%s.%N)
#cmsRun config_MCfull.py 2>&1 | tee runtest.log
if [ -z "$PATTERN" ]; then
	python t2hadd.py ${2} --name ${FOLDER}$FILENAME -b --debug --force 2>&1 | tee $LOGFILE
else 
	python t2hadd.py ${2} --name ${FOLDER}$FILENAME -b --debug --force --pattern "${PATTERN}" 2>&1 | tee $LOGFILE
fi

echo "Working node: "$(hostname) >> $LOGFILE
ENDTIME=$(date +%s.%N)
echo "Execution time:" $(date -u -d "0 $ENDTIME sec - $STARTTIME sec" +"%H:%M:%S") >> $LOGFILE

cp ${FOLDER}${FILENAME} ${DESTINATION}${FILENAME}
cp ${LOGFILE} ${DESTINATION}
rm -r ${FOLDER}

