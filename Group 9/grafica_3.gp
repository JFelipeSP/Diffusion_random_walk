set xlabel 'N° iteraciones (tiempo)'
set ylabel 'Distancia RMS'
#set title 'Tamaño de la gota en función del tiempo' enhanced
set format x "%.0t*10^{%T}"
set term pdf
set out "distacia.pdf"
f(x) = x**b
fit f(x) "datos_P3.txt" via b
plot "datos_P3.txt", f(x) lc "navy" title sprintf("t^{%f}", b)
