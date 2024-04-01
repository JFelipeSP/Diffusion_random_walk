
SHELL:=/bin/bash

all: punto_1.out

test: test_1.out
	./test_1.out

gprof: input-profiling.txt prof_1
	./prof_1 $<;
	gprof ./prof_1 gmon.out > gprof-report.txt

cachegrind: input-profiling.txt grind_1
	valgrind --tool=cachegrind ./grind_1 $<;
	cg_annonate --auto=yes cachegrind.out.PID > cachegrind-report.txt
#Change PID for actual number

memcheck: input-profiling.txt datos_S1.txt
	valgrind --tool=memcheck --leak-check=yes ./grind_1 $<

prof_1: punto_1.o entropy_prob.o
	g++ -Wall -pg -g $^ -o $@

grind_1: punto_1.o entropy_prob.o
	g++ -g $^ -o $@

plot_1: grafica_1.gp datos_S1.txt
	gnuplot $<

datos_S1.txt: input.txt punto_1.out
	./punto_1.out $<

test_1.out: test_1.o entropy_prob.o
	g++ $$(pkg-config --cflags catch2) $$(pkg-config --libs-only-L catch2) $^ -o $@ -l Catch2Main -l Catch2

%.out: %.o entropy_prob.o
	g++ -O3 -fsanitize=address -fsanitize=undefined -fsanitize=leak $^ -o $@

test_1.o: test_1.cpp
	g++ -c $$(pkg-config --cflags catch2) $$(pkg-config --libs-only-L catch2) $<

%.o: %.cpp
	g++ -c $<

clean:
	rm -f *.o *.out *.pdf *.log datos_S1.txt gprof-report.txt cachegrind-report.txt datos_dist.txt datos_P4.txt
	bash -c 'for ((i=100; i<=260; i+=20)) ; do rm datos_$$i.txt ; done'
