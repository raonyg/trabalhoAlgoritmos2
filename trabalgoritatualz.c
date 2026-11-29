
#include <stdio.h>
#include <stdlib.h>

#define MAX_CLIENTES 100 // DEFINO UMA CONSTANTE DE 100 PARA O MAXIMO DE CLIENTES

typedef struct { // ESTRUTURA QUE GUARDA TODAS AS VARIAVEIS DO CADASTRO DOS CLIENTES
    char nome[100];
    char telefone[20];
    char empresa[100];
    char email[100];
    int dia, mes, ano;
    char endereco[150];
    char cep[15];
} Cliente;

Cliente clientes[MAX_CLIENTES]; // VETOR QUE ARMAZENA 100 ESTRUTURAS DO TIPO CLIENTE
int totalClientes = 0; // INICIALIZA A VARIAVEL QUE GUARDARA QUANTOS CLIENTES ESTAO CADASTRADOS

// Leitura de textos 
void lerTexto(char mensagem[], char destino[], int tamanho) { //FUNCAO RECEBE UM TEXTO DIGITADO PELO USER E ARMAZENA NUMA VARIAVEL
    int i = 0; // PARAMETROS: MENSAGEM TEXTO QUE SERA APRESENTADO NA TELA, DESTINO ARRAY ONDE O TEXTO SERA ARMAZENADO, TAMANHO QUANT MAX DE CARACT PERMIT

    printf("%s", mensagem);
    // USAMOS FGETS POR CONTA DE ELE RECEBER TEXTO COM ESPAÇO
    if (fgets(destino, tamanho, stdin) != NULL) { // fgets = recebe texto digitados pelo user
        while (destino[i] != '\n' && destino[i] != '\0') { // ELE PERCORRE O TEXTO ATE ENCONTRAR UMA QUEBRA DE LINHA '\N' OU FINAL DA STRING '\0'
            i++;
        }

        destino[i] = '\0'; // SUBSTITUI A QUEBRA DE LINHA ENCONTRADA PELO FINAL DA STRING
    }
}

// Compara dois textos
int compararTexto(char texto1[], char texto2[]) { // VERIFICA SE UM EMAIL JA ESTA CADASTRADO E ORGANIZA OS CLIENTES ALFABETICAMENTE
    int i = 0;

    while (texto1[i] != '\0' && texto2[i] != '\0') { // PERCORRE OS 2 NOMES E SE FOREM DIFERENTES RETORNA A DIFERENÇA DELES
        if (texto1[i] != texto2[i])
            return texto1[i] - texto2[i];

        i++;
    }

    return texto1[i] - texto2[i];
}

// Copia um texto
void copiarTexto(char destino[], char origem[], int tamanho) {
    int i = 0;

    while (origem[i] != '\0' && i < tamanho - 1) { // PARAMETRO ORIGEM É ONDE RETIRAMOS O TEXTO
        destino[i] = origem[i];
        i++;
    }

    destino[i] = '\0';
}

// Procura um texto dentro de outro
int procurarTexto(char texto[], char busca[]) { //Procurar um texto dentro de outro, usado na pesquisa por nome parcial
    int i, j;

    for (i = 0; texto[i] != '\0'; i++) {
        for (j = 0; busca[j] != '\0' &&
                    texto[i + j] != '\0'; j++) {

            if (texto[i + j] != busca[j]) // se houver diferença entre os nomes o programa encerra
                break;
        }

        if (busca[j] == '\0') //encontrou o texto
            return 1;
    }

    return 0;
}

