#include <math.h>
#include <mpi.h>
#include <stdio.h>
#include <stdlib.h>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

static void abort_with_message(const char *message, int rank)
{
    if (rank == 0) {
        fprintf(stderr, "%s\n", message);
    }
    MPI_Abort(MPI_COMM_WORLD, 1);
}

int main(int argc, char **argv)
{
    int rank, size;
    int rows = 0;
    int cols = 0;
    double *matrix = NULL;
    double *local = NULL;
    double *result = NULL;

    const char *input_file = "data_in.dat";
    const char *output_file = "data_out.dat";
    if (argc >= 2) {
        input_file = argv[1];
    }
    if (argc >= 3) {
        output_file = argv[2];
    }

    MPI_Init(&argc, &argv);
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);

    if (rank == 0) {
        FILE *in = fopen(input_file, "r");
        if (in == NULL) {
            abort_with_message("Could not open input file.", rank);
        }

        if (fscanf(in, "%d %d", &rows, &cols) != 2) {
            fclose(in);
            abort_with_message("Input file must start with: rows cols", rank);
        }

        int total_count = rows * cols;
        matrix = malloc((size_t)total_count * sizeof(double));
        result = malloc((size_t)total_count * sizeof(double));
        if (matrix == NULL || result == NULL) {
            fclose(in);
            abort_with_message("Could not allocate the full matrix.", rank);
        }

        for (int i = 0; i < total_count; ++i) {
            if (fscanf(in, "%lf", &matrix[i]) != 1) {
                fclose(in);
                abort_with_message("Input file does not contain enough values.", rank);
            }
        }

        fclose(in);
    }

    MPI_Bcast(&rows, 1, MPI_INT, 0, MPI_COMM_WORLD);
    MPI_Bcast(&cols, 1, MPI_INT, 0, MPI_COMM_WORLD);

    int total_count = rows * cols;
    if (total_count % size != 0) {
        abort_with_message("Matrix size must be divisible by the number of MPI processes.", rank);
    }

    int local_count = total_count / size;
    local = malloc((size_t)local_count * sizeof(double));
    if (local == NULL) {
        abort_with_message("Could not allocate the local buffer.", rank);
    }

    MPI_Scatter(matrix, local_count, MPI_DOUBLE,
                local, local_count, MPI_DOUBLE,
                0, MPI_COMM_WORLD);

    double amplitude = 0.1 * (rank + 1);
    for (int i = 0; i < local_count; ++i) {
        local[i] += amplitude * sin(2.0 * M_PI * i / local_count);
    }

    MPI_Gather(local, local_count, MPI_DOUBLE,
               result, local_count, MPI_DOUBLE,
               0, MPI_COMM_WORLD);

    if (rank == 0) {
        FILE *out = fopen(output_file, "w");
        if (out == NULL) {
            abort_with_message("Could not open output file.", rank);
        }

        fprintf(out, "%d %d\n", rows, cols);
        for (int i = 0; i < total_count; ++i) {
            fprintf(out, "%.12f\n", result[i]);
        }
        fclose(out);
    }

    free(local);
    free(matrix);
    free(result);

    MPI_Finalize();
    return 0;
}
