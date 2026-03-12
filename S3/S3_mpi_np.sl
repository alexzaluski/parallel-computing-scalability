#!/bin/bash -l
#SBATCH --job-name="S3_mpi_np"
#SBATCH --output="S3_mpi_np.out"
#SBATCH --nodes=8
#SBATCH --ntasks=8
#SBATCH --ntasks-per-node=1
#SBATCH --mem=1G
#SBATCH --time=00:15:00
#SBATCH --partition=okeanos

EXE=./Zaluski_Aleksander_S3_mpi.exe

# check czy mamy dane
if [ ! -d "dane_input" ]; then
  echo "Brak dane_input/. Najpierw uruchom S3_gen_data.sl"
  exit 1
fi

PROGRAM_OUT=output_S3_mpi_np.txt
DATA_OUT=data_S3_mpi_np.tsv

echo -e "nodes\tnproc\trun_no\ttime_s" > "$DATA_OUT"
: > "$PROGRAM_OUT"

for p in 1 2 4 8
do
  for r in $(seq 1 5)
  do
    echo "=== MPI_NPROC=$p RUN_NO=$r (p nodes, 1 proc/node) ===" >> "$PROGRAM_OUT"
    out=$(srun -N $p -n $p --ntasks-per-node=1 $EXE)
    echo "$out" >> "$PROGRAM_OUT"
    echo "" >> "$PROGRAM_OUT"

    time_s=$(echo "$out" | awk -F'\t' '$1=="time_s"{print $2; exit}')
    echo -e "${p}\t${p}\t${r}\t${time_s}" >> "$DATA_OUT"
  done
done