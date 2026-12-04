# 2D Transform Lab

Aplicacao academica em C++17 com SFML 3.0.2 para demonstrar transformacoes
geometricas 2D implementadas manualmente com matrizes homogeneas.

## Transformacoes

A convencao usada por todo o projeto e de vetor-coluna:

```text
P' = M * P

P  = [x, y, 1]^T
P' = [x', y', w]^T
```

### Translacao

```text
T(tx, ty) = | 1  0  tx |
            | 0  1  ty |
            | 0  0   1 |
```

### Rotacao anti-horaria

```text
R(theta) = | cos(theta)  -sin(theta)  0 |
           | sin(theta)   cos(theta)  0 |
           |     0             0      1 |
```

A interface recebe graus e converte para radianos antes de construir a matriz.

### Escala

```text
S(sx, sy) = | sx  0   0 |
            | 0   sy  0 |
            | 0   0   1 |
```

### Reflexoes

```text
X = | 1  0  0 |
    | 0 -1  0 |
    | 0  0  1 |

Y = |-1  0  0 |
    | 0  1  0 |
    | 0  0  1 |
```

`ReflectionX` reflete no eixo X e `ReflectionY` reflete no eixo Y.

### Cisalhamento

```text
H(shx, shy) = | 1  shx  0 |
              | shy 1   0 |
              | 0   0   1 |
```

Com `shy = 0`, o efeito e horizontal:

```text
x' = x + shx*y
```

## Composicao

A multiplicacao matriz-matriz usa vetores-coluna e a ordem:

```text
C = A * B
C * P = A * (B * P)
```

Portanto, em `T * R * P`, a rotacao `R` e aplicada primeiro e a translacao `T`
por ultimo. A classe `TransformState` adiciona uma operacao por vez e sempre
recalcula a matriz composta a partir da identidade:

```text
resultado = operacaoAtual * resultado
```

Os vertices originais sao armazenados em `TransformState` e nunca sao
substituidos pelos vertices transformados. Isso evita acumulacao de erros e
transformacao repetida.

## Arquitetura

- `Matrix3`: identidade, construcoes matriciais, multiplicacao manual e acesso
  aos elementos.
- `TransformState`: parametros, historico de operacoes, matriz resultante e
  vertices originais/transformados.
- `CoordinateSystem`: conversao entre coordenadas cartesianas e coordenadas de
  tela, mantendo a inversao do eixo Y.
- `main.cpp`: eventos, botoes, teclado e renderizacao SFML.

Nenhuma transformacao pronta de SFML, como `sf::Transform`, `setRotation` ou
`setScale`, e usada para executar a matematica.

## Dependencias Linux

O projeto requer:

- CMake 3.22 ou superior
- Compilador C++ com suporte a C++17
- SFML 3.0.2 com o componente `Graphics`

No Debian/Ubuntu, por exemplo:

```bash
sudo apt install cmake build-essential libsfml-dev
```

## Compilar e executar

```bash
cd 2d-transform-lab
cmake -S . -B build
cmake --build build
./build/2d-transform-lab
```

## Testes

Os testes usam apenas a matematica e nao dependem de uma janela grafica:

```bash
ctest --test-dir build --output-on-failure
```

Ou execute diretamente:

```bash
./build/matrix3-tests
```

Os casos cobrem identidade, translacao, rotacao, escala, reflexoes,
cisalhamento, multiplicacao, composicao, ordem e reset.

## Controles

- Use os botoes laterais para selecionar Translation, Rotation, Scale,
  Reflect X, Reflect Y ou Shear.
- Clique em `Aplicar transformacao` para adicionar a operacao atual ao historico.
- Use `- X`, `+ X`, `- Y` e `+ Y` para ajustar parametros.
- `Undo` remove a ultima operacao.
- `Reset` restaura os parametros, o historico e os vertices.

Teclas alternativas:

- `1` a `6`: selecionar transformacoes
- `Enter`: aplicar
- `Setas`: ajustar os parametros selecionados
- `U`: desfazer
- `0` ou `Esc`: reset

## Sistema de coordenadas

O plano cartesiano usa Y positivo para cima. Na conversao para tela:

```text
screenX = canvasWidth/2 + worldX * scale
screenY = canvasHeight/2 - worldY * scale
```
