
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <errno.h>
#include <math.h>

#define ANO_ATUAL 2026

int ler_linha(const char *mensagem, char *texto, size_t tamanho) {
    int c;
    size_t comprimento;

    printf("%s", mensagem);

    if (fgets(texto, (int)tamanho, stdin) == NULL)
        return 0;

    comprimento = strlen(texto);

    if (comprimento > 0 && texto[comprimento - 1] == '\n') {
        texto[comprimento - 1] = '\0';
    } else {
        while ((c = getchar()) != '\n' && c != EOF) { }
    }

    return 1;
}

int texto_vazio(const char *texto) {
    while (*texto != '\0') {
        if (!isspace((unsigned char)*texto))
            return 0;
        texto++;
    }

    return 1;
}

int ler_inteiro(const char *mensagem, int *valor) {
    char linha[100], *fim;
    long numero;

    if (!ler_linha(mensagem, linha, sizeof(linha)))
        return 0;

    errno = 0;
    numero = strtol(linha, &fim, 10);

    while (isspace((unsigned char)*fim))
        fim++;

    if (linha == fim || *fim != '\0' || errno == ERANGE ||
        numero < -2147483647L - 1L || numero > 2147483647L)
        return 0;

    *valor = (int)numero;
    return 1;
}

int ler_preco(float *valor) {
    char linha[100], *fim, *p;
    float numero;

    if (!ler_linha("Quanto voce pretende investir? (ex.: 25000 ou 25000,50)\nR$ ",
                   linha, sizeof(linha)))
        return 0;

    for (p = linha; *p != '\0'; p++) {
        if (*p == ',')
            *p = '.';
    }

    errno = 0;
    numero = strtof(linha, &fim);

    while (isspace((unsigned char)*fim))
        fim++;

    if (linha == fim || *fim != '\0' || errno == ERANGE ||
        !isfinite(numero) || numero < 0.0f)
        return 0;

    *valor = numero;
    return 1;
}

int ler_opcao(char *opcao) {
    char linha[100];
    size_t i = 0;

    if (!ler_linha("Escolha uma opcao para saber mais: ",
                   linha, sizeof(linha)))
        return 0;

    while (isspace((unsigned char)linha[i]))
        i++;

    if (linha[i] == '\0')
        return 0;

    *opcao = (char)toupper((unsigned char)linha[i]);
    i++;

    while (isspace((unsigned char)linha[i]))
        i++;

    return linha[i] == '\0';
}

