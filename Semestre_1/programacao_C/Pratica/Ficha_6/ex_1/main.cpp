#include <stdio.h>
#include <stdlib.h>
#include "funcoesgenericas.h"
#include "funcoesalunos.h"
#include "funcoesreservas.h"

int main(void) {
    tipoEstudante vetorEstudantes[MAX_ESTUDANTES];
    tipoReserva *vetorReservas = NULL;   /* memoria dinamica */
    int numAlunos = 0;
    int numAval = 0;
    int numReservas = 0;
    int lidos;
    float percPos = 0;
    char op;

    do {
        contas(vetorEstudantes, numAlunos, &numAval, &percPos);
        op = menu(numAlunos, numAval, percPos, numReservas);
        switch (op) {
            case 'A':
                numAlunos = acrescentaEstudantes(vetorEstudantes, numAlunos);
                continuar();
                break;
            case 'I':
                lerNotas(vetorEstudantes, numAlunos);
                continuar();
                break;
            case 'N':
                mudarNota(vetorEstudantes, numAlunos);
                continuar();
                break;
            case 'M':
                mostrarDados(vetorEstudantes, numAlunos);
                if (numAval > 0) {
                    printf("Media das notas: %.2f\n", obterMedia(vetorEstudantes, numAlunos));
                    printf("Notas positivas (%%): %.2f\n", percPos);
                }
                continuar();
                break;
            case 'R':
                vetorReservas = acrescentaReserva(vetorReservas, &numReservas, vetorEstudantes, numAlunos);
                continuar();
                break;
            case 'E':
                vetorReservas = eliminaReserva(vetorReservas, &numReservas);
                continuar();
                break;
            case 'V':
                mostrarReservas(vetorReservas, numReservas);
                continuar();
                break;
            case 'D':
                percentagemReservasData(vetorReservas, numReservas);
                continuar();
                break;
            case 'U':
                listarReservasPorEstudante(vetorReservas, numReservas, vetorEstudantes, numAlunos);
                continuar();
                break;
            case 'C':
                mostrarEstudanteDaReserva(vetorReservas, numReservas, vetorEstudantes, numAlunos);
                continuar();
                break;
            case 'G':
                gravaFicheiroBinario(vetorEstudantes, numAlunos);
                gravaFicheiroTexto(vetorEstudantes, numAlunos);
                gravaReservasBinario(vetorReservas, numReservas);
                gravaReservasTexto(vetorReservas, numReservas);
                continuar();
                break;
            case 'L':
                lidos = leFicheiroBinario(vetorEstudantes);
                if (lidos >= 0) {
                    numAlunos = lidos;
                }
                leReservasBinario(&vetorReservas, &numReservas);
                continuar();
                break;
            case 'F':
                printf("Fim do programa!\n");
                continuar();
                break;
            default:
                printf("Erro!\n");
                continuar();
        }
    } while (op != 'F');

    free(vetorReservas);
    return 0;
}
