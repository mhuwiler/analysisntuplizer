COMMAND=status
PROD=test

if [[ $# -ge 1 ]]; then
	PROD=${1}
fi
if [[ $# -ge 2 ]]; then
	COMMAND=${2}
fi


crab ${COMMAND} -d Grid/crab_ParkingBPH1_Run2018D-UL2018_MiniAODv2-v1_ParkingBPHULD_${PROD}
crab ${COMMAND} -d Grid/crab_ParkingBPH2_Run2018D-UL2018_MiniAODv2-v1_ParkingBPHULD_${PROD}
crab ${COMMAND} -d Grid/crab_ParkingBPH3_Run2018D-UL2018_MiniAODv2-v1_ParkingBPHULD_${PROD}
crab ${COMMAND} -d Grid/crab_ParkingBPH4_Run2018D-UL2018_MiniAODv2-v1_ParkingBPHULD_${PROD}
crab ${COMMAND} -d Grid/crab_ParkingBPH5_Run2018D-UL2018_MiniAODv2-v1_ParkingBPHULD_${PROD}
