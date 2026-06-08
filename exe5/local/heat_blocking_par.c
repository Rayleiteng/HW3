#include <math.h>
#include <mpi.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static double exact_solution(double x, double L, double uL, double uR)
{
    return uL + (uR - uL) * x / L;
}

static void exchange_halos(double *u, int m, int rank, int size,
                           double uL, double uR)
{
    int left = rank - 1;
    int right = rank + 1;

    if (rank % 2 == 0) {
        if (right < size) {
            MPI_Send(&u[m], 1, MPI_DOUBLE, right, 100, MPI_COMM_WORLD);
            MPI_Recv(&u[m + 1], 1, MPI_DOUBLE, right, 101,
                     MPI_COMM_WORLD, MPI_STATUS_IGNORE);
        }
        if (left >= 0) {
            MPI_Recv(&u[0], 1, MPI_DOUBLE, left, 200,
                     MPI_COMM_WORLD, MPI_STATUS_IGNORE);
            MPI_Send(&u[1], 1, MPI_DOUBLE, left, 201, MPI_COMM_WORLD);
        }
    } else {
        if (left >= 0) {
            MPI_Recv(&u[0], 1, MPI_DOUBLE, left, 100,
                     MPI_COMM_WORLD, MPI_STATUS_IGNORE);
            MPI_Send(&u[1], 1, MPI_DOUBLE, left, 101, MPI_COMM_WORLD);
        }
        if (right < size) {
            MPI_Send(&u[m], 1, MPI_DOUBLE, right, 200, MPI_COMM_WORLD);
            MPI_Recv(&u[m + 1], 1, MPI_DOUBLE, right, 201,
                     MPI_COMM_WORLD, MPI_STATUS_IGNORE);
        }
    }

    if (rank == 0) {
        u[0] = uL;
    }
    if (rank == size - 1) {
        u[m + 1] = uR;
    }
}

static void gather_and_write(FILE *out, double *u, double *full, int m, int M,
                             double L, int step, double time, int rank)
{
    MPI_Gather(&u[1], m, MPI_DOUBLE,
               full, m, MPI_DOUBLE,
               0, MPI_COMM_WORLD);

    if (rank == 0) {
        double dx = L / (M + 1);

        fprintf(out, "# step %d time %.12e\n", step, time);
        fprintf(out, "%.12e %.12e\n", 0.0, 1.0);
        for (int i = 0; i < M; ++i) {
            fprintf(out, "%.12e %.12e\n", (i + 1) * dx, full[i]);
        }
        fprintf(out, "%.12e %.12e\n\n", L, 0.0);
    }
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
    const char *output_file = "heat_result.dat";

    int rank, size;
    MPI_Init(&argc, &argv);
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);

    if (argc >= 2) {
        M = atoi(argv[1]);
    }
    if (argc >= 3) {
        Nt = atoi(argv[2]);
    }
    if (argc >= 4) {
        int_save = atoi(argv[3]);
    }
    if (argc >= 5) {
        output_file = argv[4];
    }

    if (M % size != 0) {
        if (rank == 0) {
            fprintf(stderr, "M must be divisible by the number of processes.\n");
        }
        MPI_Finalize();
        return 1;
    }

    int m = M / size;
    double dx = L / (M + 1);
    double dt = 0.4 * dx * dx / kappa;
    double r = kappa * dt / (dx * dx);
    int write_output = strcmp(output_file, "none") != 0;

    double *u = calloc((size_t)(m + 2), sizeof(double));
    double *unew = calloc((size_t)(m + 2), sizeof(double));
    double *full = NULL;
    FILE *out = NULL;

    if (u == NULL || unew == NULL) {
        fprintf(stderr, "Rank %d could not allocate local arrays.\n", rank);
        free(u);
        free(unew);
        MPI_Finalize();
        return 1;
    }

    if (rank == 0) {
        u[0] = uL;
        unew[0] = uL;
        if (write_output) {
            full = malloc((size_t)M * sizeof(double));
            out = fopen(output_file, "w");
        }
        if (write_output && (full == NULL || out == NULL)) {
            fprintf(stderr, "Rank 0 could not allocate output data.\n");
            free(u);
            free(unew);
            free(full);
            if (out != NULL) {
                fclose(out);
            }
            MPI_Finalize();
            return 1;
        }
    }
    if (rank == size - 1) {
        u[m + 1] = uR;
        unew[m + 1] = uR;
    }

    if (write_output) {
        gather_and_write(out, u, full, m, M, L, 0, 0.0, rank);
    }

    MPI_Barrier(MPI_COMM_WORLD);
    double start = MPI_Wtime();

    for (int step = 1; step <= Nt; ++step) {
        exchange_halos(u, m, rank, size, uL, uR);

        for (int i = 1; i <= m; ++i) {
            unew[i] = u[i] + r * (u[i - 1] - 2.0 * u[i] + u[i + 1]);
        }

        double *tmp = u;
        u = unew;
        unew = tmp;

        if (write_output && (step % int_save == 0 || step == Nt)) {
            gather_and_write(out, u, full, m, M, L, step, step * dt, rank);
        }
    }

    MPI_Barrier(MPI_COMM_WORLD);
    double end = MPI_Wtime();

    double local_max_error = 0.0;
    for (int i = 1; i <= m; ++i) {
        int global_i = rank * m + i;
        double x = global_i * dx;
        double error = fabs(u[i] - exact_solution(x, L, uL, uR));
        if (error > local_max_error) {
            local_max_error = error;
        }
    }

    if (rank == 0) {
        double error = fabs(uL - exact_solution(0.0, L, uL, uR));
        if (error > local_max_error) {
            local_max_error = error;
        }
    }
    if (rank == size - 1) {
        double error = fabs(uR - exact_solution(L, L, uL, uR));
        if (error > local_max_error) {
            local_max_error = error;
        }
    }

    double max_error = 0.0;
    MPI_Reduce(&local_max_error, &max_error, 1, MPI_DOUBLE,
               MPI_MAX, 0, MPI_COMM_WORLD);

    if (rank == 0) {
        printf("M=%d Nt=%d int_save=%d processes=%d dt=%.12e r=%.6f\n",
               M, Nt, int_save, size, dt, r);
        printf("time_seconds=%.12e\n", end - start);
        printf("max_error=%.12e\n", max_error);
        if (write_output) {
            fclose(out);
        }
    }

    free(u);
    free(unew);
    free(full);

    MPI_Finalize();
    return 0;
}
