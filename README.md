# Simulador de alocação de memória em C

O executável `memsim` roda uma simulação duas vezes por rodada, com páginas normais e com Transparent Huge Pages (THP) do Linux. Ao concluir, imprime o tempo de cada modo em milissegundos e o ganho percentual em relação ao tempo normal.

## Compilar e executar no Linux

```sh
cmake -S . -B build-c -DCMAKE_BUILD_TYPE=Release
cmake --build build-c
./build-c/memsim
```

Sem argumentos, o simulador começa com 64 MiB. Ele preenche a memória, libera blocos alternados por ID e endereço, tenta uma alocação que falha por fragmentação, reutiliza os espaços com First, Best, Worst e Next Fit e compacta os dados nos três modos.

## Executar um roteiro do Trabalho 2

```sh
./build-c/memsim examples/defrag.cmd
./build-c/memsim - < examples/next-fit.cmd
```

Comece com `init <bytes>`. Um novo `init` reinicia a memória, os IDs e o cursor. Use `alloc <bytes> <first|best|worst|next>`, `freeid <id>`, `freeaddr <endereço>` e `defrag <init|end|opt>`. Os modos de compactação posicionam o espaço livre no início, no fim ou onde o total de bytes movidos é mínimo. Alocações sem espaço contíguo e liberações inválidas preservam o estado e o roteiro continua. As consultas `show` e `stats` entram na comparação dos resultados entre os modos.

## Testar os cenários de examples2

Na raiz do projeto, compile e confira o layout final esperado de cada roteiro (ID, endereço e tamanho dos blocos). Essa verificação funciona mesmo quando o kernel não disponibiliza THP.

```sh
cmake -S . -B build-c -DCMAKE_BUILD_TYPE=Release -DBUILD_TESTING=ON
cmake --build build-c
ctest --test-dir build-c -R '^examples2[.]' --output-on-failure
```

| Roteiros | O que verificar |
| --- | --- |
| `first.cmd`, `best.cmd`, `worst.cmd`, `next.cmd` | Diante dos mesmos buracos, o bloco de 7 bytes começa nos endereços 0, 16, 28 e 0, respectivamente. O Next Fit retorna ao início. |
| `reinicio.cmd` | Um novo `init` reinicia os IDs. Após lotar e liberar a arena, o ID 2 ocupa os 16 bytes. |
| `compactacao-init.cmd`, `compactacao-end.cmd`, `compactacao-opt.cmd` | Na mesma arena de 32 MiB, o novo bloco ocupa o endereço 0, 24 MiB ou 8 MiB, respectivamente. |
| `fragmentacao-64m.cmd` | Um pedido de 32 MiB falha com dois buracos separados de 16 MiB e tem sucesso após a compactação. |

Para **medir os tempos e o ganho** de um cenário, execute `./build-c/memsim examples2/fragmentacao-64m.cmd`. Para medir todos:

```sh
for roteiro in examples2/*.cmd; do
    echo "$roteiro"
    ./build-c/memsim "$roteiro" || break
done
```

Use os roteiros de 32 e 64 MiB para discutir desempenho. Nos roteiros de poucos bytes, pequenas variações no tempo medido produzem grandes diferenças percentuais.

## Medição

Cada tempo é a mediana de seis execuções com relógio monotônico. O ganho de cada linha é calculado como `100 × (tempo normal − tempo com Huge Pages) / tempo normal`. Um valor negativo indica que a execução com Huge Pages demorou mais. A ordem dos modos alterna a cada rodada. A região física é solicitada por um mapeamento anônimo cujo comprimento é arredondado para um múltiplo do tamanho de THP. Os endereços e limites lógicos continuam em bytes, inclusive nos exemplos pequenos.

O modo normal aplica `MADV_NOHUGEPAGE` e o modo THP aplica `MADV_HUGEPAGE`. Antes e depois da carga, o programa confere a cobertura da região em `/proc/self/smaps`. Se a cobertura inicial de THP for parcial, o programa solicita a promoção síncrona quando disponível na compilação e verifica a região por até mais dois segundos. A carga padrão pode reduzir a arena pela metade e reiniciar as seis rodadas de ambos os modos. Cada redução aparece no terminal. Os roteiros preservam a capacidade definida por `init`. Se a cobertura exigida continuar indisponível, o diagnóstico informa a quantidade observada em KiB e a comparação é encerrada.

| Etapa | Intervalo medido por rodada |
| --- | --- |
| Inicial | Mapeamento da arena, configuração da política de páginas, primeiro toque em toda a região e preparação dos metadados. Inclui a promoção explícita e a espera por THP quando necessárias. |
| Execução | Operações do roteiro ou da carga padrão, incluindo escrita e movimentação de blocos. |
| Total | Soma do tempo inicial e do tempo de execução na mesma rodada. A mediana é calculada depois dessa soma e pode diferir da soma das medianas exibidas. |

Leitura do roteiro, consultas a `/proc/self/smaps`, validação final dos dados e liberação do mapeamento ficam fora das três medidas.

O código principal está em `src/`. A versão anterior em C++ e Qt está em `legacy/`.