// Leitura de numeros
int lerInteiro(char mensagem[]) {
    char entrada[50]; //armazena oque o user digitou
    char *fim; //ponteiro utilizado pelo strtol para indicar onde terminou a conversao
    long numero;

    while (1) {
        printf("%s", mensagem);

        if (fgets(entrada, sizeof(entrada), stdin) == NULL)
            continue;

        numero = strtol(entrada, &fim, 10); // converte texto em numero inteiro longo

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
    for (int i = 0; i < totalClientes; i++) {
        if (compararTexto(clientes[i].email, email) == 0) //compara o email armazenado com o email informado
            return 1; // se encontrar um email igual retorna 1
    }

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
int validarTelefone (char telefone[]){
    int i;

    for(i=0;telefone[i] != '\0'; i++){ // se encontrar uma letra,espaco ou simoblo ele retorna 0
        if(telefone[i] < '0' || telefone[i] > '9'){ //limita o numero do tel em ate 9
            return 0;
        }
    }

    return 1;


}

int validarNome(char nome[]){
    int i;
    for (i = 0;nome[i] != '\0'; i++){

        if(!((nome[i] >= 'A' && nome[i] <= 'Z' ) || 
            (nome[i] >= 'a' && nome[i] <= 'z') ||
            nome[i] == ' ')) {

            return 0;
        }
    }

    return 1;
}
// Cadastro
void inserirCliente() { //cadastrar novos clientes
Cliente novo;
printf("\n--- CADASTRO DE CLIENTE ---\n");

do {
    lerTexto("Nome: ", novo.nome, sizeof(novo.nome));

    if (validarNome(novo.nome) == 0) {
        printf("Digite apenas letras!\n");
    }

} while (validarNome(novo.nome) == 0);


do {
    lerTexto("Telefone: ", novo.telefone, sizeof(novo.telefone));

    if (validarTelefone(novo.telefone) == 0 || novo.telefone[0] == '\0') {
        printf("Digite somente numeros!\n");
    }

} while (validarTelefone(novo.telefone) == 0 || novo.telefone[0] == '\0');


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

    for (int i = 0; i < totalClientes - 1; i++) {
        for (int j = 0; j < totalClientes - 1 - i; j++) {
            if (compararTexto(clientes[j].nome, clientes[j + 1].nome) > 0) {
                temp = clientes[j];
                clientes[j] = clientes[j + 1];
                clientes[j + 1] = temp;
            }
        }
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
int selecionarCliente() { //seleciona um cliente para alteracao ou exclusao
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

    return opcao - 1; // usamos o -1 por conta que na hora de escolher o cliente, por ser um vetor o indice comeca em 0 mas ao escolher digitamos 1 por isso o menos 1.
}

// Alteracao
void alterarCliente() { //modifica os dados de um cliente ja cadastrado
    int i = selecionarCliente(); //A FUNCAO MOSTRA OS CLIENTES CADASTRADOS E GUARDA NA VARIAVEL I 

    if (i == -1) // SIGNIFICA QUE NAO FOI POSSIVEL SELECIONAR UM CLIENTE
        return; //ENCERRA O PROGRAMA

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
        do {
            lerTexto("Novo nome: ", clientes[i].nome,
                 sizeof(clientes[i].nome));

        if (validarNome(clientes[i].nome) == 0) {
            printf("Digite apenas letras!\n");
        }

        } while (validarNome(clientes[i].nome) == 0);

        break;
        case 2:
            do {
            lerTexto("Telefone:", clientes[i].telefone, sizeof(clientes[i].telefone));

            if (validarTelefone(clientes[i].telefone) == 0) {
                printf("Digite somente numeros!");
                }
            } while (validarTelefone(clientes[i].telefone) == 0);
            break;

        case 3:
            lerTexto("Nova empresa: ", clientes[i].empresa, sizeof(clientes[i].empresa));
            break;

        case 4: {
            char email[100];

            lerTexto("Novo email: ", email, sizeof(email));

            int duplicado = 0;

            for (int j = 0; j < totalClientes; j++) {
                if (j != i && compararTexto(clientes[j].email, email) == 0)
                    duplicado = 1;
            }

            if (duplicado)
                printf("Email ja cadastrado!\n");
            else
                copiarTexto(clientes[i].email, email, sizeof(clientes[i].email));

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
void excluirCliente() { // exclui o cliente
    int i = selecionarCliente();

    if (i == -1)
        return;

    for (int j = i; j < totalClientes - 1; j++)
        clientes[j] = clientes[j + 1];

    totalClientes--;

    printf("Cliente excluido com sucesso!\n");
}

// Pesquisa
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
            resultado = compararTexto(clientes[i].nome, busca) == 0;

        else if (tipo == 2)
            resultado = compararTexto(clientes[i].empresa, busca) == 0;

        else if (tipo == 3)
            resultado = procurarTexto(clientes[i].nome, busca);

        if (resultado) {
            exibirCliente(clientes[i]);
            encontrou = 1;
        }
    }

    if (!encontrou)
        printf("Nenhum cliente encontrado!\n");
}

// Pesquisa de aniversarios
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
        mes = lerInteiro("Digite o mes: "); // pesquisa apenas por mes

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

            case 0:
                printf("Encerrando o programa...\n");
                break;

            default:
                printf("Opcao invalida!\n");
        }

    } while (escolha != 0);

    return 0;
}
