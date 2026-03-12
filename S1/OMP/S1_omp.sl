#!/bin/bash -l
#SBATCH --job-name="S1_omp"
#SBATCH --output="S1_omp.out"
#SBATCH --nodes=1
#SBATCH --ntasks=1
#SBATCH --cpus-per-task=16
#SBATCH --mem=100
#SBATCH --time=00:05:00
#SBATCH --partition=okeanos

EXE=./Zaluski_Aleksander_S1_omp.exe
PROGRAM_OUT=output_omp.txt
DATA_OUT=data_omp.tsv

echo -e "threads_req\tthreads_used\trun_no\ttime_s" > "$DATA_OUT"
: > "$PROGRAM_OUT"

for t in 1 2 4 8 16
do
  export OMP_NUM_THREADS=$t
  for r in $(seq 1 10)
  do
    echo "=== OMP_NUM_THREADS=$t RUN_NO=$r ===" >> "$PROGRAM_OUT"

    out=$(srun $EXE)

    echo "$out" >> "$PROGRAM_OUT"
    echo "" >> "$PROGRAM_OUT"

    threads_used=$(echo "$out" | awk -F'\t' '$1=="threads_used" {print $2; exit}')
    time_s=$(echo "$out" | awk -F'\t' '$1=="time_s" {print $2; exit}')

    echo -e "${t}\t${threads_used}\t${r}\t${time_s}" >> "$DATA_OUT"
  done
done