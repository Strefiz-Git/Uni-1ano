#ifndef EX_1_FUNCOESGENERICAS_H
#define EX_1_FUNCOESGENERICAS_H

#ifdef __cplusplus
extern "C" {
#endif

typedef struct {
    int dia;
    int mes;
    int ano;
} tipoData;

void continuar(void);
void limpaBufferStdin(void);
int lerInteiro(char mensagem[], int minimo, int maximo);
void lerString(char mensagem[], char vetorCaracteres[], int maximoCaracteres);
tipoData obterDataAtual(void);
int obterDiaMaximo(int ano, int mes);
tipoData lerData(void);
tipoData lerDataEntre(int anoMinimo, int anoMaximo);
int datasIguais(tipoData a, tipoData b);

#ifdef __cplusplus
}
#endif

#endif
