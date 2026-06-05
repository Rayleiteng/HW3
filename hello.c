#include <mpi.h>
#include <stdio.h>
#include <unistd.h>

int	main(int argc, char *argv[])
{
	int rank, size;
    char hostname[256];
	// Initialize MPI environment
	MPI_Init(&argc, &argv);
	// My rank (0 ... size-1)
	MPI_Comm_rank(MPI_COMM_WORLD, &rank);
	// Total number of processes
	MPI_Comm_size(MPI_COMM_WORLD, &size);
    gethostname(hostname, sizeof(hostname));
    int pid = getpid();
	printf("Hello from rank %d (id %d, hostname %s) out of %d processes.\n",
		rank, pid, hostname, size);
	fflush(stdout);

    // Barrier: global synchronization (use sparingly!)    
    MPI_Barrier(MPI_COMM_WORLD);
    
    if(rank==0){
        printf("All %d processes checked in. I'm the root process running at %s.\n",size,hostname);
        fflush(stdout);
    }
	// Clean up
	MPI_Finalize();
	return (0);
}
