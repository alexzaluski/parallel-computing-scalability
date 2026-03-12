#!/bin/bash -l
#SBATCH --job-name="S3_gen_data"
#SBATCH --output="S3_gen_data.out"
#SBATCH --nodes=1
#SBATCH --ntasks=1
#SBATCH --cpus-per-task=1
#SBATCH --mem=5G
#SBATCH --time=00:15:00
#SBATCH --partition=okeanos

DATA_DIR="dane_input"
N_PER_FILE=4194304
SEED=$(date +%s%N)

mkdir -p "$DATA_DIR"

python3 - <<PY
import os, random, time

DATA_DIR="${DATA_DIR}"
N=${N_PER_FILE}
SEED=int("${SEED}")

random.seed(SEED)
for i in range(32):
    path = os.path.join(DATA_DIR, f"file_{i:02d}.txt")
    with open(path, "w") as f:
        for _ in range(N):
            f.write(str(random.randint(0,100)) + "\n")

print("OK")
print("seed", SEED)
print("n_per_file", N)
print("files", 32)
PY

# cat S3_gen_data.out
# OK
# seed 1771617347871747461
# n_per_file 4194304
# files 32