#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "funcoesreservas.h"

#define FICHEIRO_RESERVAS_BIN "reservas.dat"
#define FICHEIRO_RESERVAS_TXT "reservas.txt"
#define FICHEIRO_LOG "logReservas.txt"

/* Data de uma refeicao: do ano anterior ate ao proximo ano. */
static tipoData lerDataRefeicao(void) {
    int ano = obterDataAtual().ano;
    return lerDataEntre(ano - 1, ano + 1);
}

static const char *nomeRefeicao(int tipo) {
    return tipo == ALMOCO ? "Almoco" : "Jantar";
}

int procuraReserva(tipoReserva v[], int total, char codigo[]) {
    int i;
    int resultado = -1;
    for (i = 0; i < total && resultado == -1; i++) {
        if (strcmp(v[i].codigo, codigo) == 0) {
            resultado = i;
        }
    }
    return resultado;
}

int contaReservasEstudante(tipoReserva v[], int total, int numEstudante) {
    int i;
    int quantidade = 0;
    for (i = 0; i < total; i++) {
        if (v[i].numEstudante == numEstudante) {
            quantidade++;
        }
    }
    return quantidade;
}

int contaAlmocosEstudante(tipoReserva v[], int total, int numEstudante) {
    int i;
    int quantidade = 0;
    for (i = 0; i < total; i++) {
        if (v[i].numEstudante == numEstudante && v[i].tipoRefeicao == ALMOCO) {
            quantidade++;
        }
    }
    return quantidade;
}

/* Acrescenta uma linha ao log com data/hora, operacao e total de reservas do estudante. */
void registaLog(char operacao[], tipoReserva r, int totalEstudante) {
    char momento[32];
    time_t t = time(NULL);
    FILE *f = fopen(FICHEIRO_LOG, "a");
    if (f == NULL) {
        printf("Erro ao abrir o ficheiro %s!\n", FICHEIRO_LOG);
        return;
    }
    strftime(momento, sizeof(momento), "%d/%m/%Y %H:%M:%S", localtime(&t));
    fprintf(f, "[%s] %s | reserva: %s | estudante: %d | refeicao: %02d/%02d/%d %s | total de reservas do estudante: %d\n",
            momento, operacao, r.codigo, r.numEstudante,
            r.dataRefeicao.dia, r.dataRefeicao.mes, r.dataRefeicao.ano,
            nomeRefeicao(r.tipoRefeicao), totalEstudante);
    fclose(f);
}

tipoReserva *acrescentaReserva(tipoReserva *v, int *total, tipoEstudante est[], int totEst) {
    tipoReserva nova;
    tipoReserva *aux;
    int quantidade;

    if (totEst == 0) {
        printf("Nao existem estudantes inscritos.\n");
        return v;
    }
#if LIMITAR_RESERVAS
    if (*total >= MAX_RESERVAS) {
        printf("Erro! Ja atingiu o maximo de %d reservas.\n", MAX_RESERVAS);
        return v;
    }
#endif
    nova.numEstudante = lerInteiro("Numero do estudante", 1, 9999);
    if (procuraEstudante(est, totEst, nova.numEstudante) == -1) {
        printf("Esse estudante nao existe! Reserva cancelada.\n");
        return v;
    }
    do {
        lerString("Codigo da reserva: ", nova.codigo, TAM_CODIGO);
        if (procuraReserva(v, *total, nova.codigo) != -1) {
            printf("ERRO!, ja existe uma reserva com esse codigo\n");
        }
    } while (procuraReserva(v, *total, nova.codigo) != -1);
    printf("Data da refeicao:\n");
    nova.dataRefeicao = lerDataRefeicao();
    nova.tipoRefeicao = lerInteiro("Tipo de refeicao (1-Almoco 2-Jantar)", ALMOCO, JANTAR);

    aux = (tipoReserva *) realloc(v, (*total + 1) * sizeof(tipoReserva));
    if (aux == NULL) {
        printf("Erro! Sem memoria para guardar a reserva.\n");
        return v;
    }
    v = aux;
    v[*total] = nova;
    (*total)++;

    quantidade = contaReservasEstudante(v, *total, nova.numEstudante);
    registaLog("CRIACAO", nova, quantidade);
    printf("Reserva criada! O estudante %d tem agora %d reserva(s).\n", nova.numEstudante, quantidade);
    return v;
}

