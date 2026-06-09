#include <math.h>
#include <mpi.h>
#include <stdio.h>
#include <stdlib.h>

static double exact_solution(double x, double L, double uL, double uR)
{
    return uL + (uR - uL) * x / L;
}

int main(int argc, char **argv)
{
    int M = 1024;
    int Nt = 10000;
    double L = 1.0;
    double kappa = 0.01;
    double uL = 1.0;
    double uR = 0.0;

    MPI_Init(&argc, &argv);

    if (argc >= 2) {
        M = atoi(argv[1]);
    }
    if (argc >= 3) {
        Nt = atoi(argv[2]);
    }

    double dx = L / (M + 1);
    double dt = 0.4 * dx * dx / kappa;
    double r = kappa * dt / (dx * dx);

    double *u = calloc((size_t)(M + 2), sizeof(double));
    double *unew = calloc((size_t)(M + 2), sizeof(double));
    if (u == NULL || unew == NULL) {
        fprintf(stderr, "Could not allocate arrays.\n");
        free(u);
        free(unew);
        MPI_Finalize();
        return 1;
    }

    u[0] = uL;
    u[M + 1] = uR;
    unew[0] = uL;
    unew[M + 1] = uR;

    double start = MPI_Wtime();
    for (int step = 1; step <= Nt; ++step) {
        for (int i = 1; i <= M; ++i) {
            unew[i] = u[i] + r * (u[i - 1] - 2.0 * u[i] + u[i + 1]);
        }

        double *tmp = u;
        u = unew;
        unew = tmp;
    }
    double end = MPI_Wtime();

    double max_error = 0.0;
    for (int i = 0; i < M + 2; ++i) {
        double error = fabs(u[i] - exact_solution(i * dx, L, uL, uR));
        if (error > max_error) {
            max_error = error;
        }
    }

    printf("M=%d Nt=%d dt=%.12e r=%.6f\n", M, Nt, dt, r);
    printf("time_seconds=%.12e\n", end - start);
    printf("max_error=%.12e\n", max_error);

    free(u);
    free(unew);

    MPI_Finalize();
    return 0;
}
