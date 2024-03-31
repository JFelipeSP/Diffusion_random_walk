#set logscale x 
set xlabel 'N° iteraciones (tiempo)'
set ylabel 'Distancia RMS'
set title 'Tamaño de la gota en función del tiempo' enhanced
set term pdf
set out "distacia.pdf"
plot "datos_dist.txt" w lp lw 1 ps 1 pt 6 
#replot "pdf_5.txt" w lp lw 4 ps 1 pt 4 t "semilla_5"