CC = gcc
CFLAGS = -I. -I./NDS -I./nt-alloc

OBJ = nt-vector.o memorypool.o

libneptune.a: $(OBJ)
	ar rcs $@ $^

nt-vector.o: NDS/nt-vector.c
	$(CC) -c $< $(CFLAGS)

memorypool.o: nt-alloc/memorypool.c
	$(CC) -c $< $(CFLAGS)

test: libneptune.a Test.c
	$(CC) Test.c -L. -lneptune $(CFLAGS) -o test_app