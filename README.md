# Technomar Challenge

Este repositório foi criado para resolver o problema proposto no processo seletivo da Technomar.

Desenvolvido por _Laura Kishida_.

A solução se encontra no arquivo `main.cpp`.
Execute utilizando algum compilador de C++.

## Comentários

- A solução desenvolvida passa, no pior caso, duas vezes pelo vetor enemies; Esta solução é portanto, de complexidade O(N), o que é considerada aceitável para vetores grandes.
- A solução desenvolvida também busca alocar menos memória adicional, sendo que só é necessário alocar 4 variáveis `long long`, que são 64 bits. 64x4 = 256 bits de memória adicional necessária para o cálculo.
- Foram desenvolvidos 4 casos de teste a mais, utilizando vetores de tamanhos maiores. Estes testes não só demonstram a corretude da solução aplicada como também atestam a performance adequada (o tempo de execução baixo).
