#include <math.h>
#include <omp.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ITER 2000

#define BOUNDARY_TOP 15
#define BOUNDARY_BOTTOM 5
#define BOUNDARY_LEFT 30
#define BOUNDARY_RIGHT 65

double elapsed_ms(struct timespec start, struct timespec end) {
  return (end.tv_sec - start.tv_sec) * 1000.0 +
         (end.tv_nsec - start.tv_nsec) / 1e6;
}

int main(int argc, char *argv[]) {

  if (argc != 5) {
    fprintf(stderr, "Usage: %s <nx> <ny> <tolerance> <threads>\n", argv[0]);
    return 1;
  }

  const int nx = atoi(argv[1]);
  const int ny = atoi(argv[2]);
  const double tol = atof(argv[3]);
  const int numThreads = atoi(argv[4]);

  omp_set_num_threads(numThreads);

  double (*t)[ny + 2] = malloc((nx + 2) * sizeof *t);
  double (*tnew)[ny + 2] = malloc((nx + 2) * sizeof *tnew);
  if (t == NULL || tnew == NULL) {
    fprintf(stderr, "Could not allocate memory for a %d x %d grid\n", nx, ny);
    return 1;
  }

  // Initial guess for all interior points
  for (int i = 0; i < nx + 2; i++) {
    for (int j = 0; j < ny + 2; j++) {
      t[i][j] = 30.0;
    }
  }

  // Set boundary conditions
  for (int i = 1; i <= nx; i++) {
    t[i][0] = BOUNDARY_TOP;
    t[i][ny + 1] = BOUNDARY_BOTTOM;
  }
  for (int j = 1; j <= ny; j++) {
    t[0][j] = BOUNDARY_LEFT;
    t[nx + 1][j] = BOUNDARY_RIGHT;
  }

  struct timespec start, end;
  clock_gettime(CLOCK_MONOTONIC, &start);
  int iter = 0;
  double difmax = 1e6;
  while (difmax > tol && iter < MAX_ITER) {
    iter++;

#pragma omp parallel for
    for (int i = 1; i <= nx; i++) {
      for (int j = 1; j <= ny; j++) {
        tnew[i][j] =
            (t[i - 1][j] + t[i + 1][j] + t[i][j - 1] + t[i][j + 1]) / 4.0;
      }
    }

    difmax = 0.0;
#pragma omp parallel for reduction(max : difmax)
    for (int i = 1; i <= nx; i++) {
      for (int j = 1; j <= ny; j++) {
        double diff = fabs(tnew[i][j] - t[i][j]);
        if (diff > difmax) {
          difmax = diff;
        }
      }
    }

#pragma omp parallel for
    for (int i = 1; i <= nx; i++) {
      for (int j = 1; j <= ny; j++) {
        t[i][j] = tnew[i][j];
      }
    }
  }
  clock_gettime(CLOCK_MONOTONIC, &end);

  double elapsed = elapsed_ms(start, end);
  printf("!%d@%d@%dx%d@%lf=%.3f\n", numThreads, iter, nx, ny, tol, elapsed);

  //  for (int i = 0; i < nx + 2; i++) {
  //    for (int j = 0; j < ny + 2; j++) {
  //      fprintf(stderr, "%8.3f ", t[i][j]);
  //    }
  //    fprintf(stderr, "\n");
  //  }

  free(t);
  free(tnew);
  return 0;
}
