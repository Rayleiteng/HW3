#include <mpi.h>
#include <stdio.h>
#include <stdlib.h>

static void fail_and_abort(const char *message, int rank) {
    if (rank == 0) {
        fprintf(stderr, "%s\n", message);
    }
    MPI_Abort(MPI_COMM_WORLD, 1);
}

int main(int argc, char **argv) {
    int rank, size;
    int rows = 0;
    int cols = 0;
    double *matrix = NULL;
    double *local = NULL;
    double *result = NULL;

    MPI_Init(&argc, &argv);
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);

    if (argc != 3) {
        if (rank == 0) {
            fprintf(stderr, "Usage: mpirun -np <p> ./distributed_file input.dat data_out.dat\n");
        }
        MPI_Finalize();
        return 1;
    }

    if (rank == 0) {
        FILE *in = fopen(argv[1], "r");
        if (in == NULL) {
            fail_and_abort("Could not open input file.", rank);
        }

        if (fscanf(in, "%d %d", &rows, &cols) != 2 || rows <= 0 || cols <= 0) {
            fclose(in);
            fail_and_abort("Input file must start with: rows cols", rank);
        }

        if (rows % size != 0) {
            fclose(in);
            fail_and_abort("Number of rows must be divisible by number of MPI processes.", rank);
        }

        matrix = malloc((size_t)rows * (size_t)cols * sizeof(double));
        result = malloc((size_t)rows * (size_t)cols * sizeof(double));
        if (matrix == NULL || result == NULL) {
            fclose(in);
            fail_and_abort("Could not allocate full matrix.", rank);
        }

        for (int i = 0; i < rows * cols; ++i) {
            if (fscanf(in, "%lf", &matrix[i]) != 1) {
                fclose(in);
                fail_and_abort("Input file does not contain enough matrix values.", rank);
            }
        }

        fclose(in);
    }

    MPI_Bcast(&rows, 1, MPI_INT, 0, MPI_COMM_WORLD);
    MPI_Bcast(&cols, 1, MPI_INT, 0, MPI_COMM_WORLD);

    if (rows % size != 0) {
        fail_and_abort("Number of rows must be divisible by number of MPI processes.", rank);
    }

    int local_rows = rows / size;
    int local_count = local_rows * cols;
    local = malloc((size_t)local_count * sizeof(double));
    if (local == NULL) {
        fail_and_abort("Could not allocate local matrix block.", rank);
    }

    MPI_Scatter(matrix, local_count, MPI_DOUBLE,
                local, local_count, MPI_DOUBLE,
                0, MPI_COMM_WORLD);

    for (int i = 0; i < local_count; ++i) {
        local[i] += 0.1 * rank;
    }

    MPI_Gather(local, local_count, MPI_DOUBLE,
               result, local_count, MPI_DOUBLE,
               0, MPI_COMM_WORLD);

    if (rank == 0) {
        FILE *out = fopen(argv[2], "w");
        if (out == NULL) {
            fail_and_abort("Could not open output file.", rank);
        }

        fprintf(out, "%d %d\n", rows, cols);
        for (int r = 0; r < rows; ++r) {
            for (int c = 0; c < cols; ++c) {
                fprintf(out, "%.6f", result[r * cols + c]);
                if (c + 1 < cols) {
                    fprintf(out, " ");
                }
            }
            fprintf(out, "\n");
        }
        fclose(out);
    }

    free(local);
    free(matrix);
    free(result);

    MPI_Finalize();
    return 0;
}
