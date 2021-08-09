#! /bin/bash
# This is my batch script
#SBATCH --mem=24000
#SBATCH --account=t3
#SBATCH --cpus-per-task=4
#SBATCH --time=12:00:00
#SBATCH --partition=standard

# now start our executable

LOGFILE=./runMCproduction${3}${1}-${2}.log
FOLDER=/scratch/mhuwiler/Analysis/production/
FILENAME=flatTuple${3}${1}-${2}.root
DESTINATION=/work/mhuwiler/software/Analysis/CMSSW_10_6_8/src/EXOVVNtuplizerRunII/Ntuplizer/submit/production${3}/

echo Starting job

mkdir -p $FOLDER

mkdir -p $DESTINATION

sleep 2

STARTTIME=$(date +%s.%N)
#cmsRun config_MCfull.py 2>&1 | tee runtest.log
cmsRun config_MCfrag.py outfilename=${FOLDER}$FILENAME min=${1} max=${2} nThreads=4 &> $LOGFILE

ENDTIME=$(date +%s.%N)
echo "Execution time:" $(date -u -d "0 $ENDTIME sec - $STARTTIME sec" +"%H:%M:%S") >> $LOGFILE

cp ${FOLDER}${FILENAME} ${DESTINATION}${FILENAME}
cp ${LOGFILE} ${DESTINATION}/${LOGFILE}
rm -r ${FOLDER}