tipoReserva *eliminaReserva(tipoReserva *v, int *total) {
    char codigo[TAM_CODIGO];
    tipoReserva removida;
    tipoReserva *aux;
    int pos;
    int i;
    int quantidade;

    if (*total == 0) {
        printf("Nao existem reservas.\n");
        return v;
    }
    lerString("Codigo da reserva a eliminar: ", codigo, TAM_CODIGO);
    pos = procuraReserva(v, *total, codigo);
    if (pos == -1) {
        printf("Reserva nao encontrada.\n");
        return v;
    }
    removida = v[pos];
    for (i = pos; i < *total - 1; i++) {
        v[i] = v[i + 1];
    }
    (*total)--;
    if (*total == 0) {
        free(v);
        v = NULL;
    } else {
        aux = (tipoReserva *) realloc(v, (*total) * sizeof(tipoReserva));
        if (aux != NULL) {
            v = aux;
        }
    }
    quantidade = contaReservasEstudante(v, *total, removida.numEstudante);
    registaLog("ELIMINACAO", removida, quantidade);
    printf("Reserva eliminada! O estudante %d tem agora %d reserva(s).\n", removida.numEstudante, quantidade);
    return v;
}

void escreveReserva(tipoReserva r) {
    printf("%-10s  Estudante: %-5d  Data: %02d/%02d/%d  %s\n", r.codigo, r.numEstudante,
           r.dataRefeicao.dia, r.dataRefeicao.mes, r.dataRefeicao.ano, nomeRefeicao(r.tipoRefeicao));
}

void mostrarReservas(tipoReserva v[], int total) {
    int i;
    if (total == 0) {
        printf("Nao existem reservas.\n");
        return;
    }
    for (i = 0; i < total; i++) {
        escreveReserva(v[i]);
    }
}

/* g.i) percentagem de reservas (sobre o total) feitas para uma data */
void percentagemReservasData(tipoReserva v[], int total) {
    tipoData data;
    int i;
    int naData = 0;
    int almocos = 0;
    if (total == 0) {
        printf("Nao existem reservas.\n");
        return;
    }
    printf("Data a consultar:\n");
    data = lerDataRefeicao();
    for (i = 0; i < total; i++) {
        if (datasIguais(v[i].dataRefeicao, data)) {
            naData++;
            if (v[i].tipoRefeicao == ALMOCO) {
                almocos++;
            }
        }
    }
    printf("Reservas para %02d/%02d/%d: %d de %d (%.2f%%) - %d almoco(s) e %d jantar(es)\n",
           data.dia, data.mes, data.ano, naData, total, (float) naData / total * 100,
           almocos, naData - almocos);
}

/* g.ii) reservas de cada estudante, com o total e os almocos */
void listarReservasPorEstudante(tipoReserva v[], int total, tipoEstudante est[], int totEst) {
    int i;
    int j;
    if (totEst == 0) {
        printf("Nao existem estudantes.\n");
        return;
    }
    for (i = 0; i < totEst; i++) {
        printf("\nEstudante %d - %s: %d reserva(s), %d de almoco\n", est[i].numero, est[i].nome,
               contaReservasEstudante(v, total, est[i].numero),
               contaAlmocosEstudante(v, total, est[i].numero));
        for (j = 0; j < total; j++) {
            if (v[j].numEstudante == est[i].numero) {
                printf("   ");
                escreveReserva(v[j]);
            }
        }
    }
}

