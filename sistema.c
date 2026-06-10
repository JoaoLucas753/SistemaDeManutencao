#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define ARQUIVO "contas.dat"

typedef struct {
    int numeroConta;
    char nome[50];
    float saldo;
    int ativo; // 1 = ativo, 0 = removido
} Cliente;

void cadastrarCliente() {
    FILE *fp = fopen(ARQUIVO, "rb+");

    if (fp == NULL) {
        fp = fopen(ARQUIVO, "wb+");
        if (fp == NULL) {
            printf("Erro ao abrir arquivo!\n");
            return;
        }
    }

    Cliente c;
    int pos;

    printf("Posicao do registro: ");
    scanf("%d", &pos);

    printf("Numero da conta: ");
    scanf("%d", &c.numeroConta);

    getchar();
    printf("Nome: ");
    fgets(c.nome, sizeof(c.nome), stdin);
    c.nome[strcspn(c.nome, "\n")] = '\0';

    printf("Saldo: ");
    scanf("%f", &c.saldo);

    c.ativo = 1;

    fseek(fp, pos * sizeof(Cliente), SEEK_SET);
    fwrite(&c, sizeof(Cliente), 1, fp);

    fclose(fp);

    printf("Cliente cadastrado com sucesso!\n");
}

void consultarCliente() {
    FILE *fp = fopen(ARQUIVO, "rb");

    if (fp == NULL) {
        printf("Arquivo inexistente!\n");
        return;
    }

    Cliente c;
    int conta, encontrado = 0;

    printf("Numero da conta: ");
    scanf("%d", &conta);

    while (fread(&c, sizeof(Cliente), 1, fp)) {
        if (c.ativo && c.numeroConta == conta) {
            printf("\nConta: %d\n", c.numeroConta);
            printf("Nome : %s\n", c.nome);
            printf("Saldo: %.2f\n", c.saldo);
            encontrado = 1;
            break;
        }
    }

    if (!encontrado)
        printf("Cliente nao encontrado!\n");

    fclose(fp);
}

void atualizarSaldo() {
    FILE *fp = fopen(ARQUIVO, "rb+");

    if (fp == NULL) {
        printf("Arquivo inexistente!\n");
        return;
    }

    Cliente c;
    int conta;
    float novoSaldo;

    printf("Numero da conta: ");
    scanf("%d", &conta);

    while (fread(&c, sizeof(Cliente), 1, fp)) {
        if (c.ativo && c.numeroConta == conta) {

            printf("Novo saldo: ");
            scanf("%f", &novoSaldo);

            c.saldo = novoSaldo;

            fseek(fp, -sizeof(Cliente), SEEK_CUR);
            fwrite(&c, sizeof(Cliente), 1, fp);

            printf("Saldo atualizado!\n");

            fclose(fp);
            return;
        }
    }

    printf("Conta nao encontrada!\n");
    fclose(fp);
}

void encerrarConta() {
    FILE *fp = fopen(ARQUIVO, "rb+");

    if (fp == NULL) {
        printf("Arquivo inexistente!\n");
        return;
    }

    Cliente c;
    int conta;

    printf("Numero da conta: ");
    scanf("%d", &conta);

    while (fread(&c, sizeof(Cliente), 1, fp)) {
        if (c.ativo && c.numeroConta == conta) {

            c.ativo = 0;

            fseek(fp, -sizeof(Cliente), SEEK_CUR);
            fwrite(&c, sizeof(Cliente), 1, fp);

            printf("Conta encerrada!\n");

            fclose(fp);
            return;
        }
    }

    printf("Conta nao encontrada!\n");
    fclose(fp);
}

void listarClientes(FILE *fp) {
    Cliente c;

    printf("\n===== CLIENTES =====\n");

    while (fread(&c, sizeof(Cliente), 1, fp)) {
        if (c.ativo) {
            printf("Conta: %d\n", c.numeroConta);
            printf("Nome : %s\n", c.nome);
            printf("Saldo: %.2f\n", c.saldo);
            printf("---------------------\n");
        }
    }
}

void listarComRewind() {
    FILE *fp = fopen(ARQUIVO, "rb");

    if (fp == NULL) {
        printf("Arquivo inexistente!\n");
        return;
    }

    printf("\nPrimeira listagem:\n");
    listarClientes(fp);

    printf("\nPressione ENTER para repetir a listagem...");
    getchar();
    getchar();

    rewind(fp);

    printf("\nSegunda listagem (apos rewind):\n");
    listarClientes(fp);

    fclose(fp);
}

int main() {
    int opcao;

    do {
        printf("\n===== MENU =====\n");
        printf("1. Cadastrar cliente\n");
        printf("2. Consultar cliente\n");
        printf("3. Atualizar saldo\n");
        printf("4. Encerrar conta\n");
        printf("5. Listar clientes\n");
        printf("6. Repetir listagem\n");
        printf("7. Encerrar\n");
        printf("Opcao: ");
        scanf("%d", &opcao);

        switch (opcao) {
            case 1:
                cadastrarCliente();
                break;

            case 2:
                consultarCliente();
                break;

            case 3:
                atualizarSaldo();
                break;

            case 4:
                encerrarConta();
                break;

            case 5: {
                FILE *fp = fopen(ARQUIVO, "rb");

                if (fp == NULL) {
                    printf("Arquivo inexistente!\n");
                } else {
                    listarClientes(fp);
                    fclose(fp);
                }
                break;
            }

            case 6:
                listarComRewind();
                break;

            case 7:
                printf("Programa encerrado.\n");
                break;

            default:
                printf("Opcao invalida!\n");
        }

    } while (opcao != 7);

    return 0;
}