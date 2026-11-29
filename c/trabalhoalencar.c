
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CLIENTES 100

typedef struct {
    char nome[100];
    char telefone[20];
    char empresa[100];
    char email[100];
    int dia, mes, ano;
    char endereco[150];
    char cep[15];
} Cliente;

Cliente clientes[MAX_CLIENTES]; //Aqui ele chama a estrutura Cliente, e cria a variavel clientes com a constante de 100 clientes
int totalClientes = 0;

// Leitura de textos
void lerTexto(char mensagem[], char destino[], int tamanho) { //destino vai armazenar oque vai ser digitado
    printf("%s", mensagem); // tamanho determina a quantidade maxima de caracteres onde sera armazenado o texto

    if (fgets(destino, tamanho, stdin) != NULL) // fgets serve para ler uma string digitada pelo user
        destino[strcspn(destino, "\n")] = '\0'; //stdin indica que a entrada sera feita pelo teclado
}//strcspn 

// Leitura de numeros
int lerInteiro(char mensagem[]) {
    char entrada[50];
    char *fim;
    long numero;

    while (1) {
        printf("%s", mensagem);

        if (fgets(entrada, sizeof(entrada), stdin) == NULL)
            continue;

        numero = strtol(entrada, &fim, 10);

        while (*fim == ' ' || *fim == '\t')
            fim++;

        if (fim == entrada || (*fim != '\n' && *fim != '\0')) {
            printf("Digite um numero valido!\n");
            continue;
        }

        if (numero < -2147483648L || numero > 2147483647L) {
            printf("Numero fora do limite!\n");
            continue;
        }

        return (int) numero;
    }
}

// Verifica email duplicado
int emailExiste(char email[]) {
    for (int i = 0; i < totalClientes; i++)
        if (strcmp(clientes[i].email, email) == 0)
            return 1;

    return 0;
}

// Exibe dados do cliente
void exibirCliente(Cliente c) {
    printf("\nNome: %s\n", c.nome);
    printf("Telefone: %s\n", c.telefone);
    printf("Empresa: %s\n", c.empresa);
    printf("Email: %s\n", c.email);
    printf("Aniversario: %02d/%02d/%04d\n", c.dia, c.mes, c.ano);
    printf("Endereco: %s\n", c.endereco);
    printf("CEP: %s\n", c.cep);
}

// Cadastro
void inserirCliente() {
    Cliente novo;

    if (totalClientes >= MAX_CLIENTES) {
        printf("Limite de clientes atingido!\n");
        return;
    }

    printf("\n--- CADASTRO DE CLIENTE ---\n");

    lerTexto("Nome: ", novo.nome, sizeof(novo.nome));
    lerTexto("Telefone: ", novo.telefone, sizeof(novo.telefone));
    lerTexto("Empresa: ", novo.empresa, sizeof(novo.empresa));
    lerTexto("Email: ", novo.email, sizeof(novo.email));

    if (emailExiste(novo.email)) {
        printf("Email ja cadastrado!\n");
        return;
    }

    novo.dia = lerInteiro("Dia do aniversario: ");
    novo.mes = lerInteiro("Mes do aniversario: ");
    novo.ano = lerInteiro("Ano do aniversario: ");

    lerTexto("Endereco: ", novo.endereco, sizeof(novo.endereco));
    lerTexto("CEP: ", novo.cep, sizeof(novo.cep));

    clientes[totalClientes++] = novo;

    printf("Cliente cadastrado com sucesso!\n");
}

// Ordenacao alfabetica
void ordenarClientes() {
    Cliente temp;

    for (int i = 0; i < totalClientes - 1; i++)
        for (int j = 0; j < totalClientes - 1 - i; j++)
            if (strcmp(clientes[j].nome, clientes[j + 1].nome) > 0) {
                temp = clientes[j];
                clientes[j] = clientes[j + 1];
                clientes[j + 1] = temp;
            }
}

// Listagem
void listarClientes() {
    if (totalClientes == 0) {
        printf("Nenhum cliente cadastrado!\n");
        return;
    }

    ordenarClientes();

    printf("\n--- LISTA DE CLIENTES ---\n");

    for (int i = 0; i < totalClientes; i++) {
        printf("\nCliente %d\n", i + 1);
        exibirCliente(clientes[i]);
    }
}

// Localiza cliente pela posicao
int selecionarCliente() {
    if (totalClientes == 0) {
        printf("Nenhum cliente cadastrado!\n");
        return -1;
    }

    listarClientes();

    int opcao = lerInteiro("\nDigite o numero do cliente: ");

    if (opcao < 1 || opcao > totalClientes) {
        printf("Cliente inexistente!\n");
        return -1;
    }

    return opcao - 1;
}

