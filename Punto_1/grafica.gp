#set logscale x 
set xlabel 'N° iteraciones (tiempo)'
set ylabel 'Entropía'
set title 'Caja = 200x200; Malla = 10x10; N° Partículas = 400' enhanced
set term pdf
set out "entropy.pdf"
plot "datos_S1.txt" w lp lw 2 ps 1 pt -1 
set ylabel 'distancia RMS'
set out "distacia.pdf"
plot "datos_dist.txt" w lp lw 1 ps 1 pt 6 
#replot "pdf_5.txt" w lp lw 4 ps 1 pt 4 t "semilla_5"
