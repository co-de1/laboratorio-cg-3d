# Apresentação — Laboratório de Computação Gráfica 3D

## Roteiro sugerido

1. **Objetivo:** demonstrar transformações geométricas e renderização 3D.
2. **Matemática:** apresentar `Vector3`, matrizes homogêneas 4×4 e a composição
   `T * Rz * Ry * Rx * S`.
3. **Câmera:** comparar projeção perspectiva e ortográfica e demonstrar órbita
   e zoom.
4. **Pipeline:** acompanhar vértices e índices por VAO/VBO/EBO, vertex shader,
   rasterização e fragment shader.
5. **Geometrias:** alternar entre cubo, esfera, cilindro, cone e plano.
6. **Iluminação:** explicar os termos ambiente, difuso e especular do modelo
   Phong e ajustar a luz em tempo real.
7. **Interação:** demonstrar transformações nos três eixos, Undo e Reset.
8. **Validação:** executar os testes 3D de matemática e geometria e apresentar
   os resultados reais de CMake, compilação e CTest.

## Comandos de demonstração

```bash
cmake -S . -B build
cmake --build build --parallel
./build/laboratorio-cg-3d
ctest --test-dir build --output-on-failure
```
