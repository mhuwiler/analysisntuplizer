#! /bin/bash
# This is my batch script
#SBATCH --mem=2400
#SBATCH --account=t3
#SBATCH --cpus-per-task=8
#SBATCH --time=12:00:00
#SBATCH --partition=standard

# now start our executable
RANDOMSTRING=$(echo $RANDOM | md5sum | head -c 20; echo;)

LOGFILE=./runMCproduction${3}${1}-${2}.log
FOLDER=/scratch/mhuwiler/Analysis/production/${RANDOMSTRING}/
FILENAME=flatTuple${3}${1}-${2}.root
DESTINATION=root://t3dcachedb03.psi.ch//pnfs/psi.ch/cms/trivcat/store/user/mhuwiler/Analysis/submit/production${3}/ #/work/mhuwiler/data/Analysis/DataProd/ #root://t3dcachedb03.psi.ch//pnfs/psi.ch/cms/trivcat/store/user/mhuwiler/Analysis/submit/production${3}/ #/work/mhuwiler/software/Analysis/CMSSW_10_6_8/src/EXOVVNtuplizerRunII/Ntuplizer/submit/production${3}/

LOGFILENAME=$LOGFILE
LOGFILE=$FOLDER$LOGFILE

RETRY=3

echo Starting job

mkdir -p ${FOLDER}

#mkdir -p ${DESTINATION}
xrdfs t3dcachedb03.psi.ch mkdir -p /${DESTINATION}/
xrdfs t3dcachedb03.psi.ch mkdir -p /${DESTINATION}logs/

STARTTIME=$(date +%s.%N)
#cmsRun config_MCfull.py 2>&1 | tee runtest.log
cmsRun config_generic_opt_skimmed.py outfilename=${FOLDER}${FILENAME} min=${1} max=${2} nThreads=8 &> $LOGFILE

ENDTIME=$(date +%s.%N)
echo "Execution time:" $(date -u -d "0 $ENDTIME sec - $STARTTIME sec" +"%H:%M:%S") >> $LOGFILE

root -l -q ${FOLDER}${FILENAME} &>> $LOGFILE
#cp ${FOLDER}${FILENAME} ${DESTINATION}${FILENAME}
#cp ${LOGFILE} ${DESTINATION}/${LOGFILE}
if [[ ${DESTINATION} != "root://"* ]]; then
	mkdir -p ${DESTTINATION}
fi
xrdcp -f -C adler32 ${FOLDER}${FILENAME} ${DESTINATION}${FILENAME}
STATUS=$?
COUNT=0
while [ $STATUS -ne 0 ] && [ $COUNT -le $RETRY ]
do
	xrdcp -f -C adler32 ${FOLDER}${FILENAME} ${DESTINATION}${FILENAME}
	STATUS=$?
	sleep 30s
	((COUNT++))
done
xrdcp -f -C adler32 ${LOGFILE} ${DESTINATION}logs/${LOGFILENAME}
STATUS=$?
COUNT=0
while [ $STATUS -ne 0 ] && [ $COUNT -le $RETRY ]
do
	xrdcp -f -C adler32 ${LOGFILE} ${DESTINATION}logs/${LOGFILENAME}
	STATUS=$?
	sleep 30s
	((COUNT++))
done
#sleep 180s
rm -r ${FOLDER}
