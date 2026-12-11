# Buracos de 12, 8 e 16 bytes. O cursor está no fim da arena.
# O ID 7 deve começar no endereço 28.
init 48
alloc 12 first
alloc 4 first
alloc 8 first
alloc 4 first
alloc 16 first
alloc 4 first
freeid 1
freeid 3
freeid 5
alloc 7 worst
