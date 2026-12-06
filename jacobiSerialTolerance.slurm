#!/bin/bash
#
#SBATCH --job-name=Jacobi2D_serial
#SBATCH --output=./Jacobi2D_serial.txt
#
#SBATCH --cpus-per-task=1
#SBATCH --ntasks=1
#SBATCH --ntasks-per-node=1
#SBATCH --nodes=1
#SBATCH --partition=COMP1680-dev

for nx in 200 600 1200 2000; do
  for tol in 0.0001 0.00001 0.000001; do
    for _ in 1 2 3; do
      ./jacobiSerial.out $nx $nx $tol
    done
  done
done
