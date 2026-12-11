# Quatro blocos de 8 MiB; o segundo é liberado.
# OPT pode manter o buraco entre os blocos ativos sem mover dados.
init 33554432
alloc 8388608 first
alloc 8388608 first
alloc 8388608 first
alloc 8388608 first
freeid 2
defrag init
alloc 8388608 first
