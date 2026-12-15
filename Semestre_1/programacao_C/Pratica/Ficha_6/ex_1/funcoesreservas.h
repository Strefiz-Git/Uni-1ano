#ifndef EX_1_FUNCOESRESERVAS_H
#define EX_1_FUNCOESRESERVAS_H

#include "funcoesgenericas.h"
#include "funcoesalunos.h"

#ifdef __cplusplus
extern "C" {
#endif

#define TAM_CODIGO 10
#define ALMOCO 1
#define JANTAR 2

/* Alinea f.i)  -> LIMITAR_RESERVAS 1 : no maximo MAX_RESERVAS (50) reservas.
   Alinea f.ii) -> LIMITAR_RESERVAS 0 : sem limite (memoria dinamica, malloc/realloc). */
#define LIMITAR_RESERVAS 0
#define MAX_RESERVAS 50

typedef struct {
    char codigo[TAM_CODIGO];
    int numEstudante;
    tipoData dataRefeicao;
    int tipoRefeicao;
} tipoReserva;

/* pesquisas e contagens */
int procuraReserva(tipoReserva v[], int total, char codigo[]);
int contaReservasEstudante(tipoReserva v[], int total, int numEstudante);
int contaAlmocosEstudante(tipoReserva v[], int total, int numEstudante);

/* criar / eliminar (devolvem o novo vetor, pois a memoria e dinamica) */
tipoReserva *acrescentaReserva(tipoReserva *v, int *total, tipoEstudante est[], int totEst);
tipoReserva *eliminaReserva(tipoReserva *v, int *total);

/* apresentacao */
void escreveReserva(tipoReserva r);
void mostrarReservas(tipoReserva v[], int total);

/* alinea g) */
void percentagemReservasData(tipoReserva v[], int total);
void listarReservasPorEstudante(tipoReserva v[], int total, tipoEstudante est[], int totEst);
void mostrarEstudanteDaReserva(tipoReserva v[], int total, tipoEstudante est[], int totEst);

/* ficheiros e log */
void registaLog(char operacao[], tipoReserva r, int totalEstudante);
void gravaReservasBinario(tipoReserva v[], int total);
int leReservasBinario(tipoReserva **v, int *total);
void gravaReservasTexto(tipoReserva v[], int total);

#ifdef __cplusplus
}
#endif

#endif
