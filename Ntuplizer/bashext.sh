
push() 
{
	if [ ! -d /eos/home-m/mhuwiler/ ]; then
        mounteos
	fi

	cp all.root /eos/home-m/mhuwiler/DoctoralThesis/Analysis/data/${2}/${1}
}

build() 
{
	NCORES=${1:-"4"}
	python GenerateCode.py
	scram b -j ${NCORES}
}

lsprod()
{
	DIR="$T2STORE/store/user/mhuwiler/production/Analysis/$1"
	echo "Listing directory: $DIR"
	COMMAND="LD_LIBRARY_PATH='' PYTHONPATH=''  gfal-ls $COMMAND"
	LD_LIBRARY_PATH='' PYTHONPATH=''  gfal-ls $DIR
}

haddall()
{
	NAME=all.root
	PRODNAME=$(cat "./RootFile.txt")
	if [ ! -z $PRODNAME ]; then
		NAME=${PRODNAME}.root
	fi
	hadd $NAME flatTuple*
}

export SE=/pnfs/psi.ch/cms/trivcat/store/user/mhuwiler/Analysis/submit
export Ana=/eos/home-m/mhuwiler/DoctoralThesis/Analysis/scripts/Ana

