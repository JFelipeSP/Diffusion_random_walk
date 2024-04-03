set xlabel 'N° iteraciones (tiempo)'
set ylabel 'Distancia RMS'
#set title 'Tamaño de la gota en función del tiempo' enhanced
set format x "%.0s*10^{%T}"
set term pdf
set out "distacia.pdf"
f(x) = x**b
fit [0:7000] f(x) "datos_P3.txt" via b  # Specify range here
plot "datos_P3.txt", f(x) lc "red" lw 3 title sprintf("t^{%f}", b)
