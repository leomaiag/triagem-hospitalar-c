# Sistema de Triagem Hospitalar em C

Algoritmo de gerenciamento de fila de pacientes baseado no Protocolo de Manchester, desenvolvido como Exercício Programa (EP).

## Funcionalidades
- Leitura de dados de pacientes via arquivo externo.
- Alocação dinâmica de memória (`realloc`) para gerenciamento eficiente de structs.
- Ordenação complexa (`qsort`) baseada em prioridade de cor, tempo limite de espera e status preferencial legal.

## Exemplos de Execução

### Exemplo 1
**Entrada (`pacientes.csv`):**
```csv
Verde,N/A,100
Azul,PCD,20
Amarelo,Idoso,40
Azul,N/A,200
Verde,Gravida,100
Amarelo,N/A,50

Saída:
Amarelo,Idoso,40
Amarelo,N/A,50
Verde,Gravida,100
Verde,N/A,100
Azul,PCD,20
Azul,N/A,200
```

### Exemplo 2
**Entrada:**
```csv
Laranja,PCD,5
Vermelho,Idoso,2
Laranja,N/A,20
Laranja,Gravida,15
Vermelho,N/A,3

Saída:
Vermelho,N/A,20
Vermelho,Gravida,15
Vermelho,N/A,3
Vermelho,Idoso,2
Laranja,PCD,5
```
