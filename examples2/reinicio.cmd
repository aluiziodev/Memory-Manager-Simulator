# O segundo init descarta o estado anterior e reinicia os IDs.
init 64
alloc 48 next
init 16
alloc 16 next
# Memória cheia, endereço interior e ID inexistente.
alloc 1 first
freeaddr 1
freeid 99
freeid 1
alloc 16 best
stats
