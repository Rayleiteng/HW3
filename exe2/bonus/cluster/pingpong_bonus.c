#include <mpi.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static void send_message(double *buffer, int n, const char *mode)
{
    if (strcmp(mode, "ssend") == 0) {
        MPI_Ssend(buffer, n, MPI_DOUBLE, 1, 0, MPI_COMM_WORLD);
    } else if (strcmp(mode, "bsend") == 0) {
        MPI_Bsend(buffer, n, MPI_DOUBLE, 1, 0, MPI_COMM_WORLD);
    } else {
        MPI_Send(buffer, n, MPI_DOUBLE, 1, 0, MPI_COMM_WORLD);
    }
}

static void reply_message(double *buffer, int n, const char *mode)
{
    if (strcmp(mode, "ssend") == 0) {
        MPI_Ssend(buffer, n, MPI_DOUBLE, 0, 0, MPI_COMM_WORLD);
    } else if (strcmp(mode, "bsend") == 0) {
        MPI_Bsend(buffer, n, MPI_DOUBLE, 0, 0, MPI_COMM_WORLD);
    } else {
        MPI_Send(buffer, n, MPI_DOUBLE, 0, 0, MPI_COMM_WORLD);
    }
}

int main(int argc, char **argv)
{
    const int R = 1000;
    int rank;

    MPI_Init(&argc, &argv);
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);

    int n = atoi(argv[1]);
    const char *mode = argv[2];

    double *buffer = malloc((size_t)n * sizeof(double));
    if (buffer == NULL) {
        fprintf(stderr, "Failed to allocate buffer for n=%d doubles.\n", n);
        MPI_Finalize();
        return 1;
    }

    int bsend_buffer_size = 0;
    void *bsend_buffer = NULL;
    if (strcmp(mode, "bsend") == 0) {
        MPI_Pack_size(n, MPI_DOUBLE, MPI_COMM_WORLD, &bsend_buffer_size);
        bsend_buffer_size += MPI_BSEND_OVERHEAD;
        bsend_buffer = malloc((size_t)bsend_buffer_size);
        MPI_Buffer_attach(bsend_buffer, bsend_buffer_size);
    }

    MPI_Barrier(MPI_COMM_WORLD);

    if (rank == 0) {
        double start = MPI_Wtime();
        for (int r = 0; r < R; ++r) {
            send_message(buffer, n, mode);
            MPI_Recv(buffer, n, MPI_DOUBLE, 1, 0, MPI_COMM_WORLD, MPI_STATUS_IGNORE);
        }
        double end = MPI_Wtime();

        double avg_round_trip = (end - start) / R;
        printf("%d,%d,%.12e\n", n, n * (int)sizeof(double), avg_round_trip);
    } else if (rank == 1) {
        for (int r = 0; r < R; ++r) {
            MPI_Recv(buffer, n, MPI_DOUBLE, 0, 0, MPI_COMM_WORLD, MPI_STATUS_IGNORE);
            reply_message(buffer, n, mode);
        }
    }

    if (strcmp(mode, "bsend") == 0) {
        MPI_Buffer_detach(&bsend_buffer, &bsend_buffer_size);
        free(bsend_buffer);
    }

    free(buffer);
    MPI_Finalize();
    return 0;
}
