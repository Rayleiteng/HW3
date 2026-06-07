# Exercise 3 Analysis

1. `MPI_Bcast` is needed because only rank 0 reads the input file. The other
   ranks do not know the matrix dimensions until rank 0 broadcasts them. Without
   broadcasting the size, the non-root ranks could not correctly allocate their
   local buffers or know how many values they will receive in `MPI_Scatter`.

2. If the matrix size is not divisible by the number of processes, a plain
   `MPI_Scatter` with equal counts cannot distribute all values evenly. Two
   common strategies are: use `MPI_Scatterv` and `MPI_Gatherv` with different
   counts per rank, or pad the input with extra dummy values until the total
   count is divisible by the process count.

3. For very large files, rank 0 reading the full matrix can exhaust memory. One
   alternative is MPI parallel I/O, where processes use `MPI_File_open` and
   `MPI_File_read_at_all` to read their own portions of the file directly.
