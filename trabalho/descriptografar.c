#include <stdio.h>

//resto
int resto(int a, int n) {
    int q = a / n;
    return a - q * n;
}

//potencia
int potencia_modular(int base, int expoente, int n) {
    int resultado = 1;

    for (int i = 0; i < expoente; i++) {
        resultado = resto(resultado * base, n);
    }

    return resultado;
}

//tabela
char converter(int codigo) {
    int tabela[] = {
        11, 12, 13, 14, 15, 16, 17, 18, 19,
        21, 22, 23, 24, 25, 26, 27, 28, 29,
        31, 32, 33, 34, 35, 36, 37, 38, 39,
        41, 42, 43, 44
    };

    char caracteres[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZ .,!?";

    for (int i = 0; i < 31; i++) {
        if (tabela[i] == codigo) {
            return caracteres[i];
        }
    }

    return 'E'; //erro
}

//chave privada e mensagem
int main() {
    int D = 1513;
    int n = 1961;
    int mensagem[] = {
        32, 329, 523, 1614, 1493, 1174, 1051,
        821, 1949, 1286, 1862, 529, 1621, 1286,
        1621, 1575, 1862, 1334, 1595, 1843, 586
    };

    int tamanho = sizeof(mensagem) / sizeof(int);

    int blocos[21];
    char msg_num[100];
    char textofinal[100];

    int posicao = 0;
    int j = 0;

    printf("Blocos numéricos descriptografados:\n");

    for (int i = 0; i < tamanho; i++) {
        blocos[i] = potencia_modular(mensagem[i], D, n);

        printf("%d ", blocos[i]);

        posicao += sprintf(msg_num + posicao, "%d", blocos[i]);
    }

    //conversao
    for (int i = 0; i < posicao; i += 2) {
        int codigo;

        codigo = (msg_num[i] - '0') * 10;
        codigo += msg_num[i + 1] - '0';

        textofinal[j] = converter(codigo);
        j++;
    }

    textofinal[j] = '\0';


    printf("\n\nMensagem numérica obtida:\n%s\n", msg_num);
    printf("\nMensagem original descriptografada:\n%s\n", textofinal);

    return 0;
}