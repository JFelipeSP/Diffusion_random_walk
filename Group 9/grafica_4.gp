set xlabel 'N° iteraciones (tiempo)'
set ylabel 'N° Partículas / Presión parcial'
#set title 'N° Partículas en función del tiempo' enhanced
set term pdf
set format x "%.0t*10^{%T}"
set out "PresionP.pdf"
g(x) = a*exp(-x/b)
fit g(x) "datos_P4.txt" via a, b
plot "datos_P4.txt", g(x) lc "red" lw 3 title sprintf("%f*exp(-t / %f)", a, b)