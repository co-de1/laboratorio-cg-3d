# Laboratório de Computação Gráfica 3D

Aplicação acadêmica em C++17 para explorar transformações, câmera, projeções,
geometrias procedurais e iluminação em uma cena 3D renderizada com Modern
OpenGL 3.3 Core. A matemática de vetores e matrizes é implementada no próprio
projeto, sem GLM ou APIs gráficas legadas.

## Objetivos acadêmicos

- Compreender transformações 3D por matrizes homogêneas e a ordem de composição.
- Relacionar transformações de modelo, visão e projeção no pipeline gráfico.
- Explorar projeções perspectiva e ortográfica e uma câmera orbital.
- Observar a construção de malhas indexadas e o efeito da iluminação Phong.

## Funcionalidades implementadas

- Translação, rotação e escala independentes nos eixos X, Y e Z.
- Composição da matriz de modelo e matriz normal para escalas não uniformes.
- Seleção de cubo, esfera, cilindro, cone e plano gerados proceduralmente.
- Câmera orbital com zoom e alternância entre projeção perspectiva e ortográfica.
- Iluminação Phong configurável, com componentes ambiente, difusa e especular,
  brilho e direção da luz.
- HUD desenhado pelo renderer, com estado da cena e resumo dos controles.
- Histórico de transformações com Undo e Reset dos parâmetros da cena.
- Grelha no plano XZ, eixos coloridos e teste de profundidade.

## Tecnologias

- C++17 e CMake 3.22 ou superior.
- SFML 3, usada para janela, eventos e contexto OpenGL.
- OpenGL 3.3 Core e GLAD 2 para carregar as funções OpenGL.
- GLSL 330 para os shaders de vértice e fragmento.
- CTest para executar os testes automatizados.

SFML Graphics não é usada para renderizar a cena. Não há dependência de GLM.

## Arquitetura do projeto

- **Matemática:** `Vector3`, `Matrix4`, `Transform3D` e `Camera`.
- **Geometrias:** `Geometry` cria os dados de vértices e índices das primitivas.
- **Recursos gráficos:** `Shader` compila/vincula GLSL; `Mesh` administra VAO,
  VBO e EBO com propriedade RAII.
- **Renderização:** `Renderer` configura estado OpenGL, envia matrizes e dados
  de iluminação, desenha malhas, grelha, eixos e HUD.
- **Aplicação:** `main.cpp` cria a janela e contexto SFML e encaminha eventos
  de teclado, mouse e redimensionamento.
- **Shaders:** `mesh.vert` e `mesh.frag` implementam as etapas de vértice e
  fragmento da cena.

## Transformações 3D

`Transform3D` armazena posição, rotação e escala como `Vector3`. A rotação é
expressa em radianos. Os controles incrementam a rotação em 5 graus, a
translação em 0,25 unidade e a escala em 0,1, com escala mínima de 0,1.

A matriz Model é composta nesta ordem:

```text
M = T * Rz * Ry * Rx * S
```

Como os pontos são vetores-coluna, `M * P` aplica primeiro escala, depois
rotação X, Y e Z, e por fim translação. A matriz normal é calculada pela
transposta da inversa de Model para que as normais continuem corretas sob
escala não uniforme.

### Matrizes homogêneas e composição

`Matrix4` representa matrizes 4×4. Um ponto é representado por
`P = [x, y, z, 1]ᵀ`, enquanto uma direção usa componente homogênea `w = 0`.
Isso permite representar translação, rotação e escala por multiplicações
matriciais. Para composição `A * B * P`, a transformação `B` atua primeiro.

## Pipeline gráfica OpenGL

```text
Vértices/índices -> VAO, VBO e EBO -> Vertex Shader GLSL 330
    -> rasterização -> Fragment Shader GLSL 330 -> framebuffer
```

O vertex shader transforma a posição com Model, View e Projection e transforma
as normais com a matriz normal. O fragment shader calcula as cores da cena. O
renderer usa profundidade e descarte de faces traseiras para as malhas 3D.
O HUD também é construído como geometria e desenhado pelo mesmo pipeline
OpenGL, sem SFML Graphics.

## Câmara e projeções

