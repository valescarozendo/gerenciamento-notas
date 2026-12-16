#include "estudante.c"
#include "gerenciador.c"
#ifdef _WIN32
#include <windows.h>
#endif

int ler_linha(const char *msg, char *buf, size_t tam) {
    printf("%s", msg);
    if (!fgets(buf, (int)tam, stdin)) return 0;
    trim(buf);
    return 1;
}

int ler_texto(const char *msg, char *buf, size_t tam) {
    while (1) {
        if (!ler_linha(msg, buf, tam)) return 0;
        if (buf[0] != '\0') return 1;
        printf("Entrada vazia. Tente novamente.\n");
    }
}

void imprimir_tabela(Estudante *estudantes[], int qtd) {
    printf("\n%-12s%-25s%-20s%7s  Situacao\n", "Matricula", "Nome", "Notas", "Media");
    printf("------------------------------------------------------------------------------\n");

    for (int i = 0; i < qtd; i++) {
        Estudante *e = estudantes[i];

        char notas_txt[64] = "-";
        if (e->qtd_notas > 0) {
            notas_txt[0] = '\0';
            for (int j = 0; j < e->qtd_notas; j++) {
                char item[16];
                snprintf(item, sizeof(item), "%s%g", j > 0 ? ", " : "", e->notas[j]);
                strcat(notas_txt, item);
            }
        }

        double media = calcular_media(e);
        char media_txt[16];
        if (media >= 0) snprintf(media_txt, sizeof(media_txt), "%.2f", media);
        else strcpy(media_txt, "-");

        char status[64];
        obter_status(e, status, sizeof(status));

        printf("%-12s%-25.24s%-20s%7s  %s\n",
               e->matricula, e->nome, notas_txt, media_txt, status);
    }
}

void menu_cadastrar(GerenciadorNotas *g) {
    char matricula[32], nome[100];
    printf("\n--- Cadastrar estudante ---\n");
    if (!ler_texto("Matrícula: ", matricula, sizeof(matricula))) return;
    if (!ler_texto("Nome: ", nome, sizeof(nome))) return;

    Estudante *e = cadastrar_estudante(g, matricula, nome);
    if (e) printf("Estudante cadastrado: %s - %s\n", e->matricula, e->nome);
}

void menu_registrar_nota(GerenciadorNotas *g) {
    char matricula[32], entrada[64];
    printf("\n--- Registrar nota ---\n");
    if (!ler_texto("Matrícula do estudante: ", matricula, sizeof(matricula))) return;

    Estudante *e = buscar_por_matricula(g, matricula);
    if (!e) {
        printf("Estudante não encontrado.\n");
        return;
    }
    if (notas_completas(e)) {
        printf("%s já possui as %d notas registradas.\n", e->nome, QTD_NOTAS);
        return;
    }

    while (!notas_completas(e)) {
        printf("Nota %d de %d (0 a 10, ENTER para voltar): ", e->qtd_notas + 1, QTD_NOTAS);
        if (!ler_linha("", entrada, sizeof(entrada)) || entrada[0] == '\0') break;

        for (int i = 0; entrada[i]; i++)
            if (entrada[i] == ',') entrada[i] = '.';

        if (registrar_nota_estudante(e, entrada))
            printf("Nota registrada.\n");
    }

    if (notas_completas(e)) {
        Estudante *unico[1] = {e};
        imprimir_tabela(unico, 1);
    }
}

void menu_listar(GerenciadorNotas *g) {
    printf("\n--- Todos os estudantes ---\n");
    Estudante *lista[MAX_ESTUDANTES];
    int qtd = listar_todos(g, lista);

    if (qtd == 0) {
        printf("Nenhum estudante cadastrado.\n");
        return;
    }

    imprimir_tabela(lista, qtd);
    printf("\nTotal: %d estudante(s).\n", g->quantidade);
}

void menu_buscar(GerenciadorNotas *g) {
    char termo[100];
    printf("\n--- Buscar estudante ---\n");
    if (!ler_texto("Digite a matrícula ou parte do nome: ", termo, sizeof(termo))) return;

    Estudante *exato = buscar_por_matricula(g, termo);
    if (exato) {
        Estudante *unico[1] = {exato};
        imprimir_tabela(unico, 1);
        return;
    }

    Estudante *resultados[MAX_ESTUDANTES];
    int qtd = buscar_por_nome(g, termo, resultados);
    if (qtd == 0) {
        printf("Nenhum estudante encontrado.\n");
        return;
    }
    imprimir_tabela(resultados, qtd);
}

int main(void) {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
#endif
    GerenciadorNotas gerenciador = {.quantidade = 0};
    char opcao[16];

    while (1) {
        printf("\n===== SISTEMA DE GERENCIAMENTO DE NOTAS =====\n");
        printf("1 - Cadastrar estudante\n");
        printf("2 - Registrar nota\n");
        printf("3 - Listar todos os estudantes\n");
        printf("4 - Buscar estudante (matrícula ou nome)\n");
        printf("0 - Sair\n");

        if (!ler_linha("\nEscolha uma opção: ", opcao, sizeof(opcao))) break;

        if (strcmp(opcao, "0") == 0) {
            printf("Encerrando...\n");
            break;
        } else if (strcmp(opcao, "1") == 0) menu_cadastrar(&gerenciador);
        else if (strcmp(opcao, "2") == 0) menu_registrar_nota(&gerenciador);
        else if (strcmp(opcao, "3") == 0) menu_listar(&gerenciador);
        else if (strcmp(opcao, "4") == 0) menu_buscar(&gerenciador);
        else printf("Opção inválida. Digite um número de 0 a 4.\n");
    }

    return 0;
}
