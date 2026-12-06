#!/bin/bash
#
#SBATCH --job-name=Jacobi2D_parallel
#SBATCH --output=./Jacobi2D_parallel.txt
#
#SBATCH --cpus-per-task=8
#SBATCH --ntasks=1
#SBATCH --ntasks-per-node=1
#SBATCH --nodes=1
#SBATCH --partition=COMP1680-dev

for threads in 2 4 8; do
  for nx in 500 1000 2000; do
    for tol in 0.0001 0.00001 0.000001; do
      for _ in 1 2 3; do
        ./jacobiParallel.out $nx $nx $tol $threads
      done
    done
  done
done
