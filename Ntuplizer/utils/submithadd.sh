#! /bin/bash
# This is my batch script
#SBATCH --mem=2400
#SBATCH --account=t3
#SBATCH --cpus-per-task=8
#SBATCH --time=12:00:00
#SBATCH --partition=standard

# now start our executable
RANDOMSTRING=$(echo $RANDOM | md5sum | head -c 20; echo;)

PRODNAME=haddtest
LOGFILE=/work/mhuwiler/software/Analysis/CMSSW_11_1_0/src/EXOVVNtuplizerRunII/Ntuplizer/run$PRODNAME.log
FOLDER=/scratch/mhuwiler/Analysis/production/${RANDOMSTRING}/
FILENAME=ParkingBPH1Run2018B.root
DESTINATION=/work/mhuwiler/software/Analysis/CMSSW_11_1_0/src/EXOVVNtuplizerRunII/Ntuplizer/submit/
NEVENTS=100000

echo Starting job

mkdir -p $FOLDER

STARTTIME=$(date +%s.%N)
#cmsRun config_MCfull.py 2>&1 | tee runtest.log
python t2hadd.py /pnfs/lcg.cscs.ch/cms/trivcat/store/user/mhuwiler/DATA/BtoDstarTauNu/TauSelection/TestMCOfficialSubmission/ParkingBPH1/ -b --debug --force 2>&1 | tee $LOGFILE

echo "Working node: "$(hostname) >> $LOGFILE
ENDTIME=$(date +%s.%N)
echo "Execution time:" $(date -u -d "0 $ENDTIME sec - $STARTTIME sec" +"%H:%M:%S") >> $LOGFILE

cp ${FOLDER}${FILENAME} ${DESTINATION}${FILENAME}
cp ${FILENAME} ${DESTINATION}${FILENAME}
cp ${LOGFILE} ${DESTINATION}
rm -r ${FOLDER}

