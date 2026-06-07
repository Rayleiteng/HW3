#include <mpi.h>
#include <stdio.h>
#include <stdlib.h>

static int parse_n(int argc, char **argv) {
    if (argc != 2) {
        return -1;
    }

    char *end = NULL;
    long value = strtol(argv[1], &end, 10);
    if (*end != '\0' || value < 1) {
        return -1;
    }
    return (int)value;
}

int main(int argc, char **argv) {
    const int R = 1000;
    int rank, size;

    MPI_Init(&argc, &argv);
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);

    int n = parse_n(argc, argv);
    if (n < 0) {
        if (rank == 0) {
            fprintf(stderr, "Usage: mpirun -np 2 ./pingpong <number_of_doubles>\n");
        }
        MPI_Finalize();
        return 1;
    }

    if (size < 2) {
        if (rank == 0) {
            fprintf(stderr, "This benchmark needs at least 2 MPI processes.\n");
        }
        MPI_Finalize();
        return 1;
    }

    double *buffer = malloc((size_t)n * sizeof(double));
    if (buffer == NULL) {
        if (rank == 0) {
            fprintf(stderr, "Failed to allocate buffer for n=%d doubles.\n", n);
        }
        MPI_Finalize();
        return 1;
    }

    for (int i = 0; i < n; ++i) {
        buffer[i] = (double)i;
    }

    MPI_Barrier(MPI_COMM_WORLD);

    double start = 0.0;
    double end = 0.0;

    if (rank == 0) {
        start = MPI_Wtime();
        for (int r = 0; r < R; ++r) {
            MPI_Send(buffer, n, MPI_DOUBLE, 1, 0, MPI_COMM_WORLD);
            MPI_Recv(buffer, n, MPI_DOUBLE, 1, 0, MPI_COMM_WORLD, MPI_STATUS_IGNORE);
        }
        end = MPI_Wtime();

        double avg_round_trip = (end - start) / R;
        printf("%d,%d,%.12e\n", n, n * (int)sizeof(double), avg_round_trip);
    } else if (rank == 1) {
        for (int r = 0; r < R; ++r) {
            MPI_Recv(buffer, n, MPI_DOUBLE, 0, 0, MPI_COMM_WORLD, MPI_STATUS_IGNORE);
            MPI_Send(buffer, n, MPI_DOUBLE, 0, 0, MPI_COMM_WORLD);
        }
    }

    free(buffer);
    MPI_Finalize();
    return 0;
}
