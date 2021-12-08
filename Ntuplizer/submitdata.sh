#! /bin/bash
# This is my batch script
#SBATCH --mem=24000
#SBATCH --account=t3
#SBATCH --cpus-per-task=8
#SBATCH --time=7-00:00:00
#SBATCH --partition=long

# now start our executable

LOGFILE=/work/mhuwiler/software/Analysis/CMSSW_11_1_0/src/EXOVVNtuplizerRunII/Ntuplizer/runproddata100000k.log
FOLDER=/scratch/mhuwiler/Analysis/production/
FILENAME=flatTupleDataProd100M.root
DESTINATION=/work/mhuwiler/software/Analysis/CMSSW_11_1_0/src/EXOVVNtuplizerRunII/Ntuplizer/submit/
NEVENTS=100000000

echo Starting job

mkdir -p $FOLDER

STARTTIME=$(date +%s.%N)
#cmsRun config_MCfull.py 2>&1 | tee runtest.log
cmsRun config_generic_opt_skimmed.py outfile="${FOLDER}${FILENAME}" maxEvents=${NEVENTS} &> $LOGFILE

ENDTIME=$(date +%s.%N)
echo "Execution time:" $(date -u -d "0 $ENDTIME sec - $STARTTIME sec" +"%H:%M:%S") >> $LOGFILE

cp ${FOLDER}${FILENAME} ${DESTINATION}${FILENAME}
rm -r ${FOLDER}

