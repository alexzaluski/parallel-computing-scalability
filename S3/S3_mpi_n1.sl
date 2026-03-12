#!/bin/bash -l
#SBATCH --job-name="S3_mpi_n1"
#SBATCH --output="S3_mpi_n1.out"
#SBATCH --nodes=1
#SBATCH --ntasks=16
#SBATCH --mem=1G
#SBATCH --time=00:05:00
#SBATCH --partition=okeanos

EXE=./Zaluski_Aleksander_S3_mpi.exe

# check czy mamy dane
if [ ! -d "dane_input" ]; then
  echo "Brak dane_input/. Najpierw uruchom S3_gen_data.sl"
  exit 1
fi

PROGRAM_OUT=output_S3_mpi_n1.txt
DATA_OUT=data_S3_mpi_n1.tsv

echo -e "nproc\trun_no\ttime_s" > "$DATA_OUT"
: > "$PROGRAM_OUT"

for p in 1 2 4 8 16
do
  for r in $(seq 1 10)
  do
    echo "=== MPI_NPROC=$p RUN_NO=$r (1 node) ===" >> "$PROGRAM_OUT"
    out=$(srun -n $p $EXE)
    echo "$out" >> "$PROGRAM_OUT"
    echo "" >> "$PROGRAM_OUT"

    time_s=$(echo "$out" | awk -F'\t' '$1=="time_s"{print $2; exit}')
    echo -e "${p}\t${r}\t${time_s}" >> "$DATA_OUT"
  done
done