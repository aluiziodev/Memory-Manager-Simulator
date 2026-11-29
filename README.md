# Memory Manager Simulator

Projeto em C++ para simulação da alocação de memória. A interface em Qt6 exibe blocos alocados, espaços livres e uma escala de endereços. O executável de linha de comando aceita comandos interativos e roteiros de texto.

As classes, estruturas de dados, algoritmos e decisões de interface estão descritos em [Decisões de implementação](docs/implementacao.md).

## Compilar a CLI e a interface gráfica

Extraia o pacote em uma pasta nova e abra um terminal na pasta que contém `CMakeLists.txt`. O build com Qt gera **os dois executáveis** em `build-qt/`. Execute-os depois que a compilação e o CTest terminarem com sucesso. Na configuração completa, o resultado esperado é **20 testes aprovados**.

### Linux (Ubuntu 22.04/24.04)

Em um terminal Linux, instale o compilador, CMake, Ninja e Qt 6. O pacote `qt6-wayland` permite usar a janela diretamente em sessões Wayland.

```sh
sudo apt update
sudo apt install build-essential cmake ninja-build qt6-base-dev qt6-wayland
bash scripts/build-qt.sh
./build-qt/memsim-visual
```

O script configura o projeto com Ninja, compila e executa o CTest. Em uma cópia de desenvolvimento com `build-qt/` já configurada com outro gerador, use uma extração nova do pacote para evitar conflito de cache e executáveis antigos.

Se o Qt estiver em um prefixo personalizado, configure com `CMAKE_PREFIX_PATH=/caminho/do/qt bash scripts/build-qt.sh`. Em outras distribuições, instale os pacotes equivalentes de Qt 6 Widgets, compilador, CMake e Ninja.

### Windows (PowerShell)

Instale o [Qt pelo instalador oficial](https://doc.qt.io/qt-6/get-and-install-qt.html). Selecione **Qt 6.x → MinGW 64-bit** (com Qt Widgets) e, em **Developer and Designer Tools**, o **MinGW compatível com essa versão do Qt**, além de Ninja e CMake. Também é possível instalar [CMake separadamente](https://cmake.org/download/); use CMake 3.22 ou mais recente. Qt Creator é opcional: ele sozinho não instala Qt nem o compilador.

Abra o PowerShell **na raiz do repositório** e rode os comandos para compilar e executar:

```powershell
$env:PATH = 'C:\Qt\Tools\mingw1310_64\bin;C:\Qt\6.10.1\mingw_64\bin;' + $env:PATH
cmake -S . -B build-qt -G Ninja -DCMAKE_MAKE_PROGRAM=C:/Qt/Tools/Ninja/ninja.exe -DCMAKE_CXX_COMPILER=C:/Qt/Tools/mingw1310_64/bin/g++.exe -DCMAKE_PREFIX_PATH=C:/Qt/6.10.1/mingw_64 -DMEMSIM_BUILD_VISUAL=ON
cmake --build build-qt
ctest --test-dir build-qt --output-on-failure
.\build-qt\memsim-visual.exe
```

Os caminhos acima correspondem ao Qt 6.10.1 com MinGW 13.1. Ajuste-os conforme a instalação. Após a compilação, o executável visual também pode ser aberto pelo Explorador de Arquivos na pasta `build-qt`, junto às DLLs e aos plugins copiados pelo build.

## Executar a CLI

No Linux, abra uma sessão interativa ou passe um dos roteiros pela entrada padrão:

```sh
./build-qt/memsim
```

```sh
./build-qt/memsim < examples/next-fit.cmd
```

No Windows com o build Ninja acima, use o PowerShell:

```powershell
.\build-qt\memsim.exe
```

```powershell
Get-Content .\examples\next-fit.cmd | .\build-qt\memsim.exe
```

Na sessão interativa, digite um comando por linha. Experimente `init 32`, `alloc 8 next` e `show`. O mapa deve mostrar o ID 1 em @0, 8 B ocupados e 24 B livres. Encerre com Ctrl+D no Linux ou Ctrl+Z seguido de Enter no Windows. Ao executar o roteiro Next Fit completo por arquivo, espere 26 B ocupados, 6 B livres, dois buracos e uso de 81.25%.

### Build opcional sem interface gráfica

Para compilar apenas a CLI e os testes independentes de Qt, use um compilador C++17 e CMake 3.20 ou superior:

```sh
cmake -S . -B build -DMEMSIM_BUILD_VISUAL=OFF
cmake --build build --config Debug
ctest --test-dir build -C Debug --output-on-failure
```

Essa configuração tem 11 testes. No Linux com Make ou Ninja, execute `./build/memsim`. No Windows, use `.\build\Debug\memsim.exe` com Visual Studio ou `.\build\memsim.exe` com Ninja de configuração única.

## Referência dos comandos

Comece o roteiro com `init` e escreva um comando por linha. Tamanhos e endereços são expressos em bytes.

| Comando | Efeito | Exemplo |
|---|---|---|
| `init <tamanho>` | Cria uma memória livre do tamanho indicado. Se já houver uma simulação, reinicia a memória, os IDs e o ponteiro do Next Fit. | `init 32` |
| `alloc <tamanho> <algoritmo>` | Aloca um bloco contíguo usando `first`, `best`, `worst` ou `next` e atribui um ID ao bloco. | `alloc 8 next` |
| `freeid <id>` | Libera o bloco com esse ID e une os espaços livres adjacentes. | `freeid 1` |
| `freeaddr <endereço>` | Libera o bloco pelo **endereço inicial** e une os espaços livres adjacentes. Um endereço no interior do bloco gera erro. | `freeaddr 0` |
| `show` | Exibe o mapa de memória, os blocos ativos e as estatísticas. | `show` |
| `stats` | Exibe capacidade, bytes ocupados e livres, número de buracos, maior buraco e percentual de uso. | `stats` |
| `defrag <modo>` | Compacta a memória preservando a ordem dos blocos. `init` deixa o **espaço livre no início**, `end` deixa o espaço livre no fim e `opt` escolhe a posição que minimiza os bytes movidos. | `defrag init` |

## Usar a interface visual

Abra `memsim-visual`, clique em **Abrir roteiro…** e selecione `examples/next-fit.cmd`. A prévia começa no passo 0 de 7. Ao clicar em **Avançar**, o primeiro comando (`init 32`) cria um único buraco. No painel **Passo atual**, entre o mapa e a tabela, devem aparecer 0 B ocupados, 32 B livres, 1 buraco, maior buraco de 32 B e uso de 0.00%.

O roteiro usa um comando por linha. Linhas em branco e comentários iniciados por `#` são ignorados nos dois modos. A CLI executa `show` e `stats`; a janela já atualiza mapa e estatísticas a cada passo. **Voltar** restaura o estado anterior, inclusive IDs e ponteiro. **Reiniciar** retorna ao passo 0. **Reproduzir** aceita intervalos como `0,5` ou `0.5` segundo. A reprodução para no fim, ao clicar em **Pausar** ou ao navegar manualmente.
