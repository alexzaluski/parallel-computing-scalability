#!/bin/bash -l
#SBATCH --job-name="S2_omp"
#SBATCH --output="S2_omp.out"
#SBATCH --nodes=1
#SBATCH --ntasks=1
#SBATCH --cpus-per-task=16
#SBATCH --mem=500
#SBATCH --time=00:10:00
#SBATCH --partition=okeanos

EXE_O0=./Zaluski_Aleksander_S2_omp_O0.exe
EXE_O3=./Zaluski_Aleksander_S2_omp_O3.exe

OUT=output_S2.txt
TSV=data_S2.tsv

: > "$OUT"
echo -e "opt\tthreads_req\tthreads_used\trun_no\ttime_s\tn\tnorm2" > "$TSV"

for option in O0 O3
do
  if [ "$option" = "O0" ]; then EXE=$EXE_O0; else EXE=$EXE_O3; fi

  for t in 1 2 4 8 16
  do
    export OMP_NUM_THREADS=$t

    for r in $(seq 1 10)
    do
      echo "=== OPT=$option OMP_NUM_THREADS=$t RUN_NO=$r ===" >> "$OUT"
      out=$(srun $EXE)
      echo "$out" >> "$OUT"
      echo "" >> "$OUT"

      threads_used=$(echo "$out" | awk -F'\t' '$1=="threads_used"{print $2; exit}')
      time_s=$(echo "$out" | awk -F'\t' '$1=="time_s"{print $2; exit}')
      n_val=$(echo "$out" | awk -F'\t' '$1=="n"{print $2; exit}')
      norm2=$(echo "$out" | awk -F'\t' '$1=="norm2"{print $2; exit}')

      echo -e "${option}\t${t}\t${threads_used}\t${r}\t${time_s}\t${n_val}\t${norm2}" >> "$TSV"
    done
  done
done