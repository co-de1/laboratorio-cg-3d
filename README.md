# 2D Transform Lab

Aplicação acadêmica desenvolvida em C++17 para demonstrar transformações geométricas 2D utilizando matrizes homogêneas implementadas manualmente e renderização com Modern OpenGL.

O projeto utiliza SFML 3 para gerenciamento da janela e eventos, enquanto OpenGL 3.3 Core é responsável pela renderização gráfica.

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
- `CoordinateSystem`: implementação original da conversão entre coordenadas cartesianas e coordenadas de tela.

### Camada gráfica

- **SFML 3 Window:** criação e gerenciamento da janela, eventos de teclado e mouse.
- **OpenGL 3.3 Core:** renderização da grade, eixos, triângulos, painel e interface.
- **GLAD 2:** carregamento das funções modernas do OpenGL.
- **Vertex Buffer Object (VBO):** armazenamento dos vértices enviados à GPU.
- **Vertex Array Object (VAO):** configuração dos atributos dos vértices.
- **Vertex Shader:** conversão das coordenadas de tela para coordenadas normalizadas (NDC).
- **Fragment Shader:** definição das cores dos elementos renderizados.

As transformações geométricas são calculadas pela implementação própria de matrizes em C++. O OpenGL é utilizado para desenhar os resultados, não para substituir a matemática do projeto.

## Pipeline de renderização

```text
TransformState
      |
      v
Vértices transformados
      |
      v
VBO / VAO
      |
      v
Vertex Shader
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

## Testes

Os testes automatizados verificam a camada matemática sem precisar criar uma janela gráfica.

Execute:

```bash
ctest --test-dir build-opengl --output-on-failure
```

Ou diretamente:

```bash
./build-opengl/matrix3-tests
```

Os testes contemplam identidade, translação, rotação, escala, reflexões, cisalhamento, multiplicação, composição, ordem das operações e reinicialização.

## Controles

A interface permite selecionar e aplicar seis tipos de transformação:

- Translation
- Rotation
- Scale
- Reflect X
- Reflect Y
- Shear

Os botões laterais permitem:

- Selecionar a transformação.
- Aplicar a transformação ao triângulo.
- Ajustar os parâmetros pelos controles X e Y.
- Desfazer a última operação.
- Reiniciar o estado da aplicação.

### Atalhos de teclado

| Tecla        | Ação                  |
| ------------ | --------------------- |
| `1`          | Translação            |
| `2`          | Rotação               |
| `3`          | Escala                |
| `4`          | Reflexão no eixo X    |
| `5`          | Reflexão no eixo Y    |
| `6`          | Cisalhamento          |
| `Enter`      | Aplicar transformação |
| `Setas`      | Ajustar parâmetros    |
| `U`          | Desfazer              |
| `0` ou `Esc` | Reiniciar             |

## Sistema de coordenadas

O sistema cartesiano utiliza Y positivo para cima.

A conversão para coordenadas de tela é:

```text
screenX = canvasWidth/2 + worldX * scale
screenY = canvasHeight/2 - worldY * scale
```

O Vertex Shader converte as coordenadas de tela para coordenadas normalizadas do OpenGL:

```text
x_ndc = 2 * screenX / viewportWidth - 1
y_ndc = 1 - 2 * screenY / viewportHeight
```

Dessa forma, a aplicação mantém a representação cartesiana enquanto utiliza o pipeline de renderização do OpenGL.
