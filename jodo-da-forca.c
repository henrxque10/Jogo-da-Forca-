#include <stdio.h>  // Permite usar printf e scanf para mostrar e ler informações
#include <string.h> // Permite usar strlen e strcmp para trabalhar com textos
#include <stdbool.h> // Permite usar true e false nas variáveis
#include <stdlib.h> // Permite usar system("cls") para limpar a tela
#include <ctype.h> // Permite verificar e transformar caracteres, como letras maiúsculas

// Luiz Henrique Marroni 
// Algoritmos e Programação - Univali

int main() {
    // Palavra que o jogador precisa descobrir.
    // Para trocar a palavra do jogo, basta alterar este texto.
    char palavras[20] = "matematica";

    // Vetor que vai mostrar as letras descobertas e os "_" nas letras escondidas.
    char mascara[20];

    printf("================================\n");
    printf("        JOGO DA FORCA!\n");
    printf("================================\n\n");

    printf("       +---+\n");
    printf("       |   |\n");
    printf("       O   |\n");
    printf("      /|\\  |\n");
    printf("      / \\  |\n");
    printf("           |\n");
    printf("      =======\n\n");

    // Percorre a palavra e coloca "_" na máscara no lugar de cada letra.
    for (int i = 0; palavras[i] != '\0'; i++) {
        mascara[i] = '_';
    }

    // Coloca o caractere final da string para indicar que o texto terminou.
    mascara[strlen(palavras)] = '\0';

    // Guarda as letras que o jogador já digitou.
    char tentativas[30] = "";

    // Guarda a letra digitada na rodada atual.
    char tentativa;

    // Conta quantas letras foram armazenadas em tentativas.
    int num_tentativa = 0;

    // Indica se o jogador descobriu a palavra inteira.
    bool venceu = false;

    // Indica se o jogador atingiu o limite de erros.
    bool perdeu = false;

    // Indica se a letra digitada existe na palavra.
    bool acertada = false;

    // Conta quantas letras erradas o jogador digitou.
    int erros = 0;

    // O while mantém o jogo funcionando até acontecer uma vitória,
    // uma derrota ou uma interrupção da leitura.
    while (1) {

        // Pede uma letra ao jogador.
        printf("\n");
    
        printf("Digite uma letra: ");

        // Lê um caractere. Se a leitura falhar, encerra o laço.
        if (scanf(" %c", &tentativa) != 1) {
            break;
        }

        // Verifica se o caractere digitado é uma letra.
        // O cast para unsigned char evita problemas com alguns caracteres.
        if (!isalpha((unsigned char)tentativa)) {
            printf("Digite apenas uma letra!\n");
            continue; // Volta ao início do while sem contar um erro.
        }

        // Converte a letra para minúscula.
        // Assim, "M" e "m" são tratados da mesma forma.
        tentativa = tolower((unsigned char)tentativa);

        // Guarda a letra digitada no vetor de tentativas.
        tentativas[num_tentativa] = tentativa;

        // Avança a posição para a próxima letra.
        num_tentativa++;

        // Marca o final do texto de tentativas.
        tentativas[num_tentativa] = '\0';

        // Limpa a tela do terminal no Windows.
        system("cls");

        // Percorre todas as letras da palavra secreta.
        for (int i = 0; palavras[i] != '\0'; i++) {

            // Se a letra digitada for igual à letra da palavra...
            if (tentativa == palavras[i]) {

                // ...mostra essa letra na posição correta da máscara.
                mascara[i] = tentativa;

                // Informa que a letra foi encontrada.
                acertada = true;
            }
        }

        // Compara a máscara com a palavra secreta.
        // Se forem iguais, todas as letras foram descobertas.
        if (strcmp(mascara, palavras) == 0) {
            printf("%s\n", mascara);
            printf("Voce venceu!\n");
            venceu = true;
            break; // Encerra o while porque o jogador ganhou.
        }

        // Se a letra não apareceu na palavra, aumenta a contagem de erros.
        if (!acertada) {
            erros++;
        }

        // Escolhe o desenho da forca conforme a quantidade de erros.
        switch (erros) {

            // Nenhum erro: mostra somente a estrutura da forca.
            case 0:
                printf("  +---+\n");
                printf("  |   |\n");
                printf("      |\n");
                printf("      |\n");
                break;

            // Primeiro erro: desenha a cabeça.
            case 1:
                printf("  +---+\n");
                printf("  |   |\n");
                printf("  O   |\n");
                printf("      |\n");
                break;

            // Segundo erro: desenha o corpo.
            case 2:
                printf("  +---+\n");
                printf("  |   |\n");
                printf("  O   |\n");
                printf("  |   |\n");
                break;

            // Terceiro erro: desenha um braço.
            case 3:
                printf("  +---+\n");
                printf("  |   |\n");
                printf("  O   |\n");
                printf(" /|   |\n");
                break;

            // Quarto erro: desenha os dois braços.
            case 4:
                printf("  +---+\n");
                printf("  |   |\n");
                printf("  O   |\n");
                printf(" /|\\  |\n");
                break;

            // Quinto erro: desenha uma perna.
            case 5:
                printf("  +---+\n");
                printf("  |   |\n");
                printf("  O   |\n");
                printf(" /|\\  |\n");
                printf(" /    |\n");
                break;

            // Sexto erro: termina o desenho e marca a derrota.
            case 6:
                printf("  +---+\n");
                printf("  |   |\n");
                printf("  O   |\n");
                printf(" /|\\  |\n");
                printf(" / \\  |\n");
                perdeu = true;
                break;
        }

        // Mostra as letras que já foram digitadas.
        printf("\nLetras ja tentadas: %s\n", tentativas);

        // Mostra as letras descobertas e os espaços ainda escondidos.
        printf("%s\n", mascara);

        // Mostra a quantidade de erros cometidos.
        printf("Erros: %d de 6\n", erros);

        // Calcula quantos erros ainda podem ser cometidos.
        printf("Tentativas restantes: %d\n", 6 - erros);

        // Prepara a variável para avaliar a próxima letra.
        acertada = false;

        // Se atingiu seis erros, informa a palavra e encerra o jogo.
        if (perdeu) {
            printf("Voce perdeu! A palavra era: %s\n", palavras);
            break;
        }
    }

    // Informa ao sistema que o programa terminou normalmente.
    return 0;
}
