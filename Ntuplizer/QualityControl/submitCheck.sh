#! /bin/bash
# This is my batch script
#SBATCH --mem=24000
#SBATCH --account=t3
#SBATCH --cpus-per-task=8
#SBATCH --time=1:00:00
#SBATCH --partition=short

# now start our executable

LOGFILE=./CheckFiles${1}-${2}.log
FOLDER=/work/mhuwiler/software/Analysis/CMSSW_10_6_8/src/EXOVVNtuplizerRunII/Ntuplizer/QualityControl
#FILENAME=GENSIMtauola.root
#DESTINATION=/work/mhuwiler/software/Analysis/CMSSW_10_6_8/src/EXOVVNtuplizerRunII/Ntuplizer/QualityControl

echo Starting job

mkdir -p $FOLDER

echo "Checking files from ${1} to ${2} now"

STARTTIME=$(date +%s.%N)
#cmsRun config_MCfull.py 2>&1 | tee runtest.log
python ../CheckFiles.py --min ${1} --max ${2}

ENDTIME=$(date +%s.%N)
echo "Execution time:" $(date -u -d "0 $ENDTIME sec - $STARTTIME sec" +"%H:%M:%S") >> $LOGFILE

echo "\n All files OK "



