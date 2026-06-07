CC = mpicc

TARGET = hello

all: $(TARGET)

$(TARGET): hello.c
	$(CC) hello.c -o $(TARGET)

run: $(TARGET)
	mpirun -np 4 ./$(TARGET)

clean:
	rm -f $(TARGET)