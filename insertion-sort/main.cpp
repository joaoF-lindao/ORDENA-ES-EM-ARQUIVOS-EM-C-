#include <stdio.h>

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

void insertionSort()
{
    FILE *ptr = fopen("produtos.dat", "rb+");
    TPproduto atual, anterior;

    long TL;
    int i, j;

    fseek(ptr, 0, SEEK_END);
    TL = ftell(ptr) / sizeof(TPproduto);

    for(i = 1; i < TL; i++)
    {
        fseek(ptr, i * sizeof(TPproduto), SEEK_SET);
        fread(&atual, sizeof(TPproduto), 1, ptr);

        j = i - 1;

        while(j >= 0)
        {
            fseek(ptr, j * sizeof(TPproduto), SEEK_SET);
            fread(&anterior, sizeof(TPproduto), 1, ptr);

            if(anterior.codProd > atual.codProd)
            {
                fseek(ptr, (j + 1) * sizeof(TPproduto), SEEK_SET);
                fwrite(&anterior, sizeof(TPproduto), 1, ptr);

                j--;
            }
            else
                break;
        }

        fseek(ptr, (j + 1) * sizeof(TPproduto), SEEK_SET);
        fwrite(&atual, sizeof(TPproduto), 1, ptr);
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

    insertionSort();

    printf("\nDEPOIS DA ORDENACAO:");
    exibirArquivo();

    return 0;
}
