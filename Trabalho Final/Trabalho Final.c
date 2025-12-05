#include <stdio.h>
#include <string.h>

struct Conta {
    int numero;
    char titular[50];
    float saldo;
};

#define ARQUIVO "contas.dat"
#define SENHA_ADMIN "alex"


int contarContas() {
    FILE *f = fopen(ARQUIVO, "rb");
    if (f == NULL) {
        return 0;
    }

    int count = 0;
    struct Conta c;
    while (fread(&c, sizeof(struct Conta), 1, f) == 1) {
        count++;
    }

    fclose(f);
    return count;
}


int buscarConta(int numero, struct Conta *encontrada) {
    FILE *f = fopen(ARQUIVO, "rb");
    if (f == NULL) return 0;

    struct Conta c;
    while (fread(&c, sizeof(struct Conta), 1, f) == 1) {
        if (c.numero == numero) {
            *encontrada = c;
            fclose(f);
            return 1;
        }
    }

    fclose(f);
    return 0;
}


void atualizarConta(struct Conta c) {
    FILE *f = fopen(ARQUIVO, "rb+");
    if (f == NULL) return;

    struct Conta temp;
    while (fread(&temp, sizeof(struct Conta), 1, f) == 1) {
        if (temp.numero == c.numero) {
            fseek(f, - (long) sizeof(struct Conta), SEEK_CUR);
            fwrite(&c, sizeof(struct Conta), 1, f);
            break;
        }
    }

    fclose(f);
}


void criarConta() {
    struct Conta nova;
    int ch;

    printf("\nNome do titular: ");

    
    ch = getchar();
    if (ch != '\n' && ch != EOF) {
        
        while (ch != '\n' && ch != EOF) ch = getchar();
    }

    
    if (fgets(nova.titular, sizeof(nova.titular), stdin) != NULL) {
        nova.titular[strcspn(nova.titular, "\n")] = '\0';
    } else {
        
        strcpy(nova.titular, "");
    }

    nova.numero = contarContas() + 1;
    nova.saldo = 0.0f;

    FILE *f = fopen(ARQUIVO, "ab");
    if (f == NULL) {
        printf("\nErro ao abrir arquivo para salvar a conta!\n");
        return;
    }
    fwrite(&nova, sizeof(struct Conta), 1, f);
    fclose(f);

    printf("\nConta criada com sucesso!\n");
    printf("Numero: %d\n", nova.numero);
}


void extrato() {
    int num;
    printf("\nDigite o número da conta: ");
    if (scanf("%d", &num) != 1) {
        printf("Entrada inválida.\n");
        /* limpa buffer */
        while (getchar() != '\n');
        return;
    }

    struct Conta c;
    if (buscarConta(num, &c)) {
        printf("\nTitular: %s\n", c.titular);
        printf("Conta: %d\n", c.numero);
        printf("Saldo: R$ %.2f\n", c.saldo);
    } else {
        printf("\nConta não encontrada!\n");
    }
}


void deposito() {
    int num;
    float valor;

    printf("\nNúmero da conta: ");
    if (scanf("%d", &num) != 1) {
        printf("Entrada inválida.\n");
        while (getchar() != '\n');
        return;
    }
    printf("Valor do depósito: ");
    if (scanf("%f", &valor) != 1) {
        printf("Valor inválido.\n");
        while (getchar() != '\n');
        return;
    }

    struct Conta c;
    if (buscarConta(num, &c)) {
        c.saldo += valor;
        atualizarConta(c);
        printf("\nDepósito realizado!\n");
    } else {
        printf("\nConta não encontrada!\n");
    }
}


void saque() {
    int num;
    float valor;

    printf("\nNúmero da conta: ");
    if (scanf("%d", &num) != 1) {
        printf("Entrada inválida.\n");
        while (getchar() != '\n');
        return;
    }
    printf("Valor do saque: ");
    if (scanf("%f", &valor) != 1) {
        printf("Valor inválido.\n");
        while (getchar() != '\n');
        return;
    }

    struct Conta c;
    if (buscarConta(num, &c)) {
        if (c.saldo >= valor) {
            c.saldo -= valor;
            atualizarConta(c);
            printf("\nSaque realizado!\n");
        } else {
            printf("\nSaldo insuficiente!\n");
        }
    } else {
        printf("\nConta não encontrada!\n");
    }
}


void transferencia() {
    int origem, destino;
    float valor;

    printf("\nConta de origem: ");
    if (scanf("%d", &origem) != 1) {
        printf("Entrada inválida.\n");
        while (getchar() != '\n');
        return;
    }
    printf("Conta de destino: ");
    if (scanf("%d", &destino) != 1) {
        printf("Entrada inválida.\n");
        while (getchar() != '\n');
        return;
    }
    printf("Valor da transferência: ");
    if (scanf("%f", &valor) != 1) {
        printf("Valor inválido.\n");
        while (getchar() != '\n');
        return;
    }

    struct Conta cOrigem, cDestino;

    if (!buscarConta(origem, &cOrigem)) {
        printf("\nConta de origem não encontrada!\n");
        return;
    }

    if (!buscarConta(destino, &cDestino)) {
        printf("\nConta de destino não encontrada!\n");
        return;
    }

    if (cOrigem.saldo < valor) {
        printf("\nSaldo insuficiente!\n");
        return;
    }

    cOrigem.saldo -= valor;
    cDestino.saldo += valor;

    atualizarConta(cOrigem);
    atualizarConta(cDestino);

    printf("\nTransferência realizada!\n");
}


void listarContas() {
    char senha[20];
    printf("\nDigite a senha de administrador: ");
    if (scanf("%19s", senha) != 1) {
        printf("Erro na leitura da senha.\n");
        while (getchar() != '\n');
        return;
    }

    if (strcmp(senha, SENHA_ADMIN) != 0) {
        printf("\nSenha incorreta!\n");
        return;
    }

    FILE *f = fopen(ARQUIVO, "rb");
    if (f == NULL) {
        printf("\nNenhuma conta cadastrada.\n");
        return;
    }

    struct Conta c;
    printf("\n--- LISTA DE CONTAS ---\n");
    while (fread(&c, sizeof(struct Conta), 1, f) == 1) {
        printf("\nConta %d\nTitular: %s\nSaldo: R$ %.2f\n",
               c.numero, c.titular, c.saldo);
    }

    fclose(f);
}


int main() {
    int opcao;

    do {
        printf("\n--- BANCO ---\n");
        printf("1. Criar conta\n");
        printf("2. Extrato\n");
        printf("3. Depósito\n");
        printf("4. Saque\n");
        printf("5. Transferência\n");
        printf("6. Listar todas as contas\n");
        printf("7. Sair\n");
        printf("Escolha: ");

        if (scanf("%d", &opcao) != 1) {
            printf("Entrada inválida. Digite um número entre 1 e 7.\n");
            while (getchar() != '\n'); 
            continue;
        }

        switch (opcao) {
            case 1:
                criarConta();
                break;
            case 2:
                extrato();
                break;
            case 3:
                deposito();
                break;
            case 4:
                saque();
                break;
            case 5:
                transferencia();
                break;
            case 6:
                listarContas();
                break;
            case 7:
                printf("\nSaindo...\n");
                break;
            default:
                printf("\nOpcao invalida!\n");
        }

    } while (opcao != 7);

    return 0;
}