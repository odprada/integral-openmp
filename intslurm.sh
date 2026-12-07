#!/bin/bash
#
#SBATCH --nodes=1
#SBATCH --ntasks-per-node=1
#SBATCH --cpus-per-task=4
#SBATCH --job-name=integral
#SBATCH --comment="Run mpi from config"
#SBATCH --output=out.txt
#SBATCH --error=error.txt

> results.txt
for i in $(seq 1 10); do
      for p in 1 2 3 4; do
            ./a.out 1000000 $p >> results.txt
      done
done