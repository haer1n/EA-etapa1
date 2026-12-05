#include <stdio.h>

#define MAXL 15
#define MAXC 20

// inicializaRegiao(...): preenche a matriz com o cenário.
void inicializaRegiao(char regiao[MAXL][MAXC]) {

    int i, j;

    char cenario[MAXL][MAXC] = {
        {'.', 'G', '.', 'F', '.', '.', 'A', '.', 'T', '.', 'S', 'T', '.', 'A', 'G', '.', 'A', '.', 'G', '.'},
        {'.', '.', 'A', 'G', '.', 'T', '.', 'S', '.', '.', 'A', '.', '.', 'G', '.', '.', 'F', 'F', '.', '.'},
        {'.', 'S', '.', 'G', '.', 'F', '.', '.', 'T', 'A', '.', 'S', '.', '.', '.', 'G', '.', 'A', 'S', '.'},
        {'A', '.', '.', 'S', 'G', 'A', '.', 'T', '.', '.', 'G', '.', 'S', 'T', '.', '.', '.', 'G', '.', '.'},
        {'.', '.', 'S', '.', 'A', 'G', 'T', '.', 'S', '.', '.', '.', 'A', '.', 'S', '.', 'F', '.', 'F', '.'},
        {'G', 'A', '.', '.', 'S', '.', 'S', '.', '.', 'G', 'S', '.', 'G', '.', 'T', 'A', '.', '.', 'F', 'F'},
        {'.', 'G', '.', 'F', '.', '.', 'A', '.', 'T', '.', '.', 'T', '.', 'A', 'G', '.', 'A', '.', 'G', '.'},
        {'.', '.', 'A', 'G', '.', 'T', '.', 'S', '.', '.', 'A', '.', '.', 'G', '.', '.', 'F', 'F', '.', '.'},
        {'.', 'S', '.', '.', '.', '.', '.', '.', 'T', 'A', '.', 'S', '.', '.', '.', 'G', '.', 'A', 'S', '.'},
        {'A', '.', '.', 'S', 'G', 'A', '.', 'T', '.', '.', 'G', '.', 'S', 'T', '.', '.', '.', 'G', '.', '.'},
        {'.', '.', 'S', '.', 'A', '.', 'T', '.', 'A', '.', '.', '.', 'A', '.', 'S', '.', 'F', '.', 'F', '.'},
        {'.', 'A', '.', '.', 'S', 'T', 'S', '.', '.', 'G', 'S', '.', 'G', '.', 'T', 'A', '.', '.', 'F', 'F'},
        {'F', 'G', '.', 'F', '.', '.', 'A', '.', 'T', 'S', '.', 'T', '.', 'A', 'G', '.', 'A', '.', 'G', '.'},
        {'.', '.', 'A', 'G', '.', 'T', '.', 'S', '.', '.', 'A', '.', '.', 'G', '.', '.', 'F', 'F', '.', '.'},
        {'.', 'S', '.', 'A', '.', 'F', '.', '.', 'T', 'A', '.', 'S', '.', '.', '.', 'G', '.', 'A', 'S', '.'}
    };

    // molde de matriz:
    for (i = 0; i < MAXL; i++){
        for (j = 0; j < MAXC; j++){
            regiao[i][j] = cenario[i][j];
        }
    }
}

// imprimeRegiao(...): exibe a matriz com índices de linhas e colunas.
void imprimeRegiao(char regiao[MAXL][MAXC]){

    int i, j;
    printf("   ");
    for (j = 0; j < MAXC; j++){
        printf("%3d", j + 1);
    }
    printf("\n");

    for (i = 0; i < MAXL; i++){
        printf("%3d", i + 1);
        for (j = 0; j < MAXC; j++){
            printf("%3c", regiao[i][j]);
        }
        printf("\n");
    }
    printf("\n");
}
// contabilizaOcorrencias(...): conta cada tipo de símbolo na região.
int contabilizaOcorrencias(char regiao[MAXL][MAXC],char elemento,int li, int lf, int ci, int cf) {

    int i, j;
    int cont_elemento = 0;

    for (i = li; i <= lf; i++) {
        for (j = ci; j <= cf; j++) {
            if (regiao[i][j] == elemento) {
                cont_elemento++;
            }
        }
    }

    return cont_elemento;
}

