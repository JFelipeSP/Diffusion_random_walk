#set logscale x 
set xlabel 'N° iteraciones (tiempo)'
set ylabel 'Entropía'
set title 'Caja = 200x200; Malla = 10x10; N° Partículas = 400' enhanced
set term pdf
set out "entropy.pdf"
plot "datos_input.txt" w lp lw 2 ps 1 pt -1 
#replot "pdf_2.txt" w lp lw 4 ps 1 pt 6 t "semilla_2"
#replot "pdf_5.txt" w lp lw 4 ps 1 pt 4 t "semilla_5"