// Alteracao
void alterarCliente() {
    int i = selecionarCliente();

    if (i == -1)
        return;

    printf("\n--- ALTERAR DADOS ---\n");
    printf("1 - Nome\n");
    printf("2 - Telefone\n");
    printf("3 - Empresa\n");
    printf("4 - Email\n");
    printf("5 - Dia do aniversario\n");
    printf("6 - Mes do aniversario\n");
    printf("7 - Ano do aniversario\n");
    printf("8 - Endereco\n");
    printf("9 - CEP\n");

    int opcao = lerInteiro("Escolha o campo: ");

    switch (opcao) {
        case 1:
            lerTexto("Novo nome: ", clientes[i].nome, sizeof(clientes[i].nome));
            break;

        case 2:
            lerTexto("Novo telefone: ", clientes[i].telefone, sizeof(clientes[i].telefone));
            break;

        case 3:
            lerTexto("Nova empresa: ", clientes[i].empresa, sizeof(clientes[i].empresa));
            break;

        case 4: {
            char email[100];
            lerTexto("Novo email: ", email, sizeof(email));

            int duplicado = 0;

            for (int j = 0; j < totalClientes; j++)
                if (j != i && strcmp(clientes[j].email, email) == 0)
                    duplicado = 1;

            if (duplicado)
                printf("Email ja cadastrado!\n");
            else
                strcpy(clientes[i].email, email);

            break;
        }

        case 5:
            clientes[i].dia = lerInteiro("Novo dia: ");
            break;

        case 6:
            clientes[i].mes = lerInteiro("Novo mes: ");
            break;

        case 7:
            clientes[i].ano = lerInteiro("Novo ano: ");
            break;

        case 8:
            lerTexto("Novo endereco: ", clientes[i].endereco, sizeof(clientes[i].endereco));
            break;

        case 9:
            lerTexto("Novo CEP: ", clientes[i].cep, sizeof(clientes[i].cep));
            break;

        default:
            printf("Opcao invalida!\n");
            return;
    }

    printf("Dados alterados com sucesso!\n");
}

// Exclusao
void excluirCliente() {
    int i = selecionarCliente();

    if (i == -1)
        return;

    for (int j = i; j < totalClientes - 1; j++)
        clientes[j] = clientes[j + 1];

    totalClientes--;

    printf("Cliente excluido com sucesso!\n");
}

// Pesquisa unificada
// Tipo 1: nome
// Tipo 2: empresa
// Tipo 3: nome parcial
void pesquisar(int tipo) {
    char busca[100];
    int encontrou = 0;

    lerTexto("Digite sua pesquisa: ", busca, sizeof(busca));

    for (int i = 0; i < totalClientes; i++) {
        int resultado = 0;

        if (tipo == 1)
            resultado = strcmp(clientes[i].nome, busca) == 0;

        else if (tipo == 2)
            resultado = strcmp(clientes[i].empresa, busca) == 0;

        else if (tipo == 3)
            resultado = strstr(clientes[i].nome, busca) != NULL;

        if (resultado) {
            exibirCliente(clientes[i]);
            encontrou = 1;
        }
    }

    if (!encontrou)
        printf("Nenhum cliente encontrado!\n");
}

// Pesquisa unificada de aniversarios
// Tipo 1: data completa
// Tipo 2: mes
void pesquisarAniversario(int tipo) {
    int dia = 0, mes, ano = 0;
    int encontrou = 0;

    if (tipo == 1) {
        dia = lerInteiro("Dia: ");
        mes = lerInteiro("Mes: ");
        ano = lerInteiro("Ano: ");
    } else {
        mes = lerInteiro("Digite o mes: ");

        if (mes < 1 || mes > 12) {
            printf("Mes invalido!\n");
            return;
        }
    }

    for (int i = 0; i < totalClientes; i++) {
        if (clientes[i].mes == mes &&
            (tipo == 2 ||
            (clientes[i].dia == dia && clientes[i].ano == ano))) {

            exibirCliente(clientes[i]);
            encontrou = 1;
        }
    }

    if (!encontrou)
        printf("Nenhum aniversariante encontrado!\n");
}

// Relatorio
void gerarRelatorio() {
    printf("\n--- RELATORIO GERAL ---\n");
    printf("Total de clientes: %d\n", totalClientes);

    for (int i = 0; i < totalClientes; i++) {
        int jaContada = 0;
        int quantidade = 0;

        for (int j = 0; j < i; j++)
            if (strcmp(clientes[i].empresa, clientes[j].empresa) == 0)
                jaContada = 1;

        if (!jaContada) {
            for (int j = 0; j < totalClientes; j++)
                if (strcmp(clientes[i].empresa, clientes[j].empresa) == 0)
                    quantidade++;

            printf("Empresa: %s - Clientes: %d\n",
                   clientes[i].empresa, quantidade);
        }
    }
}

// Menu principal
int main() {
    int escolha;

    do {
        printf("\n=================================\n");
        printf("       MERCADO MARAVILHA\n");
        printf("=================================\n");

        printf("1 - Inserir cliente\n");
        printf("2 - Alterar dados\n");
        printf("3 - Excluir cliente\n");
        printf("4 - Listar clientes por ordem alfabetica\n");
        printf("5 - Pesquisar por empresa\n");
        printf("6 - Pesquisar por nome\n");
        printf("7 - Pesquisar aniversario por data\n");
        printf("8 - Exibir aniversariantes do mes\n");
        printf("9 - Pesquisar por nome parcial\n");
        printf("10 - Gerar relatorio\n");
        printf("0 - Encerrar programa\n");

        escolha = lerInteiro("Escolha uma opcao: ");

        switch (escolha) {
            case 1:
                inserirCliente();
                break;

            case 2:
                alterarCliente();
                break;

            case 3:
                excluirCliente();
                break;

            case 4:
                listarClientes();
                break;

            case 5:
                pesquisar(2);
                break;

            case 6:
                pesquisar(1);
                break;

            case 7:
                pesquisarAniversario(1);
                break;

            case 8:
                pesquisarAniversario(2);
                break;

            case 9:
                pesquisar(3);
                break;

            case 10:
                gerarRelatorio();
                break;

            case 0:
                printf("Encerrando o programa...\n");
                break;

            default:
                printf("Opcao invalida!\n");
        }

    } while (escolha != 0);

    return 0;
}
