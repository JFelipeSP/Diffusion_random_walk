set xlabel 'tiempo'
set ylabel 'N° Partículas / Presión parcial'
set title 'N° Partículas en función del tiempo' enhanced
set term pdf
set format x "%.0t*10^{%T}"
set out "PresionP.pdf"
f(x) = exp((a - x) / b)
fit f(x) "datos_P4.txt" via a, b
plot "datos_P4.txt" u 1:2, f(x) lc "navy" title sprintf("exp((%f - t) / %f)", a, b)