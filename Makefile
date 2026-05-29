# 定义编译器
CC = mpicc

# 定义目标文件名
TARGET = hello

# 默认执行的动作：编译
all: $(TARGET)

# 编译规则：如果 hello.c 有更新，则重新编译
$(TARGET): hello.c
	$(CC) hello.c -o $(TARGET)

# 运行规则：使用 4 个进程运行程序
run: $(TARGET)
	mpirun --allow-run-as-root -np 4 ./$(TARGET)

# 清理规则：删除编译生成的可执行文件
clean:
	rm -f $(TARGET)