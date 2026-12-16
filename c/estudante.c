#ifndef ESTUDANTE_C
#define ESTUDANTE_C

#include <ctype.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define QTD_NOTAS 3
#define NOTA_MINIMA 0.0
#define NOTA_MAXIMA 10.0
#define MEDIA_APROVACAO 7.0

typedef struct {
    char matricula[32];
    char nome[100];
    double notas[QTD_NOTAS];
    int qtd_notas;
} Estudante;

void trim(char *s) {
    char *inicio = s;
    while (*inicio && isspace((unsigned char)*inicio)) inicio++;
    memmove(s, inicio, strlen(inicio) + 1);

    int fim = (int)strlen(s) - 1;
    while (fim >= 0 && isspace((unsigned char)s[fim])) s[fim--] = '\0';
}

int criar_estudante(Estudante *e, const char *matricula, const char *nome) {
    snprintf(e->matricula, sizeof(e->matricula), "%s", matricula);
    snprintf(e->nome, sizeof(e->nome), "%s", nome);
    trim(e->matricula);
    trim(e->nome);

    if (e->matricula[0] == '\0') {
        printf("Erro: A matrícula não pode ser vazia.\n");
        return 0;
    }
    if (e->nome[0] == '\0') {
        printf("Erro: O nome não pode ser vazio.\n");
        return 0;
    }

    e->qtd_notas = 0;
    return 1;
}

int notas_completas(const Estudante *e) {
    return e->qtd_notas == QTD_NOTAS;
}

int registrar_nota_estudante(Estudante *e, const char *texto) {
    if (notas_completas(e)) {
        printf("Erro: %s já possui as %d notas registradas.\n", e->nome, QTD_NOTAS);
        return 0;
    }

    char *fim;
    double valor = strtod(texto, &fim);
    if (texto[0] == '\0' || *fim != '\0') {
        printf("Erro: A nota deve ser um número válido.\n");
        return 0;
    }
    if (valor < NOTA_MINIMA || valor > NOTA_MAXIMA) {
        printf("Erro: A nota deve estar entre %.1f e %.1f.\n", NOTA_MINIMA, NOTA_MAXIMA);
        return 0;
    }

    e->notas[e->qtd_notas++] = valor;
    return 1;
}

double calcular_media(const Estudante *e) {
    if (!notas_completas(e)) return -1.0;

    double soma = 0.0;
    for (int i = 0; i < e->qtd_notas; i++) soma += e->notas[i];
    return round((soma / QTD_NOTAS) * 100.0) / 100.0;
}

void obter_status(const Estudante *e, char *dest, size_t tam) {
    double media = calcular_media(e);
    if (media < 0)
        snprintf(dest, tam, "Pendente (%d/%d notas)", e->qtd_notas, QTD_NOTAS);
    else
        snprintf(dest, tam, "%s", media >= MEDIA_APROVACAO ? "Aprovado" : "Reprovado");
}

#endif
