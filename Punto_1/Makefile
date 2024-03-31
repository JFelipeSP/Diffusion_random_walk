
SHELL:=/bin/bash

all: entropy.pdf

entropy.pdf: grafica.gp datos_S1.txt
	gnuplot $<

datos_S1.txt: punto_1.out input.txt
	./punto_1.out

%.out: %.o entropy_prob.o
	g++ -O3 -fsanitize=address -fsanitize=undefined -fsanitize=leak $^ -o $@

%.o: %.cpp
	g++ -c $<

clean:
	rm -f *.o *.out *.pdf datos_S1.txt datos_dist.txt
