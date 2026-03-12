#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>
#include <mpi.h>

#define N (1u << 20) // 2^20 = 1048576

int main(int argc, char **argv)
{
   MPI_Init(&argc, &argv);

   int rank, size;
   MPI_Comm_rank(MPI_COMM_WORLD, &rank); // numer procesu (0..size-1)
   MPI_Comm_size(MPI_COMM_WORLD, &size); // liczba procesów

   // wypisz błąd tylko raz, z procesu 0 jesli N nie dzieli się przez size
   if (N % size != 0)
   {
      if (rank == 0)
      {
         fprintf(stderr, "ERROR: N=1048576 NIE jest podzielne przez nproc=%d\n", size);
      }
      MPI_Finalize();
      return 1;
   }

   // chunk = ile elementów wektora przypada na 1 proces (każdy proces na policzyć 1/size całej pracy)
   int chunk = (int)(N / (unsigned)size);

   // każdy proces alokuje TYLKO swój fragment (chunk)
   double *A = (double *)malloc((size_t)chunk * sizeof(double));
   double *B = (double *)malloc((size_t)chunk * sizeof(double));
   double *C = (double *)malloc((size_t)chunk * sizeof(double));

   if (!A || !B || !C)
   {
      fprintf(stderr, "Error: brak pamieci (malloc)\n");
      MPI_Abort(MPI_COMM_WORLD, 1);
   }

   // każdy proces ma własny rand() bo to osobny proces
   srand((unsigned)time(NULL) + (unsigned)rank);

   // bariera: wszystkie procesy zaczynają pomiar w tym samym momencie
   MPI_Barrier(MPI_COMM_WORLD);
   double start = MPI_Wtime();

   // każdy proces liczy B, C, A dla swojego chunku
   for (int i = 0; i < chunk; i++)
   {
      B[i] = -512.0 + 1024.0 * ((double)rand() / (double)RAND_MAX);
      C[i] = -512.0 + 1024.0 * ((double)rand() / (double)RAND_MAX);
      A[i] = fabs(1.0 + B[i] + C[i]) / (1.0 + fabs(B[i]) + fabs(C[i]));
   }

   // bariera: upewniamy się, że wszystkie procesy skończyły liczyć
   MPI_Barrier(MPI_COMM_WORLD);
   double end = MPI_Wtime();
   double local_time = end - start;

   // local_time to czas zmierzony przez jeden proces
   // czas całej aplikacji zalezy od najwolniejszego procesu
   // dlatego MAX z local_time z wszystkich procesów
   double time_max = 0.0;
   MPI_Reduce(&local_time, &time_max, 1, MPI_DOUBLE, MPI_MAX, 0, MPI_COMM_WORLD);

   // A[0],B[0],C[0] są w pierwszym bloku (rank=0)
   double firstA = 0, firstB = 0, firstC = 0;
   if (rank == 0)
   {
      firstA = A[0];
      firstB = B[0];
      firstC = C[0];
   }

   // chcemy zrobić print A[n-1],B[n-1],C[n-1] tylko raz (na rank=0)
   // rank=size-1 ma element n-1, rank=0 musi go dostać
   double lastA = 0, lastB = 0, lastC = 0;

   // jeśli size==1: rank=0 ma wszystko lokalnie (pracujemy cały czas na jednym procesie)
   // jeśli size>1: rank=size-1 wysyła, rank=0 odbiera
   if (size == 1)
   {
      // tylko jeden proces: wszystko jest lokalnie na rank=0
      if (rank == 0)
      {
         lastA = A[chunk - 1];
         lastB = B[chunk - 1];
         lastC = C[chunk - 1];
      }
   }
   else
   {
      // size > 1: ostatni proces wysyła do rank=0
      if (rank == size - 1)
      {
         lastA = A[chunk - 1];
         lastB = B[chunk - 1];
         lastC = C[chunk - 1];

         MPI_Send(&lastA, 1, MPI_DOUBLE, 0, 10, MPI_COMM_WORLD);
         MPI_Send(&lastB, 1, MPI_DOUBLE, 0, 11, MPI_COMM_WORLD);
         MPI_Send(&lastC, 1, MPI_DOUBLE, 0, 12, MPI_COMM_WORLD);
      }

      // rank=0 odbiera od ostatniego procesu
      if (rank == 0)
      {
         MPI_Recv(&lastA, 1, MPI_DOUBLE, size - 1, 10, MPI_COMM_WORLD, MPI_STATUS_IGNORE);
         MPI_Recv(&lastB, 1, MPI_DOUBLE, size - 1, 11, MPI_COMM_WORLD, MPI_STATUS_IGNORE);
         MPI_Recv(&lastC, 1, MPI_DOUBLE, size - 1, 12, MPI_COMM_WORLD, MPI_STATUS_IGNORE);
      }
   }

   // print tylko raz
   if (rank == 0)
   {
      printf("A[0]=%.17g  B[0]=%.17g  C[0]=%.17g\n", firstA, firstB, firstC);
      printf("A[n-1]=%.17g  B[n-1]=%.17g  C[n-1]=%.17g\n\n", lastA, lastB, lastC);
      printf("nproc\t%d\n", size);
      printf("time_s\t%f\n", time_max);
   }

   free(A);
   free(B);
   free(C);

   MPI_Finalize();
   return 0;
}
// cc -O3 Zaluski_Aleksander_S1_mpi.c -o Zaluski_Aleksander_S1_mpi.exe -lm