int main(void) {

    char nome_cliente[50], cpf[20], telefone[20], email[60];
    char opcao;
    int nascimento;
    float preco;

    printf("Ola! Seja bem-vindo(a) ao nosso sistema de compra de carros.\n\n");

    if (!ler_linha("Qual seu nome?\n", nome_cliente, sizeof(nome_cliente)) ||
        texto_vazio(nome_cliente)) {
        printf("Nome invalido.\n");
        return 1;
    }

    if (!ler_inteiro("Qual seu ano de nascimento?\n", &nascimento) ||
        nascimento < 1900 || nascimento > ANO_ATUAL) {
        printf("Ano de nascimento invalido.\n");
        return 1;
    }

    if (!ler_linha("Qual seu CPF?\n", cpf, sizeof(cpf)) ||
        texto_vazio(cpf)) {
        printf("CPF invalido.\n");
        return 1;
    }

    if (!ler_linha("Numero para contato:\n", telefone, sizeof(telefone)) ||
        texto_vazio(telefone)) {
        printf("Telefone invalido.\n");
        return 1;
    }

    if (!ler_linha("Qual seu email?\n", email, sizeof(email)) ||
        texto_vazio(email)) {
        printf("Email invalido.\n");
        return 1;
    }

    printf("\nPerfeito, %s! Queremos encontrar um carro ideal para voce.\n",
           nome_cliente);

    if (!ler_preco(&preco)) {
        printf("Valor invalido. Digite um numero positivo, usando ponto ou virgula nos centavos.\n");
        return 1;
    }

    if (preco < 12000.0f) {

        printf("\nInfelizmente, no momento nao temos carros com esse valor.\n");

    } else if (preco <= 30000.0f) {

        printf("\nTemos carros disponiveis nessa faixa de preco.\n\n");

        printf("A - Fiat Palio - R$ 25.000 - 2013\n");
        printf("B - Fiat Uno - R$ 24.000 - 2014\n");
        printf("C - Fiat Siena - R$ 23.000 - 2013\n");
        printf("D - Volkswagen Gol - R$ 25.000 - 2012\n");
        printf("E - Chevrolet Celta - R$ 23.000 - 2012\n");
        printf("F - Chevrolet Corsa - R$ 20.000 - 2011\n");
        printf("G - Ford Fiesta - R$ 25.000 - 2012\n");
        printf("H - Ford Ka - R$ 22.000 - 2013\n");
        printf("I - Renault Clio - R$ 18.000 - 2013\n");
        printf("J - Peugeot 207 - R$ 18.000 - 2012\n");
        printf("K - Chevrolet Classic - R$ 22.000 - 2013\n\n");

        if (!ler_opcao(&opcao)) {
            printf("Opcao invalida. Digite apenas uma letra de A a K.\n");
            return 1;
        }

        switch (opcao) {

            case 'A':
                printf("\nFiat Palio\nCor: Prata | 98.000 km | Flex\nMotor 1.0 | Manual | 4 portas | Ar-condicionado\n");
                break;

            case 'B':
                printf("\nFiat Uno\nCor: Branco | 105.000 km | Flex\nMotor 1.0 | Manual | 4 portas | Direcao hidraulica\n");
                break;

            case 'C':
                printf("\nFiat Siena\nCor: Preto | 112.000 km | Flex\nMotor 1.4 | Manual | 4 portas | Ar-condicionado\n");
                break;

            case 'D':
                printf("\nVolkswagen Gol\nCor: Vermelho | 110.000 km | Flex\nMotor 1.0 | Manual | 4 portas | Direcao hidraulica\n");
                break;

            case 'E':
                printf("\nChevrolet Celta\nCor: Prata | 120.000 km | Flex\nMotor 1.0 | Manual | 2 portas | Ar-condicionado\n");
                break;

            case 'F':
                printf("\nChevrolet Corsa\nCor: Cinza | 125.000 km | Flex\nMotor 1.4 | Manual | 4 portas | Direcao hidraulica\n");
                break;

            case 'G':
                printf("\nFord Fiesta\nCor: Azul | 108.000 km | Flex\nMotor 1.6 | Manual | 4 portas | Ar-condicionado\n");
                break;

            case 'H':
                printf("\nFord Ka\nCor: Preto | 115.000 km | Flex\nMotor 1.0 | Manual | 2 portas | Direcao hidraulica\n");
                break;

            case 'I':
                printf("\nRenault Clio\nCor: Branco | 118.000 km | Flex\nMotor 1.0 | Manual | 4 portas | Ar-condicionado\n");
                break;

            case 'J':
                printf("\nPeugeot 207\nCor: Prata | 122.000 km | Flex\nMotor 1.4 | Manual | 4 portas | Direcao hidraulica\n");
                break;

            case 'K':
                printf("\nChevrolet Classic\nCor: Preto | 100.000 km | Flex\nMotor 1.0 | Manual | 4 portas | Ar-condicionado\n");
                break;

            default:
                printf("Opcao inexistente.\n");
        }

    } else if (preco <= 70000.0f) {

        printf("\nTemos carros disponiveis nessa faixa de preco.\n\n");

        printf("A - Chevrolet Onix - R$ 45.000 - 2019\n");
        printf("B - Hyundai HB20 - R$ 50.000 - 2019\n");
        printf("C - Honda City - R$ 55.000 - 2017\n");
        printf("D - Renault Duster - R$ 62.000 - 2019\n");
        printf("E - Toyota Corolla - R$ 70.000 - 2016\n\n");

        if (!ler_opcao(&opcao)) {
            printf("Opcao invalida. Digite apenas uma letra de A a E.\n");
            return 1;
        }

        switch (opcao) {

            case 'A':
                printf("\nChevrolet Onix - R$ 45.000 - 2019\nCor: Prata | 72.000 km | Flex\nMotor 1.0 | Manual | 4 portas | Ar-condicionado\n");
                break;

            case 'B':
                printf("\nHyundai HB20 - R$ 50.000 - 2019\nCor: Branco | 68.000 km | Flex\nMotor 1.0 | Manual | 4 portas | Central multimidia\n");
                break;

            case 'C':
                printf("\nHonda City - R$ 55.000 - 2017\nCor: Cinza | 75.000 km | Flex\nMotor 1.5 | Automatico | 4 portas | Ar-condicionado\n");
                break;

            case 'D':
                printf("\nRenault Duster - R$ 62.000 - 2019\nCor: Preto | 82.000 km | Flex\nMotor 1.6 | Manual | 4 portas | Central multimidia\n");
                break;

            case 'E':
                printf("\nToyota Corolla - R$ 70.000 - 2016\nCor: Prata | 78.000 km | Flex\nMotor 1.8 | Automatico | 4 portas | Ar-condicionado\n");
                break;

            default:
                printf("Opcao inexistente.\n");
        }

    } else {

        printf("\nInfelizmente, nao temos carros nessa faixa de preco.\n");
    }

    printf("\nObrigado por utilizar nosso sistema, %s!\n", nome_cliente);

    return 0;
}