A câmera observa o alvo na origem, permite orbitar com o mouse e aproximação ou
afastamento com a roda. A matriz View é criada com `lookAt`. A projeção é
atualizada com a proporção da janela e pode alternar entre:

- **Perspectiva:** campo de visão vertical de 45 graus, planos de recorte 0,1 e
  100; objetos mais distantes aparentam ser menores.
- **Ortográfica:** mantém o enquadramento sem redução aparente por distância.

A convenção é a de OpenGL: a câmera olha para `-Z` e a profundidade normalizada
fica no intervalo `[-1, 1]`.

## Geometrias procedurais

`Geometry` fornece malhas indexadas com posição, cor e normal por vértice para
cubo, esfera, cilindro, cone e plano. A aplicação também gera a grelha XZ e os
eixos X, Y e Z. Os testes verificam índices, normais, triângulos não
degenerados e orientação das faces.

## Iluminação Phong

O fragment shader implementa os termos ambiente, difuso e especular do modelo
Phong:

- Ambiente: intensidade ambiente multiplicada pela cor do material.
- Difuso: produto escalar entre normal e direção da luz, limitado a zero.
- Especular: reflexão da luz e direção de visão, controlada pelo brilho.

A tecla `L` alterna a iluminação. Os controles permitem ajustar intensidades,
brilho e ângulos de azimute e elevação da luz. A grelha e os eixos são
desenhados sem iluminação.

## Requisitos e dependências

- CMake 3.22+ e compilador C/C++ com suporte a C++17.
- SFML 3 com componente Window e respectivos arquivos de desenvolvimento.
- OpenGL 3.3 Core (ou superior) e drivers compatíveis.
- Python 3 e Jinja2 para a geração do GLAD.
- Acesso à internet na primeira configuração, pois o CMake baixa GLAD 2
  (v2.0.6) via FetchContent.

Instale uma distribuição de SFML 3 compatível com `find_package(SFML 3)` e
as dependências de desenvolvimento de CMake, compilador, OpenGL, Python 3 e
Jinja2. Alguns gerenciadores ainda oferecem SFML 2 no pacote padrão; confirme
que a versão 3 está instalada.

## Compilação e execução

Configure uma árvore de build limpa:

```bash
cmake -S . -B build
```

Compile todos os alvos:

```bash
cmake --build build --parallel
```

Execute a aplicação:

```bash
./build/laboratorio-cg-3d
```

Os shaders são copiados para `build/shaders` durante a configuração do CMake.

## Controles da aplicação

| Entrada | Ação |
| --- | --- |
| Arrastar com botão esquerdo | Orbitar a câmera |
| Roda do mouse | Zoom da câmera |
| `1`, `2`, `3` | Selecionar translação, rotação ou escala |
| `X`, `Y`, `Z` | Selecionar eixo |
| Setas | Ajustar no sentido positivo (`↑`, `→`) ou negativo (`↓`, `←`) |
| `Tab` | Alternar cubo, esfera, cilindro, cone e plano |
| `U` | Desfazer a última transformação |
| `P` | Alternar projeção perspectiva/ortográfica |
| `L` | Alternar iluminação |
| `Q` / `E` | Diminuir/aumentar intensidade ambiente |
| `R` / `F` | Diminuir/aumentar intensidade difusa |
| `T` / `G` | Diminuir/aumentar intensidade especular |
| `B` / `N` | Diminuir/aumentar brilho (shininess) |
| `A` / `D` | Girar a luz em azimute |
| `W` / `S` | Ajustar a elevação da luz |
| `0` | Restaurar transformação, câmera, projeção, iluminação e objeto inicial |
| `Esc` | Fechar a aplicação |

## Estrutura de diretórios

```text
include/   Interfaces da matemática, câmera, geometrias e renderer
src/       Implementações e ponto de entrada
shaders/   Shaders GLSL 330
tests/     Testes automatizados da matemática 3D e das geometrias
```

## Testes e validação

Os testes matemáticos e geométricos não precisam criar uma janela OpenGL:

```bash
ctest --test-dir build --output-on-failure
```

`matrix4-tests` cobre `Vector3`, operações e composição de `Matrix4`,
transformações Model/normal, câmera e projeções. `geometry-tests` valida as
cinco primitivas procedurais. A execução interativa do renderer requer um
ambiente gráfico com OpenGL 3.3 Core.
