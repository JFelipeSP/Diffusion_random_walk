#set logscale x 
set xlabel 'N° iteraciones (tiempo)'
set ylabel 'Entropía'
set term pdf
set out "entropy_prof.pdf"
plot "datos_input-profiling.txt" w lp lw 2 ps 1 pt -1 
#replot "pdf_2.txt" w lp lw 4 ps 1 pt 6 t "semilla_2"
#replot "pdf_5.txt" w lp lw 4 ps 1 pt 4 t "semilla_5"
