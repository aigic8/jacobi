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
  ./jacobiParallel.out 12 12 0.0001 $threads
  ./jacobiParallel.out 12 12 0.0001 $threads
  ./jacobiParallel.out 12 12 0.0001 $threads
  ./jacobiParallel.out 500 500 0.0001 $threads
  ./jacobiParallel.out 500 500 0.0001 $threads
  ./jacobiParallel.out 500 500 0.0001 $threads
  ./jacobiParallel.out 1000 1000 0.0001 $threads
  ./jacobiParallel.out 1000 1000 0.0001 $threads
  ./jacobiParallel.out 1000 1000 0.0001 $threads
  ./jacobiParallel.out 2000 2000 0.0001 $threads
  ./jacobiParallel.out 2000 2000 0.0001 $threads
  ./jacobiParallel.out 2000 2000 0.0001 $threads
done
