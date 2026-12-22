
#include <stdio.h>
#include <string.h>

struct TPproduto
{
    int codProd, estoque;
    float preco;
    char descri[30];
};

void criarArquivo()
{
    FILE *ptr = fopen("produtos.dat", "wb");
    TPproduto prod;

    for(int i = 1; i <= 10; i++)
    {
        prod.codProd = (11 - i) * 10;
        prod.estoque = i * 5;
        prod.preco = i * 10.0;

        sprintf(prod.descri, "Produto %d", i);

        fwrite(&prod, sizeof(TPproduto), 1, ptr);
    }

    fclose(ptr);
}

void bubbleSort()
{
    FILE *ptr = fopen("produtos.dat", "rb+");
    TPproduto prod1, prod2, aux;

    long TL;
    int i, j;

    fseek(ptr, 0, SEEK_END);
    TL = ftell(ptr) / sizeof(TPproduto);

    for(i = 0; i < TL - 1; i++)
    {
        for(j = 0; j < TL - i - 1; j++)
        {
            fseek(ptr, j * sizeof(TPproduto), SEEK_SET);
            fread(&prod1, sizeof(TPproduto), 1, ptr);

            fread(&prod2, sizeof(TPproduto), 1, ptr);

            if(prod1.codProd > prod2.codProd)
            {
                aux = prod1;
                prod1 = prod2;
                prod2 = aux;

                fseek(ptr, j * sizeof(TPproduto), SEEK_SET);
                fwrite(&prod1, sizeof(TPproduto), 1, ptr);

                fwrite(&prod2, sizeof(TPproduto), 1, ptr);
            }
        }
    }

    fclose(ptr);
}

void exibirArquivo()
{
    FILE *ptr = fopen("produtos.dat", "rb");
    TPproduto prod;

    printf("\nPRODUTOS:\n");

    while(fread(&prod, sizeof(TPproduto), 1, ptr) == 1)
    {
        printf("\nCodigo: %d", prod.codProd);
        printf("\nDescricao: %s", prod.descri);
        printf("\nEstoque: %d", prod.estoque);
        printf("\nPreco: %.2f\n", prod.preco);
    }

    fclose(ptr);
}

int main()
{
    criarArquivo();

    printf("ANTES DA ORDENACAO:");
    exibirArquivo();

    bubbleSort();

    printf("\nDEPOIS DA ORDENACAO:");
    exibirArquivo();

    return 0;
}
