#!/bin/bash

PRODNAME=FullMC_$(date "+%Y_%m_%d__%H_%M_%S")

if [[ $# -ge 1 ]]; then
		PRODNAME=${1}
fi

python SubmitMCprod.py --sample Sig --match --name $PRODNAME 
sleep 2
python SubmitMCprod.py --sample SigTest --match --name $PRODNAME 
sleep 2
python SubmitMCprod.py --sample SigTrain --match --name $PRODNAME 
sleep 2
python SubmitMCprod.py --sample B0toDstarDs --match --name $PRODNAME --fast
sleep 2
python SubmitMCprod.py --sample B0toDstarDsstar --match --name $PRODNAME --fast
sleep 2
python SubmitMCprod.py --sample B0toDstarDs1 --match --name $PRODNAME --fast
sleep 2
python SubmitMCprod.py --sample B0toDstarDs0star --match --name $PRODNAME --fast
sleep 2
python SubmitMCprod.py --sample B0toDstarD --match --name $PRODNAME --fast
sleep 2
python SubmitMCprod.py --sample B0toDstarD0K --match --name $PRODNAME --fast
sleep 2
python SubmitMCprod.py --sample B0toDstarD0Kstar --match --name $PRODNAME --fast
sleep 2
python SubmitMCprod.py --sample B0toDstarDsX --match --name $PRODNAME --fast
sleep 2
# Other B backgrounds
python SubmitMCprod.py --sample ButoDstarXc --match --name $PRODNAME --fast
sleep 2
python SubmitMCprod.py --sample ButoDstarDK --match --name $PRODNAME --fast
sleep 2
python SubmitMCprod.py --sample BstoDD --match --name $PRODNAME --fast
sleep 2
# prompt
python SubmitMCprod.py --sample B0toDstara1 --match --name $PRODNAME --fast
sleep 2
python SubmitMCprod.py --sample B0toDstar3pi --match --name $PRODNAME --fast
sleep 2
python SubmitMCprod.py --sample B0toDstar5pi --match --name $PRODNAME --fast
sleep 2
python SubmitMCprod.py --sample B0toDstar3pipi0 --match --name $PRODNAME --fast
sleep 2