// localizaMaiorRisco(...): encontra a posição central cuja vizinhança (até 3 linhas e 3 colunas) concentra mais ocorrências críticas ('F' e 'T'), listando todas em caso de empate.
void localizaMaiorRisco(char regiao[MAXL][MAXC], int li, int lf, int ci, int cf) {

    int i, j, k, x, y;
    int num_f, num_t, total;
    int maior = -1;
    int lini, linf, coli, colf;

    printf("\nREGIAO DE MAIOR RISCO: \n");

    for (k = 0; k < 2; k++) {
        for (i = li; i <= lf; i++) {
            for (j = ci; j <= cf; j++) {

                lini = i - 1;
                linf = i + 1;
                coli = j - 1;
                colf = j + 1;

                if (lini < li) {
                    lini = li;
                }
                if (linf > lf) {
                    linf = lf;
                }
                if (coli < ci) {
                    coli = ci;
                }
                if (colf > cf) {
                    colf = cf;
                }

                num_f = 0;
                num_t = 0;

                for (x = lini; x <= linf; x++) {
                    for (y = coli; y <= colf; y++) {
                        if (regiao[x][y] == 'F') {
                            num_f++;
                        }
                        if (regiao[x][y] == 'T') {
                            num_t++;
                        }
                    }
                }

                total = num_f + num_t;

                if (k == 0 && total > maior) {
                    maior = total;
                }

                if (k == 1 && total == maior) {
                    printf("\nLinha: %d\n", i + 1);
                    printf("Coluna: %d\n", j + 1);
                    printf("Fissuras: %d\n", num_f);
                    printf("Temperaturas: %d\n", num_t);
                    printf("Total critico: %d\n", total);
                }
            }
        }
    }
}
// geraRelatorio(...): apresenta os resultados
void geraRelatorio(int cont_ponto, int cont_g, int cont_f,int cont_a, int cont_s, int cont_t) {

    int total_de_variaveis = cont_ponto + cont_g + cont_f + cont_a + cont_s + cont_t;
    int total = cont_f + cont_t;

    printf("Total de areas monitoradas: %d\n", total_de_variaveis);

    printf("\nOCORRENCIAS IDENTIFICADAS: \n");
    printf("Pontos: %d\n", cont_ponto);
    printf("Camadas de gelo adequadas: %d\n", cont_g);
    printf("Fissuras no gelo: %d\n", cont_f);
    printf("Acumulo de agua: %d\n", cont_a);
    printf("Localizacao da estacao cientifica: %d\n", cont_s);
    printf("Temperaturas acima do limite: %d\n", cont_t);

    printf("\nCLASSIFICACAO DA REGIAO: ");
    if (total == 0){
        printf("ESTAVEL");
    }
    else if (total >= 1 && total <= 3){
        printf("ATENCAO");
    }
    else
        printf("CRITICA");
}
int main() {

    int li = 0, lf = 0, ci = 0, cf = 0;
    int cont_ponto, cont_g, cont_f, cont_a, cont_s, cont_t;

    char regiao[MAXL][MAXC];

    inicializaRegiao(regiao);
    imprimeRegiao(regiao);

    //  usuário: escolha da região
    printf("Digite a linha inicial e final: ");
    scanf("%d %d", &li, &lf);

    printf("Digite a coluna inicial e final: ");
    scanf("%d %d", &ci, &cf);

    while (li < 1 || lf > MAXL || li > lf ||ci < 1 || cf > MAXC || ci > cf) {

        printf("Regiao invalida! tente novamente.\n");
        printf("Digite a linha inicial e final: ");
        scanf("%d %d", &li, &lf);

        printf("Digite a coluna inicial e final: ");
        scanf("%d %d", &ci, &cf);

    }

    li--;
    lf--;
    ci--;
    cf--;

    cont_ponto = contabilizaOcorrencias(regiao, '.', li, lf, ci, cf);
    cont_g = contabilizaOcorrencias(regiao, 'G', li, lf, ci, cf);
    cont_f = contabilizaOcorrencias(regiao, 'F', li, lf, ci, cf);
    cont_a = contabilizaOcorrencias(regiao, 'A', li, lf, ci, cf);
    cont_s = contabilizaOcorrencias(regiao, 'S', li, lf, ci, cf);
    cont_t = contabilizaOcorrencias(regiao, 'T', li, lf, ci, cf);

    geraRelatorio(cont_ponto, cont_g, cont_f, cont_a, cont_s, cont_t);
    localizaMaiorRisco(regiao, li, lf, ci, cf);

    return 0;
}
