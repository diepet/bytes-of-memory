PROGS =  my_cat openfile
CFLAGS = -g 
CC = gcc
CLEANFILES = my_cat.o my_open.o write_fd.o openfile.o

all: ${PROGS}
        
my_cat:  my_cat.o my_open.o read_fd.o
	${CC} -o $@ $^ 

openfile:       openfile.o write_fd.o
	${CC} -o $@ $^ 

clean:
	rm -f ${PROGS} ${CLEANFILES}
