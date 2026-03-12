#include <mpi.h>
#include <stdio.h>
#include <string.h>

#define FILES_COUNT 32
#define HIST_SIZE 101

static const char *INPUT_DIR = "dane_input";
static const char *OUTPUT_FILE = "wynik_histogram_mpi.tsv";

static const char *FILES[FILES_COUNT] = {
    "file_00.txt", "file_01.txt", "file_02.txt", "file_03.txt",
    "file_04.txt", "file_05.txt", "file_06.txt", "file_07.txt",
    "file_08.txt", "file_09.txt", "file_10.txt", "file_11.txt",
    "file_12.txt", "file_13.txt", "file_14.txt", "file_15.txt",
    "file_16.txt", "file_17.txt", "file_18.txt", "file_19.txt",
    "file_20.txt", "file_21.txt", "file_22.txt", "file_23.txt",
    "file_24.txt", "file_25.txt", "file_26.txt", "file_27.txt",
    "file_28.txt", "file_29.txt", "file_30.txt", "file_31.txt"};

int main(int argc, char **argv)
{
   MPI_Init(&argc, &argv);

   int rank = 0, size = 1;
   MPI_Comm_rank(MPI_COMM_WORLD, &rank);
   MPI_Comm_size(MPI_COMM_WORLD, &size);

   // A_local = histogram lokalny (dla plików obsługiwanych przez ten proces)
   long long A_local[HIST_SIZE] = {0};

   MPI_Barrier(MPI_COMM_WORLD);
   double start = MPI_Wtime();

   char path[4096];

   for (int i = 0; i < FILES_COUNT; i++)
   {
      if (i % size != rank)
         continue;

      // path = INPUT_DIR + "/" + FILES[i]
      strcpy(path, INPUT_DIR);
      strcat(path, "/");
      strcat(path, FILES[i]);

      FILE *f = fopen(path, "r");
      if (!f)
      {
         fprintf(stderr, "rank %d: błąd otwarcia pliku %s\n", rank, path);
         continue;
      }

      int x;
      while (fscanf(f, "%d", &x) == 1)
         A_local[x]++;

      fclose(f);
   }

   // A_global = histogram globalny (na rank=0)
   long long A_global[HIST_SIZE] = {0};
   MPI_Reduce(A_local, A_global, HIST_SIZE, MPI_LONG_LONG, MPI_SUM, 0, MPI_COMM_WORLD);

   // koniec pomiaru (MAX po procesach)
   double end = MPI_Wtime();
   double local_time = end - start;
   double time_max = 0.0;
   MPI_Reduce(&local_time, &time_max, 1, MPI_DOUBLE, MPI_MAX, 0, MPI_COMM_WORLD);

   // zapis tylko raz
   if (rank == 0)
   {
      FILE *out = fopen(OUTPUT_FILE, "w");
      for (int v = 0; v < HIST_SIZE; v++)
         fprintf(out, "%d\t%lld\n", v, A_global[v]);
      fclose(out);

      printf("nproc\t%d\n", size);
      printf("time_s\t%.6f\n", time_max);
   }

   MPI_Finalize();
   return 0;
}

// cc -O3 Zaluski_Aleksander_S3_mpi.c -o Zaluski_Aleksander_S3_mpi.exe