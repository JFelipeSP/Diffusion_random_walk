
SHELL:=/bin/bash

all: main_j.out

test: test_1.out test_4.out
	./test_1.out;
	./test_4.out

gprof: input-profiling.txt prof
	./prof $<;
	gprof ./prof gmon.out > gprof-report.txt

cachegrind: input-profiling.txt grind
	valgrind --tool=cachegrind ./grind $<;
	PID=$$(pgrep -f "valgrind.*cachegrind.out");
	cg_annonate --auto=yes cachegrind.out.$$PID > cachegrind-report.txt

memcheck: input-profiling.txt datos_S1.txt
	valgrind --tool=memcheck --leak-check=yes ./grind $<

prof: main_j.o entropy_prob.o
	g++ -Wall -pg -g $^ -o $@

grind: main_j.o entropy_prob.o
	g++ -g $^ -o $@

plot_2: grafica_2.gp
	gnuplot $<

plot_%: grafica_%.gp datos_P%.txt
	gnuplot $<

datos_P%.txt: input.txt main_j.out
	./main_j.out $<

test_%.out: test_%.cpp
	g++ $$(pkg-config --cflags catch2) $$(pkg-config --libs-only-L catch2) $< -o $@ -l Catch2Main -l Catch2

test_1.out: test_1.o entropy_prob.o
	g++ $$(pkg-config --cflags catch2) $$(pkg-config --libs-only-L catch2) $^ -o $@ -l Catch2Main -l Catch2

%.out: %.o entropy_prob.o
	g++ -O3 -fsanitize=address -fsanitize=undefined -fsanitize=leak $^ -o $@

test_1.o: test_1.cpp
	g++ -c $$(pkg-config --cflags catch2) $$(pkg-config --libs-only-L catch2) $<

%.o: %.cpp
	g++ -c $<

clean:
	rm -f *.o *.out *.pdf *.log datos_P1.txt gprof-report.txt cachegrind-report.txt datos_P3.txt datos_P4.txt prof grind
	bash -c 'for ((i=100; i<=260; i+=20)) ; do rm datos_$$i.txt ; done'
