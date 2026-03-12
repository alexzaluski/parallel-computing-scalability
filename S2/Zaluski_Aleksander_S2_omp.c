#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>
#include <omp.h>

#define N (1ull << 30) // 2^30 = 1073741824 (aby 1 wątek trwał kilka sekund)

int main(void)
{
   double sum = 0.0;
   int threads_used = 0;

   double start = omp_get_wtime();

#pragma omp parallel default(none) shared(threads_used) reduction(+ : sum)
   {
      unsigned int seed = (unsigned int)time(NULL) + (unsigned int)omp_get_thread_num();

#pragma omp single
      threads_used = omp_get_num_threads();

#pragma omp for schedule(static)
      for (size_t i = 0; i < N; ++i)
      {
         double x = (double)rand_r(&seed) / (double)RAND_MAX; // [0,1]
         sum += x * x;
      }
   }

   double norm2 = sqrt(sum);
   double end = omp_get_wtime();

   printf("n\t%llu\n", (unsigned long long)N);
   printf("norm2\t%.17g\n", norm2);
   printf("threads_used\t%d\n", threads_used);
   printf("time_s\t%f\n", end - start);
   return 0;
}