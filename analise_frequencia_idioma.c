/*
 * EP1 - Descubra o Idioma
 * Nome: Leandro Solovjovas dos Santos
 * RA: 10438426
 */

#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define TAM 200

// Frequência das letras (a-z)
float freq_port[26] = {
    14.63,1.04,3.88,4.99,12.57,1.02,1.30,1.28,6.18,0.40,0.02,2.78,
    4.74,5.05,10.73,2.52,1.20,6.53,7.81,4.34,4.63,1.67,0.01,0.21,0.01,0.47
};

float freq_ing[26] = {
    8.167,1.492,2.782,4.253,12.702,2.228,2.015,6.094,6.966,0.153,
    0.772,4.025,2.406,6.749,7.507,1.929,0.095,5.987,6.327,9.056,
    2.758,0.978,2.360,0.150,1.974,0.074
};

float freq_esp[26] = {
    12.12,0.98,0.78,3.04,8.99,1.03,1.17,0.38,10.01,3.50,
    4.16,6.14,2.99,7.96,8.78,2.74,0.00,5.91,6.09,5.27,
    3.18,1.90,0.00,0.00,0.00,0.50
};

// Conta frequência das letras
void contar_frequencia(char texto[], int freq[]) {
    for (int i = 0; texto[i] != '\0'; i++) {
        if (isalpha(texto[i])) {
            char c = tolower(texto[i]);
            if (c >= 'a' && c <= 'z') {
                freq[c - 'a']++;
            }
        }
    }
}

// Calcula "score" do idioma
float calcular_prob(int freq[], float tabela[]) {
    float soma = 0;

    for (int i = 0; i < 26; i++) {
        if (freq[i] > 0) {
            soma += freq[i] * tabela[i];
        }
    }

    return soma;
}

int main() {
    char texto[TAM];
    int freq[26] = {0};

    // Entrada
    fgets(texto, sizeof(texto), stdin);

    // Contagem de letras
    contar_frequencia(texto, freq);

    // Cálculo das probabilidades
    float p_port = calcular_prob(freq, freq_port);
    float p_ing  = calcular_prob(freq, freq_ing);
    float p_esp  = calcular_prob(freq, freq_esp);

    // Decisão
    if (p_port >= p_ing && p_port >= p_esp) {
        printf("PORTUGUES\n");
    } 
    else if (p_ing >= p_port && p_ing >= p_esp) {
        printf("INGLES\n");
    } 
    else {
        printf("ESPERANTO\n");
    }

    return 0;
}