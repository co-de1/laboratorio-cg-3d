# 3D Transform Lab

Aplicação acadêmica desenvolvida em C++17 para demonstrar transformações geométricas 2D e 3D utilizando matrizes implementadas manualmente e Modern OpenGL.

SFML 3 é utilizado exclusivamente para gerenciamento da janela, eventos e contexto OpenGL. OpenGL 3.3 Core é responsável pela renderização.

O núcleo matemático inclui operações 2D e 3D (`Vector3`, `Matrix4` e `Transform3D`). A aplicação exibe um cubo colorido com profundidade, eixos XYZ e grelha no plano XZ.

## Núcleo matemático 3D

`Matrix4` armazena valores em uma matriz de quatro linhas e quatro colunas acessada por `(linha, coluna)`. A representação é por linhas na memória e as transformações atuam sobre vetores-coluna:

```text
P' = M * P
P  = [x, y, z, w]^T
```

Translação ocupa a última coluna. Rotações seguem a regra da mão direita e recebem ângulos em radianos. `perspective` e `orthographic` usam a convenção de profundidade OpenGL, com a câmera olhando para `-Z` e NDC em `[-1, 1]`.

`Transform3D::modelMatrix()` compõe `T * Rz * Ry * Rx * S`, onde `position` é a translação, `rotation` contém rotações X/Y/Z em radianos e `scale` é a escala. Como os vetores são colunas, a escala é aplicada primeiro ao ponto, depois as rotações X, Y e Z, e por fim a translação.

## Transformações geométricas

A convenção utilizada em todo o projeto é a de vetores-coluna:

```text
P' = M * P

P  = [x, y, 1]^T
P' = [x', y', 1]^T
```

### Translação

```text
T(tx, ty) = | 1  0  tx |
            | 0  1  ty |
            | 0  0   1 |
```

### Rotação anti-horária

```text
R(theta) = | cos(theta)  -sin(theta)  0 |
           | sin(theta)   cos(theta)  0 |
           |     0             0      1 |
```

A interface recebe ângulos em graus e os converte para radianos antes de construir a matriz.

### Escala

```text
S(sx, sy) = | sx  0   0 |
            | 0   sy  0 |
            | 0   0   1 |
```

### Reflexões

Reflexão no eixo X:

```text
| 1  0  0 |
| 0 -1  0 |
| 0  0  1 |
```

Reflexão no eixo Y:

```text
|-1  0  0 |
| 0  1  0 |
| 0  0  1 |
```

### Cisalhamento

```text
H(shx, shy) = | 1   shx  0 |
              | shy  1   0 |
              | 0    0   1 |
```

As coordenadas transformadas são:

```text
x' = x + shx*y
y' = y + shy*x
```

## Composição de transformações

A multiplicação de matrizes utiliza vetores-coluna:

```text
C = A * B
C * P = A * (B * P)
```

Portanto, em `T * R * P`, a rotação é aplicada primeiro e a translação por último.

A classe `TransformState` adiciona operações ao histórico e recalcula a matriz composta a partir da identidade:

```text
resultado = operacaoAtual * resultado
```

Os vértices originais são preservados. Cada transformação é calculada a partir desses vértices, evitando o acúmulo de erros decorrente de transformações repetidas.

## Arquitetura

### Camada matemática

- `Matrix3`: construção de matrizes de transformação, multiplicação matriz-matriz e matriz-vetor.
- `TransformState`: gerenciamento dos parâmetros, histórico de operações, matriz resultante e vértices transformados.
- `Vector3`, `Matrix4` e `Transform3D`: primitivas matemáticas 3D, projeções/view e matriz Model utilizadas pelo renderer.
- `Geometry`: geradores procedurais indexados de cubo, esfera, cilindro, cone e plano.
- `CoordinateSystem`: implementação original da conversão entre coordenadas cartesianas e coordenadas de tela.

### Camada gráfica

