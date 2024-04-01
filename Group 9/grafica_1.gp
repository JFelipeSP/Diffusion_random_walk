set xlabel 'N° iteraciones (tiempo)'
set ylabel 'Entropía'
set title 'Caja = 200x200; Malla = 10x10; N° Partículas = 400' enhanced
set format x "%.0t*10^{%T}"
set term pdf
set out "entropy.pdf"
plot "datos_P1.txt" w lp lw 2 ps 1 pt -1 