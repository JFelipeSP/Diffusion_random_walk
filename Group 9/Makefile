
SHELL:=/bin/bash

all: punto_1.out

plot1: entropy.pdf

plot1_prof: entropy_prof.pdf

entropy_prof.pdf: datos_input-profiling.txt grafica.gp
	gnuplot grafica_prof.gp

entropy.pdf: datos_input.txt grafica.gp
	gnuplot grafica.gp

datos_%.txt: %.txt punto_1.out
	./punto_1.out $<

%.out: %.o entropy_prob.o
	g++ -O3 -fsanitize=address -fsanitize=undefined -fsanitize=leak $^ -o $@

%.o: %.cpp
	g++ -c $<

clean:
	rm -f *.o *.out *.pdf datos_input.txt datos_input-profiling.txt 
