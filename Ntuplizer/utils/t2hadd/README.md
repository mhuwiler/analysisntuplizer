# T2hadd

This tool was written to hadd files that were staged out to the Tier2 centre, e.g. by a grid job, and make a few local files. It also contains a script to submit a job with slurm to the tier3 PSI batch system. 

## Usage 

The minimal set of arguments to provide are the remote folder, as well as well as the output file name: 

	python t2hadd.py /pnfs/lcg.cscs.ch/cms/trivcat/store/user/mhuwiler/folder/on/storage/element --name output.root

In addition, the following settings can be provided: 

`--server` (default: `root://storage01.lcg.cscs.ch/`): the XRootD server to access the files  
`--force` (default: `false`): overwrite output file if existing (forwarded to hadd)  
`--skiperror` (defalt: `false`): ignore bad input files (forwarded to hadd)  
`-b` or `--batch` (default: `false`): disactivate interactive behaviour  
`--debug` (default: `false`): print debugging output  


## Submission to batch system

The script `submithadd.sh` will submit the hadd process to the batchsystem. It wraps the `t2hadd.py` script, and takes two positional arguments, the output file name and the folder containing the files to be added. 

	sbatch submithadd.sh output.root /pnfs/lcg.cscs.ch/cms/trivcat/store/user/mhuwiler/folder/on/storage/element

It will by default submit a standard job (12 hours). The parameters can be tweaked in the file. 

