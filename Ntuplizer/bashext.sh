
push() 
{
	if [ ! -d /eos/home-m/mhuwiler/ ]; then
        mounteos
	fi

	cp all.root /eos/home-m/mhuwiler/DoctoralThesis/Analysis/data/${2}/${1}
}

build() 
{
	python GenerateCode.py
	scram b -j4
}

export SE=/pnfs/psi.ch/cms/trivcat/store/user/mhuwiler/Analysis/submit
export Ana=/eos/home-m/mhuwiler/DoctoralThesis/Analysis/scripts/Ana

