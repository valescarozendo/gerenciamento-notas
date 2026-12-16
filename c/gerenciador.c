#ifndef GERENCIADOR_C
#define GERENCIADOR_C

#include "estudante.c"

#define MAX_ESTUDANTES 100

typedef struct {
    Estudante lista[MAX_ESTUDANTES];
    int quantidade;
} GerenciadorNotas;

int comparar_ci(const char *a, const char *b) {
    while (*a && *b) {
        int diff = tolower((unsigned char)*a) - tolower((unsigned char)*b);
        if (diff != 0) return diff;
        a++;
        b++;
    }
    return tolower((unsigned char)*a) - tolower((unsigned char)*b);
}

int contem_ci(const char *texto, const char *trecho) {
    size_t n = strlen(trecho);
    if (n == 0) return 0;

    for (const char *p = texto; *p; p++) {
        size_t i = 0;
        while (i < n && p[i] &&
               tolower((unsigned char)p[i]) == tolower((unsigned char)trecho[i])) {
            i++;
        }
        if (i == n) return 1;
    }
    return 0;
}

void ordenar_por_nome(Estudante *v[], int n) {
    for (int i = 0; i < n - 1; i++) {
        for (int j = i + 1; j < n; j++) {
            if (comparar_ci(v[i]->nome, v[j]->nome) > 0) {
                Estudante *tmp = v[i];
                v[i] = v[j];
                v[j] = tmp;
            }
        }
    }
}

Estudante *buscar_por_matricula(GerenciadorNotas *g, const char *matricula) {
    char mat[32];
    snprintf(mat, sizeof(mat), "%s", matricula);
    trim(mat);

    for (int i = 0; i < g->quantidade; i++) {
        if (strcmp(g->lista[i].matricula, mat) == 0)
            return &g->lista[i];
    }
    return NULL;
}

Estudante *cadastrar_estudante(GerenciadorNotas *g, const char *matricula, const char *nome) {
    if (g->quantidade >= MAX_ESTUDANTES) {
        printf("Erro: Limite de estudantes atingido.\n");
        return NULL;
    }

    Estudante novo;
    if (!criar_estudante(&novo, matricula, nome)) return NULL;

    if (buscar_por_matricula(g, novo.matricula) != NULL) {
        printf("Erro: Já existe um estudante com a matrícula %s.\n", novo.matricula);
        return NULL;
    }

    g->lista[g->quantidade] = novo;
    return &g->lista[g->quantidade++];
}

int buscar_por_nome(GerenciadorNotas *g, const char *trecho, Estudante *res[]) {
    char termo[100];
    snprintf(termo, sizeof(termo), "%s", trecho);
    trim(termo);

    int qtd = 0;
    for (int i = 0; i < g->quantidade; i++) {
        if (contem_ci(g->lista[i].nome, termo))
            res[qtd++] = &g->lista[i];
    }
    ordenar_por_nome(res, qtd);
    return qtd;
}

int listar_todos(GerenciadorNotas *g, Estudante *res[]) {
    for (int i = 0; i < g->quantidade; i++)
        res[i] = &g->lista[i];

    ordenar_por_nome(res, g->quantidade);
    return g->quantidade;
}

#endif
