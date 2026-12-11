# Carga do slide do Trabalho 2, com arena fixa de 16 MiB.
init 16777216

# Preenche a arena com 128 blocos de 128 KiB.
alloc 131072 first
alloc 131072 first
alloc 131072 first
alloc 131072 first
alloc 131072 first
alloc 131072 first
alloc 131072 first
alloc 131072 first
alloc 131072 first
alloc 131072 first
alloc 131072 first
alloc 131072 first
alloc 131072 first
alloc 131072 first
alloc 131072 first
alloc 131072 first
alloc 131072 first
alloc 131072 first
alloc 131072 first
alloc 131072 first
alloc 131072 first
alloc 131072 first
alloc 131072 first
alloc 131072 first
alloc 131072 first
alloc 131072 first
alloc 131072 first
alloc 131072 first
alloc 131072 first
alloc 131072 first
alloc 131072 first
alloc 131072 first
alloc 131072 first
alloc 131072 first
alloc 131072 first
alloc 131072 first
alloc 131072 first
alloc 131072 first
alloc 131072 first
alloc 131072 first
alloc 131072 first
alloc 131072 first
alloc 131072 first
alloc 131072 first
alloc 131072 first
alloc 131072 first
alloc 131072 first
alloc 131072 first
alloc 131072 first
alloc 131072 first
alloc 131072 first
alloc 131072 first
alloc 131072 first
alloc 131072 first
alloc 131072 first
alloc 131072 first
alloc 131072 first
alloc 131072 first
alloc 131072 first
alloc 131072 first
alloc 131072 first
alloc 131072 first
alloc 131072 first
alloc 131072 first
alloc 131072 first
alloc 131072 first
alloc 131072 first
alloc 131072 first
alloc 131072 first
alloc 131072 first
alloc 131072 first
alloc 131072 first
alloc 131072 first
alloc 131072 first
alloc 131072 first
alloc 131072 first
alloc 131072 first
alloc 131072 first
alloc 131072 first
alloc 131072 first
alloc 131072 first
alloc 131072 first
alloc 131072 first
alloc 131072 first
alloc 131072 first
alloc 131072 first
alloc 131072 first
alloc 131072 first
alloc 131072 first
alloc 131072 first
alloc 131072 first
alloc 131072 first
alloc 131072 first
alloc 131072 first
alloc 131072 first
alloc 131072 first
alloc 131072 first
alloc 131072 first
alloc 131072 first
alloc 131072 first
alloc 131072 first
alloc 131072 first
alloc 131072 first
alloc 131072 first
alloc 131072 first
alloc 131072 first
alloc 131072 first
alloc 131072 first
alloc 131072 first
alloc 131072 first
alloc 131072 first
alloc 131072 first
alloc 131072 first
alloc 131072 first
alloc 131072 first
alloc 131072 first
alloc 131072 first
alloc 131072 first
alloc 131072 first
alloc 131072 first
alloc 131072 first
alloc 131072 first
alloc 131072 first
alloc 131072 first
alloc 131072 first
alloc 131072 first
alloc 131072 first
alloc 131072 first

# Libera blocos alternados, ora pelo ID, ora pelo endereço inicial.
freeid 1
freeaddr 262144
freeid 5
freeaddr 786432
freeid 9
freeaddr 1310720
freeid 13
freeaddr 1835008
freeid 17
freeaddr 2359296
freeid 21
freeaddr 2883584
freeid 25
freeaddr 3407872
freeid 29
freeaddr 3932160
freeid 33
freeaddr 4456448
freeid 37
freeaddr 4980736
freeid 41
freeaddr 5505024
freeid 45
freeaddr 6029312
freeid 49
freeaddr 6553600
freeid 53
freeaddr 7077888
freeid 57
freeaddr 7602176
freeid 61
freeaddr 8126464
freeid 65
freeaddr 8650752
freeid 69
freeaddr 9175040
freeid 73
freeaddr 9699328
freeid 77
freeaddr 10223616
freeid 81
freeaddr 10747904
freeid 85
freeaddr 11272192
freeid 89
freeaddr 11796480
freeid 93
freeaddr 12320768
freeid 97
freeaddr 12845056
freeid 101
freeaddr 13369344
freeid 105
freeaddr 13893632
freeid 109
freeaddr 14417920
freeid 113
freeaddr 14942208
freeid 117
freeaddr 15466496
freeid 121
freeaddr 15990784
freeid 125
freeaddr 16515072

# Nenhum espaço contíguo comporta este pedido de 128 KiB + 1 byte.
alloc 131073 first

# Reutiliza os buracos com pedidos crescentes e as quatro políticas.
alloc 65536 first
alloc 65600 best
alloc 65664 worst
alloc 65728 next
alloc 65792 first
alloc 65856 best
alloc 65920 worst
alloc 65984 next
alloc 66048 first
alloc 66112 best
alloc 66176 worst
alloc 66240 next
alloc 66304 first
alloc 66368 best
alloc 66432 worst
alloc 66496 next
alloc 66560 first
alloc 66624 best
alloc 66688 worst
alloc 66752 next
alloc 66816 first
alloc 66880 best
alloc 66944 worst
alloc 67008 next
alloc 67072 first
alloc 67136 best
alloc 67200 worst
alloc 67264 next
alloc 67328 first
alloc 67392 best
alloc 67456 worst
alloc 67520 next
alloc 67584 first
alloc 67648 best
alloc 67712 worst
alloc 67776 next
alloc 67840 first
alloc 67904 best
alloc 67968 worst
alloc 68032 next
alloc 68096 first
alloc 68160 best
alloc 68224 worst
alloc 68288 next
alloc 68352 first
alloc 68416 best
alloc 68480 worst
alloc 68544 next
alloc 68608 first
alloc 68672 best
alloc 68736 worst
alloc 68800 next
alloc 68864 first
alloc 68928 best
alloc 68992 worst
alloc 69056 next
alloc 69120 first
alloc 69184 best
alloc 69248 worst
alloc 69312 next
alloc 69376 first
alloc 69440 best
alloc 69504 worst
alloc 69568 next

# Compacta na mesma ordem da carga interna.
defrag opt
defrag init
defrag end
