#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>
#include <omp.h>

#define N (1u << 20) // 2^20 = 1048576

int main(void)
{
   double *A = (double *)malloc(N * sizeof(*A));
   double *B = (double *)malloc(N * sizeof(*B));
   double *C = (double *)malloc(N * sizeof(*C));

   if (!A || !B || !C)
   {
      fprintf(stderr, "Error: brak pamieci (malloc)\n");
      free(A);
      free(B);
      free(C);
      return 1;
   }

   int threads_used = 0;

   double start = omp_get_wtime();

#pragma omp parallel default(none) shared(A, B, C, threads_used)
   {
      // seed zależny od czasu i numeru wątku
      unsigned int seed = (unsigned int)time(NULL) + (unsigned int)omp_get_thread_num();

#pragma omp single
      threads_used = omp_get_num_threads();

#pragma omp for schedule(static)
      for (size_t i = 0; i < N; ++i)
      {
         // B,C w [-512,512]
         B[i] = -512.0 + 1024.0 * ((double)rand_r(&seed) / (double)RAND_MAX);
         C[i] = -512.0 + 1024.0 * ((double)rand_r(&seed) / (double)RAND_MAX);

         double num = fabs(1.0 + B[i] + C[i]);
         double den = 1.0 + fabs(B[i]) + fabs(C[i]);
         A[i] = num / den;
      }
   }

   double end = omp_get_wtime();

   // print wymagane elementy
   printf("A[0]=%.17g  B[0]=%.17g  C[0]=%.17g\n", A[0], B[0], C[0]);
   printf("A[n-1]=%.17g  B[n-1]=%.17g  C[n-1]=%.17g\n", A[N - 1], B[N - 1], C[N - 1]);
   printf("\n");

   // print liczba wątków i czas wykonania
   printf("threads_used\t%d\n", threads_used);
   printf("time_s\t%f\n", end - start);
   printf("\n");

   free(A);
   free(B);
   free(C);
   return 0;
}

// gcc -O3 -fopenmp Zaluski_Aleksander_S1_omp.c -o Zaluski_Aleksander_S1_omp.exe -lm