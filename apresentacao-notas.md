# Apresentação — 2D Transform Lab

## Tempo previsto: 9 minutos

### Slide 1 — 2D Transform Lab (30 s)
Apresente o projeto, a disciplina ou contexto acadêmico e a tecnologia utilizada.

### Slide 2 — Problema e objetivo (45 s)
Explique que o objetivo é visualizar como matrizes 3×3 transformam pontos 2D.
Mostre a diferença entre as coordenadas cartesianas e os pixels da tela.

### Slide 3 — Modelo matemático (1 min)
Apresente P = [x,y,1]ᵀ e P' = M × P.
Mostre que a coordenada homogênea permite representar translação por multiplicação.

### Slide 4 — Transformações implementadas (1 min)
Liste as seis operações. Destaque que todas são construídas manualmente em Matrix3
por métodos estáticos e que os graus da interface são convertidos para radianos.

### Slide 5 — Composição (1 min)
Explique a ordem com um exemplo: em T × R × P, R é aplicada primeiro.
Mostre que o projeto usa result = next × result e que os vértices são recalculados
sempre a partir dos valores originais.

### Slide 6 — Arquitetura (1 min)
Descreva a separação entre Matrix3, TransformState, CoordinateSystem e main.cpp.
Enfatize que não é usado sf::Transform nem APIs semelhantes para a matemática.

### Slide 7 — Interface e fluxo (1 min)
Demonstre:
1. selecionar transformação;
2. ajustar parâmetros;
3. aplicar;
4. observar matriz e vértices;
5. testar Undo ou Reset.

### Slide 8 — Estado, Undo e Reset (1 min)
Explique que os parâmetros atuais representam a próxima operação.
Undo remove o último item do histórico e recompõe desde a identidade.
Reset limpa o histórico e restaura todos os parâmetros e vértices.

### Slide 9 — Testes automatizados (1 min)
Apresente os testes independentes de SFML.
Mencione identidade, transformações obrigatórias, composição, Undo e reset.
Explique que a tolerância numérica é usada para ponto flutuante.

### Slide 10 — Validação e conclusão (1 min)
Mostre os resultados reais da build e do CTest.
Informe que a interface não teve avaliação visual automatizada nesta validação.
Conclua: o projeto demonstra vetores-coluna, composição manual e atualização
consistente dos vértices.

## Comandos para demonstração
```bash
cmake -S . -B build
cmake --build build -j2
./build/2d-transform-lab
ctest --test-dir build --output-on-failure
```
