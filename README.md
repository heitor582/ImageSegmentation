# Segmentação de Imagens com Grafos

Este projeto implementa algoritmos de segmentação de imagens baseados em grafos, utilizando C++ e OpenCV.

Os algoritmos disponíveis são:

1. Felzenszwalb-Huttenlocher
2. Cousty Hierarchical MST
3. IFT — Image Foresting Transform

O programa carrega uma imagem, constrói um grafo com vizinhança 8-conectada e executa o algoritmo escolhido pelo usuário. O resultado é salvo como uma imagem colorida na pasta de saída.

---

## Estrutura esperada do projeto

```txt
.
├── CMakeLists.txt
├── include
│   ├── Graph.hpp
│   ├── ImageGraphBuilder.hpp
│   ├── SegmentationAlgorithm.hpp
│   ├── Felzenszwalb.hpp
│   ├── CoustyHierarchy.hpp
│   ├── IFT.hpp
│   └── Visualization.hpp
├── src
│   ├── main.cpp
│   ├── Graph.cpp
│   ├── ImageGraphBuilder.cpp
│   ├── Felzenszwalb.cpp
│   ├── CoustyHierarchy.cpp
│   ├── IFT.cpp
│   └── Visualization.cpp
├── imgs
│   ├── input
│   │   ├── color.png
│   │   ├── gray.png
│   │   └── chokito.png
│   └── output
└── README.md
```

Caso a pasta `imgs/output` não exista, crie-a antes de executar o programa.

---

# Requisitos

## Linux

Instale:

* C++ compiler, como `g++`
* CMake
* OpenCV

Em distribuições baseadas em Ubuntu/Debian:

```bash
sudo apt update
sudo apt install build-essential cmake libopencv-dev
```

Verifique a instalação:

```bash
g++ --version
cmake --version
pkg-config --modversion opencv4
```

---

## Windows

Instale:

* Visual Studio 2022 com suporte a C++
* CMake
* OpenCV

Também é possível usar o MinGW, mas recomenda-se Visual Studio pela integração mais simples com CMake e OpenCV.

### Opção recomendada: Visual Studio + CMake

1. Instale o Visual Studio 2022.
2. Durante a instalação, marque a opção:

```txt
Desktop development with C++
```

3. Instale o CMake.
4. Instale o OpenCV para Windows.
5. Configure a variável de ambiente `OpenCV_DIR` apontando para a pasta de configuração do OpenCV.

Exemplo:

```txt
C:\opencv\build
```

ou, dependendo da instalação:

```txt
C:\opencv\build\x64\vc16\lib
```

---

# Compilando no Linux

Na raiz do projeto, execute:

```bash
mkdir -p build
cd build
cmake ..
make
```

Depois rode o executável:

```bash
./executavel
```

Se o nome do executável no `CMakeLists.txt` for diferente, use o nome definido nele.

---

# Compilando no Windows com CMake

Abra o terminal na pasta raiz do projeto e execute:

```bat
mkdir build
cd build
cmake ..
cmake --build .
```

Depois execute o programa.

Dependendo do gerador usado pelo CMake, o executável pode estar em uma destas pastas:

```txt
build\Debug\
```

ou:

```txt
build\Release\
```

Exemplo:

```bat
Debug\executavel.exe
```

ou:

```bat
Release\executavel.exe
```

---

# Compilando no Windows com Visual Studio

Também é possível abrir diretamente a pasta do projeto no Visual Studio:

1. Abra o Visual Studio.
2. Clique em `Open a local folder`.
3. Selecione a pasta do projeto.
4. Aguarde o CMake configurar o projeto.
5. Compile usando `Build`.
6. Execute o programa pelo próprio Visual Studio.

---

# Como usar o programa

Ao executar o programa, será exibido um menu para escolher a imagem:

```txt
Choose an image:
1 - ColorImage
2 - GrayImage
3 - Black Cat
4 - Exit
Option:
```

Depois, será exibido o menu para escolher o algoritmo:

```txt
Choose an algorithm:
1 - Felzenszwalb-Huttenlocher
2 - Cousty Hierarchical MST
3 - IFT Image Foresting Transform
4 - Exit
Option:
```

Para o algoritmo Cousty, o programa também solicitará um valor de threshold:

```txt
Choose a threshold:
```

Após a execução, o resultado será exibido em uma janela e salvo na pasta:

```txt
./imgs/output/
```

O nome do arquivo de saída segue o formato:

```txt
output_algorithmOption.<algoritmo>_run.<execucao>.png
```

Exemplo:

```txt
output_algorithmOption.1_run.0.png
```

---

# Imagens de entrada

As imagens devem estar na pasta:

```txt
./imgs/input/
```

O programa espera encontrar os seguintes arquivos:

```txt
color.png
gray.png
chokito.png
```

Caso queira usar outras imagens, altere os caminhos dentro da função `chooseImage()` no arquivo `main.cpp`.

---

# Possíveis problemas

## Erro: Could not open image

Se aparecer:

```txt
Could not open image
```

verifique se:

1. A imagem existe na pasta `imgs/input`.
2. O nome do arquivo está correto.
3. O programa está sendo executado a partir da raiz correta do projeto.
4. A pasta `imgs/input` está no mesmo nível esperado pelo caminho relativo usado no código.

---

## Erro relacionado ao OpenCV no CMake

Se o CMake não encontrar o OpenCV, pode ser necessário informar manualmente o caminho de instalação.

No Linux, normalmente basta instalar:

```bash
sudo apt install libopencv-dev
```

No Windows, você pode rodar o CMake informando o caminho:

```bat
cmake -DOpenCV_DIR=C:\opencv\build ..
```

Dependendo da instalação, o caminho correto pode variar.

---

## A janela abre, mas o programa não termina

O programa usa:

```cpp
cv::waitKey(5000);
```

Isso significa que ele espera 5 segundos antes de exibir a opção se deseja testar outro algoritmo ou sair do programa.

---

# Exemplo de execução

```bash
./executavel
```

Escolha:

```txt
1 - ColorImage
```

Depois escolha:

```txt
1 - Felzenszwalb-Huttenlocher
```

O programa irá:

1. Carregar a imagem.
2. Criar o grafo da imagem.
3. Executar o algoritmo escolhido.
4. Gerar uma imagem segmentada.
5. Salvar o resultado em `imgs/output`.

---

# Observações

* Cada pixel da imagem é representado como um vértice do grafo.
* As arestas conectam pixels vizinhos usando vizinhança 8-conectada.
* O peso das arestas representa a diferença entre os pixels.
* A saída gerada pelo programa colore os segmentos usando cores aleatórias para facilitar a visualização.

---

# Autores
Bernardo Ladeira Kartabil
Caio Fernandes da Silva
Douglas Nicolas Silva Gomes
Gustavo Lopes Oliveira
Heitor Canhestro Vieira Moreira
Marcella Santos Belchior
Vitor Costa Oliveira Rolla
Yasmin Torres Moreira dos Santos

Projeto desenvolvido para a disciplina de Teoria dos Grafos.
