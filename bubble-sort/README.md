
# Bubble Sort em Arquivo Binário

Implementação do algoritmo Bubble Sort utilizando C++ e arquivos binários.

## Conceitos utilizados

- Structs para armazenamento de registros.
- Manipulação de arquivos binários.
- Abertura de arquivos com rb+.
- Leitura de registros utilizando fread.
- Escrita de registros utilizando fwrite.
- Posicionamento com fseek.
- Utilização de ftell.
- Troca de registros diretamente no arquivo.

## Funcionamento

O algoritmo percorre os registros comparando dois produtos vizinhos.

Quando o código do primeiro produto é maior que o código do segundo, os registros são trocados.

Esse processo se repete até que todos os produtos estejam ordenados em ordem crescente.

## Complexidade

- Melhor caso: O(n²).
- Caso médio: O(n²).
- Pior caso: O(n²).

## Linguagem

- C++
