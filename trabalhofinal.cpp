#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <locale.h>

typedef struct {
    char nome[50];
    int codigo;
    float preco;
} Produto;

void limpaBuffer();
void ler_string(char *str, int tamanho);
int tamanho(FILE *arq);
void cadastrar(FILE *arq);
void consultar(FILE *arq);  // agora por código
void excluir(FILE *arq);    // exclusão por código
void gerar_relatorio(FILE *arq);

void limpaBuffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF) {}
}

void ler_string(char *str, int tamanho) {
    fgets(str, tamanho, stdin);
    str[strcspn(str, "\n")] = '\0';
}

int tamanho(FILE *arq) {
    fseek(arq, 0, SEEK_END);
    long bytes = ftell(arq);
    fseek(arq, 0, SEEK_SET);
    return bytes / sizeof(Produto);
}

void cadastrar(FILE *arq) {
    Produto p;

    printf("\n--- CADASTRAR PRODUTO AGRÍCOLA ---\n");

    printf("Nome do produto: ");
    ler_string(p.nome, 50);

    printf("Código do produto : ");
    scanf("%d", &p.codigo);
    limpaBuffer();

    printf("Preço : ");
    scanf("%f", &p.preco);
    limpaBuffer();

    fseek(arq, 0, SEEK_END);
    fwrite(&p, sizeof(Produto), 1, arq);

    printf("\nProduto cadastrado com sucesso!\n");
}

/*
    CONSULTA POR CÓDIGO
*/
void consultar(FILE *arq) {
    int codigo;
    Produto p;
    int encontrado = 0;

    printf("\n--- CONSULTAR PRODUTO POR CÓDIGO ---\n");
    printf("Informe o código do produto: ");
    scanf("%d", &codigo);
    limpaBuffer();

    int total = tamanho(arq);

    fseek(arq, 0, SEEK_SET);

    for (int i = 0; i < total; i++) {
        fread(&p, sizeof(Produto), 1, arq);

        if (p.codigo == codigo) {
            encontrado = 1;

            printf("\n--- DADOS DO PRODUTO ---\n");
            printf("Nome:  %s\n", p.nome);
            printf("Código: %d\n", p.codigo);
            printf("Preço: %.2f\n", p.preco);

            break;
        }
    }

    if (!encontrado) {
        printf("\nNenhum produto encontrado com esse código!\n");
    }
}

void excluir(FILE *arq) {
    int codigo;
    int total = tamanho(arq);

    printf("\n--- EXCLUIR PRODUTO POR CÓDIGO ---\n");
    printf("Informe o código do produto a excluir: ");
    scanf("%d", &codigo);
    limpaBuffer();

    FILE *temp = fopen("temp.bin", "w+b");
    if (!temp) {
        printf("Erro ao criar arquivo temporário!\n");
        return;
    }

    Produto p;
    int encontrado = 0;

    fseek(arq, 0, SEEK_SET);

    for (int i = 0; i < total; i++) {
        fread(&p, sizeof(Produto), 1, arq);

        if (p.codigo == codigo) {
            encontrado = 1;
            continue;  // não grava o removido
        }

        fwrite(&p, sizeof(Produto), 1, temp);
    }

    fclose(arq);
    fclose(temp);

    remove("produtos.bin");
    rename("temp.bin", "produtos.bin");

    arq = fopen("produtos.bin", "r+b");

    if (encontrado)
        printf("\nProduto removido com sucesso!\n");
    else
        printf("\nNenhum produto com esse código foi encontrado!\n");
}

void gerar_relatorio(FILE *arq) {
    FILE *txt = fopen("relatorio.txt", "w");
    if (!txt) {
        printf("Erro ao criar arquivo de relatório!\n");
        return;
    }

    int total = tamanho(arq);
    Produto p;

    fprintf(txt, "==== RELATÓRIO DE PRODUTOS AGRÍCOLAS ====\n\n");

    fseek(arq, 0, SEEK_SET);

    for (int i = 0; i < total; i++) {
        fread(&p, sizeof(Produto), 1, arq);
        fprintf(txt, "Índice: %d\n", i);
        fprintf(txt, "Nome:   %s\n", p.nome);
        fprintf(txt, "Código: %d\n", p.codigo);
        fprintf(txt, "Preço:  %.2f\n", p.preco);
        fprintf(txt, "-----------------------------------------\n");
    }

    fclose(txt);

    printf("\nRelatório gerado em 'relatorio.txt'!\n");
}

int main() {
    setlocale(LC_ALL, "Portuguese");

    FILE *arq = fopen("produtos.bin", "r+b");
    if (arq == NULL) {
        arq = fopen("produtos.bin", "w+b");
        if (arq == NULL) {
            printf("Erro ao abrir o arquivo!\n");
            return 1;
        }
    }

    int opcao;

    do {
        printf("\n====== SISTEMA AGRÍCOLA ======\n");
        printf("1 - Cadastrar produto\n");
        printf("2 - Consultar produto\n");
        printf("3 - Mostrar quantidade de produtos\n");
        printf("4 - Excluir produto por código\n");
        printf("5 - Gerar relatório .txt\n");
        printf("0 - Sair\n");
        printf("Escolha: ");
        scanf("%d", &opcao);
        limpaBuffer();

        switch (opcao) {
            case 1:
                cadastrar(arq);
                break;

            case 2:
                consultar(arq);
                break;

            case 3:
                printf("\nTotal de produtos cadastrados: %d\n", tamanho(arq));
                break;

            case 4:
                excluir(arq);
                break;

            case 5:
                gerar_relatorio(arq);
                break;

            case 0:
                printf("\nEncerrando...\n");
                break;

            default:
                printf("\nOpção inválida!\n");
        }

    } while (opcao != 0);

    fclose(arq);
    return 0;
}

