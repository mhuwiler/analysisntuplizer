#! /bin/bash
LOGFILE=runproddata.log
echo Starting job

STARTTIME=$(date +%s.%N)
#cmsRun config_MCfull.py 2>&1 | tee runtest.log
cmsRun config_generic_opt_skimmed.py outfile=flatTupleDataProd20M.root &> runproddata.log

ENDTIME=$(date +%s.%N)
echo "Execution time:" $(date -u -d "0 $ENDTIME sec - $STARTTIME sec" +"%H:%M:%S") >> runproddata.log
