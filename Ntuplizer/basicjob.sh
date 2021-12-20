#! /bin/bash
# This is my batch script
#SBATCH --mem=24000
#SBATCH --account=t3
#SBATCH --cpus-per-task=8
#SBATCH --time=7-00:00:00
#SBATCH --partition=long

# now start our executable
./executable.sh
