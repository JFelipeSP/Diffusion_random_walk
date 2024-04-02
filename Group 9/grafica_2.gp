file_base = "datos_"
num_files = (280-100)/20
set xlabel 'N° iteraciones (tiempo)'
set ylabel 'Entropía'
set format x "%.0s*10^{%T}"

#DESCOMENTAR ESTA PARTE PARA GENERAR UN PDF POR GRÁFICA (comentar la de abajo tmb)
do for [i=0:num_files] {
    set title sprintf("Boxside = %d", i*20 + 100) enhanced
    set term pdf
    set out sprintf("entropy_%d.pdf", i*20 + 100)
    plot sprintf("%s%d.txt", file_base, i*20 + 100) w lp lw 2 ps 1 pt -1 title sprintf("%d", i*20 + 100)
}

#DESCOMENTAR ESTA PARTE PARA VER TODO EN UNA SOLA GRÁFICA
#set title "Entropia vs tiempo para varios tamaños de caja" enhanced
#set term pdf
#set out "boxes.pdf"
#plot for [i=0:num_files] 'datos_'.(i*20 + 100).'.txt' w lp lw 2 ps 1 pt -1 title sprintf("%d", i*20 + 100)