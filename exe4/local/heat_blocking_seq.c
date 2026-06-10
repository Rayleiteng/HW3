#include <math.h>
#include <mpi.h>
#include <stdio.h>
#include <stdlib.h>

static double exact_solution(double x, double L, double uL, double uR)
{
    return uL + (uR - uL) * x / L;
}

static void write_snapshot(FILE *out, const double *u, int M, double L, int step, double time)
{
    double dx = L / (M + 1);

    fprintf(out, "# step %d time %.12e\n", step, time);
    for (int i = 0; i < M + 2; ++i) {
        fprintf(out, "%.12e %.12e\n", i * dx, u[i]);
    }
    fprintf(out, "\n");
}

int main(int argc, char **argv)
{
    int M = 1024;
    int Nt = 10000;
    int int_save = 100;
    double L = 1.0;
    double kappa = 0.01;
    double uL = 1.0;
    double uR = 0.0;
    double u0 = 0.0;
    const char *output_file = "heat_result.dat";

    MPI_Init(&argc, &argv);

    if (argc >= 2) {
        L = atof(argv[1]);
    }
    if (argc >= 3) {
        kappa = atof(argv[2]);
    }
    if (argc >= 4) {
        M = atoi(argv[3]);
    }
    if (argc >= 5) {
        Nt = atoi(argv[4]);
    }
    if (argc >= 6) {
        int_save = atoi(argv[5]);
    }
    if (argc >= 7) {
        uL = atof(argv[6]);
    }
    if (argc >= 8) {
        uR = atof(argv[7]);
    }
    if (argc >= 9) {
        u0 = atof(argv[8]);
    }
    if (argc >= 10) {
        output_file = argv[9];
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

    for (int i = 0; i < M + 2; ++i) {
        u[i] = u0;
        unew[i] = u0;
    }

    u[0] = uL;
    u[M + 1] = uR;
    unew[0] = uL;
    unew[M + 1] = uR;

    FILE *out = NULL;
    out = fopen(output_file, "w");
    if (out == NULL) {
        fprintf(stderr, "Could not open output file.\n");
        free(u);
        free(unew);
        MPI_Finalize();
        return 1;
    }

    write_snapshot(out, u, M, L, 0, 0.0);

    double start = MPI_Wtime();
    for (int step = 1; step <= Nt; ++step) {
        for (int i = 1; i <= M; ++i) {
            unew[i] = u[i] + r * (u[i - 1] - 2.0 * u[i] + u[i + 1]);
        }
        double *tmp = u;
        u = unew;
        unew = tmp;

        if (step % int_save == 0 || step == Nt) {
            write_snapshot(out, u, M, L, step, step * dt);
        }
    }
    double end = MPI_Wtime();

    fclose(out);

    double max_error = 0.0;
    for (int i = 0; i < M + 2; ++i) {
        double error = fabs(u[i] - exact_solution(i * dx, L, uL, uR));
        if (error > max_error) {
            max_error = error;
        }
    }

    printf("L=%.12e kappa=%.12e M=%d Nt=%d int_save=%d uL=%.12e uR=%.12e u0=%.12e dt=%.12e r=%.6f\n",
           L, kappa, M, Nt, int_save, uL, uR, u0, dt, r);
    printf("time_seconds=%.12e\n", end - start);
    printf("max_error=%.12e\n", max_error);

    free(u);
    free(unew);

    MPI_Finalize();
    return 0;
}
