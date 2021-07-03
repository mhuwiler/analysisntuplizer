#! /bin/bash
LOGFILE=runproddatatest.log
FOLDER=/scratch/mhuwiler/Analysis/production/
FILENAME=flatTupleDataProdTest.root
DESTINATION=/work/mhuwiler/software/Analysis/production/CMSSW_10_6_8/src/EXOVVNtuplizerRunII/Ntuplizer/prodoutput/

echo Starting job

mkdir -p $FOLDER

STARTTIME=$(date +%s.%N)
#cmsRun config_MCfull.py 2>&1 | tee runtest.log
cmsRun config_generic_opt_skimmed.py outfile="${FOLDER}${FILENAME}" maxEvents=10 &> $LOGFILE

ENDTIME=$(date +%s.%N)
echo "Execution time:" $(date -u -d "0 $ENDTIME sec - $STARTTIME sec" +"%H:%M:%S") >> $LOGFILE

cp ${FOLDER}${FILENAME} ${DESTINATION}${FILENAME}
