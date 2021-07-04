#! /bin/bash
# This is my batch script
#SBATCH --mem=24000
#SBATCH --account=t3
#SBATCH --cpus-per-task=8
#SBATCH --time=12:00:00
#SBATCH --partition=standard

# now start our executable

LOGFILE=runprodMCfull.log
FOLDER=/scratch/mhuwiler/Analysis/production/
FILENAME=flatTupleMCAllFullProd.root
DESTINATION=/work/mhuwiler/software/Analysis/production/CMSSW_10_6_8/src/EXOVVNtuplizerRunII/Ntuplizer/prodoutput/
NEVENTS=-1
NTHREADS=8

echo Starting job

mkdir -p $FOLDER

STARTTIME=$(date +%s.%N)
#cmsRun config_MCfull.py 2>&1 | tee runtest.log
cmsRun config_MCfull.py outfilename="${FOLDER}${FILENAME}" N=${NEVENTS} nThreads=${NTHREADS} &> $LOGFILE

ENDTIME=$(date +%s.%N)
echo "Execution time:" $(date -u -d "0 $ENDTIME sec - $STARTTIME sec" +"%H:%M:%S") >> $LOGFILE

cp ${FOLDER}${FILENAME} ${DESTINATION}${FILENAME}
rm -r ${FOLDER}

