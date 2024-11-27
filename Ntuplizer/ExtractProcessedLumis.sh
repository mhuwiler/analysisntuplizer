PROD=test
VERSION=v7
COMMAND=report

if [[ $# -ge 1 ]]; then
	PROD=${1}
fi
if [[ $# -ge 2 ]]; then
	VERSION=${2}
fi


#. CheckProds.sh $PROD $COMMAND

mkdir TMP 

cp Grid/crab_ParkingBPH1_Run2018D-UL2018_MiniAODv2-v1_ParkingBPHULD_${PROD}/results/processedLumis.json TMP/processedLumisD1.json
cp Grid/crab_ParkingBPH2_Run2018D-UL2018_MiniAODv2-v1_ParkingBPHULD_${PROD}/results/processedLumis.json TMP/processedLumisD2.json
cp Grid/crab_ParkingBPH3_Run2018D-UL2018_MiniAODv2-v1_ParkingBPHULD_${PROD}/results/processedLumis.json TMP/processedLumisD3.json
cp Grid/crab_ParkingBPH4_Run2018D-UL2018_MiniAODv2-v1_ParkingBPHULD_${PROD}/results/processedLumis.json TMP/processedLumisD4.json
cp Grid/crab_ParkingBPH5_Run2018D-UL2018_MiniAODv2-v1_ParkingBPHULD_${PROD}/results/processedLumis.json TMP/processedLumisD5.json

. bashext.sh 

for filename in TMP/*; do
	pushcustom $filename $VERSION

done

rm -r TMP