/* g.iii) dados do estudante que fez a reserva com um determinado codigo */
void mostrarEstudanteDaReserva(tipoReserva v[], int total, tipoEstudante est[], int totEst) {
    char codigo[TAM_CODIGO];
    int posReserva;
    int posEstudante;
    if (total == 0) {
        printf("Nao existem reservas.\n");
        return;
    }
    lerString("Codigo da reserva: ", codigo, TAM_CODIGO);
    posReserva = procuraReserva(v, total, codigo);
    if (posReserva == -1) {
        printf("Reserva nao encontrada.\n");
        return;
    }
    printf("Reserva: ");
    escreveReserva(v[posReserva]);
    posEstudante = procuraEstudante(est, totEst, v[posReserva].numEstudante);
    if (posEstudante == -1) {
        printf("O estudante %d ja nao existe.\n", v[posReserva].numEstudante);
        return;
    }
    printf("\nDados do estudante:\n");
    mostrarDados(&est[posEstudante], 1);
}

void gravaReservasBinario(tipoReserva v[], int total) {
    FILE *f = fopen(FICHEIRO_RESERVAS_BIN, "wb");
    if (f == NULL) {
        printf("Erro ao abrir o ficheiro %s!\n", FICHEIRO_RESERVAS_BIN);
        return;
    }
    fwrite(&total, sizeof(int), 1, f);
    if (total > 0) {
        fwrite(v, sizeof(tipoReserva), total, f);
    }
    fclose(f);
    printf("Dados gravados em %s\n", FICHEIRO_RESERVAS_BIN);
}

/* Devolve 1 se leu com sucesso (substitui *v e *total), 0 caso contrario. */
int leReservasBinario(tipoReserva **v, int *total) {
    int quantidade = 0;
    tipoReserva *novo = NULL;
    FILE *f = fopen(FICHEIRO_RESERVAS_BIN, "rb");
    if (f == NULL) {
        printf("Ficheiro %s nao encontrado (reservas nao alteradas).\n", FICHEIRO_RESERVAS_BIN);
        return 0;
    }
    if (fread(&quantidade, sizeof(int), 1, f) != 1 || quantidade < 0) {
        printf("Ficheiro %s invalido!\n", FICHEIRO_RESERVAS_BIN);
        fclose(f);
        return 0;
    }
    if (quantidade > 0) {
        novo = (tipoReserva *) malloc(quantidade * sizeof(tipoReserva));
        if (novo == NULL) {
            printf("Erro! Sem memoria para ler as reservas.\n");
            fclose(f);
            return 0;
        }
        if (fread(novo, sizeof(tipoReserva), quantidade, f) != (size_t) quantidade) {
            printf("Ficheiro %s incompleto!\n", FICHEIRO_RESERVAS_BIN);
            free(novo);
            fclose(f);
            return 0;
        }
    }
    fclose(f);
    free(*v);
    *v = novo;
    *total = quantidade;
    printf("Lidas %d reservas de %s\n", quantidade, FICHEIRO_RESERVAS_BIN);
    return 1;
}

void gravaReservasTexto(tipoReserva v[], int total) {
    int i;
    FILE *f = fopen(FICHEIRO_RESERVAS_TXT, "w");
    if (f == NULL) {
        printf("Erro ao abrir o ficheiro %s!\n", FICHEIRO_RESERVAS_TXT);
        return;
    }
    fprintf(f, "Codigo;Estudante;Data;Refeicao\n");
    for (i = 0; i < total; i++) {
        fprintf(f, "%s;%d;%02d/%02d/%d;%s\n", v[i].codigo, v[i].numEstudante,
                v[i].dataRefeicao.dia, v[i].dataRefeicao.mes, v[i].dataRefeicao.ano,
                nomeRefeicao(v[i].tipoRefeicao));
    }
    fclose(f);
    printf("Dados gravados em %s\n", FICHEIRO_RESERVAS_TXT);
}