- **SFML 3 Window:** criação e gerenciamento da janela, eventos e contexto OpenGL.
- **OpenGL 3.3 Core:** renderização da cena 3D.
- **GLAD 2:** carregamento das funções modernas do OpenGL.
- **`Shader`:** carregamento, compilação e vínculo dos shaders externos GLSL 330.
- **`Mesh`:** propriedade RAII de VAO, VBO e EBO.
- **`Renderer`:** envio de Model, View e Projection e desenho das malhas.
- **`Camera`:** orbita em coordenadas esféricas, zoom limitado e alternância de projeção.
- **HUD:** texto bitmap próprio desenhado por OpenGL com posição, rotação, escala, projeção e ajuda dos controles.

As transformações geométricas são calculadas pelas matrizes próprias em C++, sem GLM, SFML Graphics ou OpenGL legado.

## Pipeline de renderização

```text
Renderer (Model / View / Projection)
      |
      v
VAO / VBO / EBO
      |
      v
Vertex Shader (GLSL 330)
      |
      v
Rasterização
      |
      v
Fragment Shader
      |
      v
Framebuffer
```

## Dependências

O projeto requer:

- CMake 3.22 ou superior.
- Compilador C++ com suporte a C++17.
- SFML 3 com o componente Window.
- OpenGL 3.3 ou superior.
- Python 3 e Jinja2 para geração do GLAD.
- Conexão com a internet durante a primeira configuração, para obtenção do GLAD pelo CMake FetchContent.

No Debian/Ubuntu, instale as dependências principais:

```bash
sudo apt update
sudo apt install build-essential cmake libsfml-dev libgl1-mesa-dev python3 python3-venv
```

O GLAD é obtido automaticamente pelo CMake.

Caso utilize um ambiente virtual Python, instale o Jinja2 nele:

```bash
python3 -m venv .venv
source .venv/bin/activate
python -m pip install Jinja2
```

## Compilação

Configure o projeto:

```bash
cmake -S . -B build-opengl
```

Compile:

```bash
cmake --build build-opengl -j
```

Execute a aplicação:

```bash
./build-opengl/2d-transform-lab
```

A cena inicial mostra um cubo colorido sobre uma grelha XZ. Use `Tab` para alternar entre cubo, esfera, cilindro, cone e plano; o objeto atual aparece no HUD. Os eixos X, Y e Z são vermelho, verde e azul, respectivamente. Os shaders GLSL 330 são carregados de `build-opengl/shaders`.

### Controles da cena 3D

| Entrada                     | Ação                                       |
| --------------------------- | ------------------------------------------ |
| Arrastar com botão esquerdo | Orbitar a câmera                           |
| Roda do mouse               | Zoom                                       |
| `1`, `2`, `3`               | Selecionar translação, rotação ou escala   |
| `X`, `Y`, `Z`               | Selecionar eixo                            |
| `Tab`                       | Alternar primitiva geométrica              |
| Setas                       | Ajustar o eixo selecionado                 |
| `U`                         | Desfazer a última transformação            |
| `P`                         | Alternar perspectiva/ortográfica           |
| `0`                         | Reiniciar transformação, câmera e projeção |
| `Esc`                       | Fechar                                     |

Translação altera 0,25 unidade por passo; rotação altera 5 graus; escala altera 0,1 e permanece positiva.

## Testes

Os testes automatizados verificam as camadas matemáticas 2D e 3D sem precisar criar uma janela gráfica.

Execute:

```bash
ctest --test-dir build-opengl --output-on-failure
```

Ou diretamente:

```bash
./build-opengl/matrix3-tests
```

Os testes 2D contemplam identidade, translação, rotação, escala, reflexões, cisalhamento, multiplicação, composição, ordem das operações e reinicialização. Os testes 3D cobrem vetores, transformações, composição, vetores homogêneos, câmera, projeções e matriz Model.
O alvo `geometry-tests` verifica contagens de vértices/índices, validade dos índices, área dos triângulos e orientação de cada primitiva.

## Sistema de coordenadas 3D

O mundo utiliza Y positivo para cima e a câmera observa a origem a partir de uma posição elevada. A câmera usa `Matrix4::lookAt`, enquanto a projeção perspectiva usa o aspect ratio atualizado pelo evento de redimensionamento. A grelha está no plano XZ, logo abaixo da base do cubo. O teste de profundidade é habilitado para resolver a visibilidade entre as faces e a grelha.
