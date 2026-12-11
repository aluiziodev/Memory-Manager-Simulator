# Quatro blocos de 16 MiB. Liberar dois cria buracos separados.
init 67108864
alloc 16777216 first
alloc 16777216 first
alloc 16777216 first
alloc 16777216 first
freeaddr 0
freeid 3
# O pedido de 32 MiB só cabe após a compactação. Recebe o ID 5.
alloc 33554432 first
defrag end
alloc 33554432 first
