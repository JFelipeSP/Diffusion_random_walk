set xlabel 'N° iteraciones (tiempo)'
set ylabel 'Distancia RMS'
set title 'Tamaño de la gota en función del tiempo' enhanced
set format x "%.0t*10^{%T}"
set term pdf
set out "distacia.pdf"
f(x) = x**b
fit f(x) "datos_dist.txt" via b
plot "datos_dist.txt", f(x) lc "red" title "fit"