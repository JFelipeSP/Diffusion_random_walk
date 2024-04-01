set xlabel 'tiempo'
set ylabel 'N° Partículas'
set title 'N° Partículas en función del tiempo' enhanced
set term pdf
set format x "%.0t*10^{%T}"
set out "nparticles.pdf"
f(x) = exp((a-x)/b)
fit f(x) "datos_P4.txt" via a, b
plot "datos_P4.txt", f(x) lc "red"