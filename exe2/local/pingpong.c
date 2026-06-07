#include <mpi.h>
#include <stdio.h>
#include <stdlib.h>

int main(int argc, char **argv) {
    const int R = 1000;
    int rank;

    MPI_Init(&argc, &argv);
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);

    int n = atoi(argv[1]);

    double *buffer = malloc((size_t)n * sizeof(double));
    if (buffer == NULL) {
        fprintf(stderr, "Failed to allocate buffer for n=%d doubles.\n", n);
        MPI_Finalize();
        return 1;
    }

    MPI_Barrier(MPI_COMM_WORLD);

    if (rank == 0) {
        double start = MPI_Wtime();
        for (int r = 0; r < R; ++r) {
            MPI_Send(buffer, n, MPI_DOUBLE, 1, 0, MPI_COMM_WORLD);
            MPI_Recv(buffer, n, MPI_DOUBLE, 1, 0, MPI_COMM_WORLD, MPI_STATUS_IGNORE);
        }
        double end = MPI_Wtime();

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
