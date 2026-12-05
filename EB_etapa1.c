#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAXL 15
#define MAXC 20

// inicializaRegiao(...): preenche a matriz com o cenário.
void inicializaRegiao(char regiao[MAXL][MAXC], int lin, int col) {

    int i, j;
    int aleatorio;

    // molde de matriz:
    for (i = 0; i < lin; i++){
        for (j = 0; j < col; j++){

            aleatorio = rand()%100; // sorteia um número aleatório entre 0 e 99

            if (aleatorio <= 25){ // 25%
                regiao[i][j] = '.';
            }
            else if (aleatorio <= 35){ // 10%
                regiao[i][j] = 'G';
            }
            else if (aleatorio <= 40){ // 5%
                regiao[i][j] = 'F';
            }
            else if (aleatorio <= 70){ // 30%
                regiao[i][j] = 'A';
            }
            else { // 29%
                regiao[i][j] = 'T';
            }
        }
    }

    i = rand()%lin; // sorteia uma linha aleatória valida
    j = rand()%col; // sorteia uma coluna aleatória valida

    regiao[i][j] = 'S'; // sorteia a posição da estação científica, sobrescreve oq tava la
}

// imprimeRegiao(...): exibe a matriz com índices de linhas e colunas.
void imprimeRegiao(char regiao[MAXL][MAXC], int lin, int col){

    int i, j;
    printf("   ");
    for (j = 0; j < col; j++){
        printf("%3d", j + 1); // imprime os índices das colunas
    }
    printf("\n");

    for (i = 0; i < lin; i++){
        printf("%3d", i + 1); // imprime os índices das linhas
        for (j = 0; j < col; j++){
            printf("%3c", regiao[i][j]); // imprime os elementos da matriz
        }
        printf("\n");
    }
    printf("\n");
}
// contabilizaOcorrencias(...): conta cada tipo de símbolo na região.
int contabilizaOcorrencias(char regiao[MAXL][MAXC],char elemento, int li, int lf, int ci, int cf) {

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

                lini = i - 1; // acima da posição central
                linf = i + 1; // abaixo da posição central
                coli = j - 1; // esquerda da posição central
                colf = j + 1; // direita da posição central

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
    printf("\n");
}
// geraRelatorio(...): apresenta os resultados
void geraRelatorio(int cont_ponto, int cont_g, int cont_f,int cont_a, int cont_s, int cont_t) {

    int total_de_variaveis = cont_ponto + cont_g + cont_f + cont_a + cont_s + cont_t;
    int total = cont_f + cont_t;

    printf("Percentual de posicoes criticas: %.2f%%\n",((float)total/total_de_variaveis)*100);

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
// comparaRegioes(...): compara duas regiões e indica qual delas apresenta mais ocorrências críticas.
void comparaRegioes (char regiao[MAXL][MAXC], int lin, int col, int li, int lf, int ci, int cf, int li2, int lf2, int ci2, int cf2){

    int total1;
    int total2;

    total1 = contabilizaOcorrencias(regiao, 'F', li, lf, ci, cf)
           + contabilizaOcorrencias(regiao, 'T', li, lf, ci, cf);

    total2 = contabilizaOcorrencias(regiao, 'F', li2, lf2, ci2, cf2)
           + contabilizaOcorrencias(regiao, 'T', li2, lf2, ci2, cf2);

    printf("\nCOMPARACAO DE REGIOES:\n");
    printf("Total critico da regiao 1: %d\n", total1);
    printf("Total critico da regiao 2: %d\n", total2);

    if (total1 < total2)
        printf("regiao 2 apresenta mais ocorrencias criticas.\n");
    else if (total1 > total2)
        printf("regiao 1 apresenta mais ocorrencias criticas.\n");
    else
        printf("As matrizes tem a mesma quantidade de ocorrencias criticas.\n");
}



int main() {
    srand(time(NULL));
    int lin, col;
    int li2, lf2, ci2, cf2;
    int li = 0, lf = 0, ci = 0, cf = 0;
    int cont_ponto, cont_g, cont_f, cont_a, cont_s, cont_t;


    char regiao[MAXL][MAXC]; // matriz principal com tam max
    printf("Digite a quantidade de linhas e colunas: \n");
    scanf("%d %d", &lin, &col);

    while (lin < 1 || lin > MAXL || col < 1 || col > MAXC){ // verifica se as dimensões da matriz q o usuario escolheu ta dentro do limite

        printf("Dimensoes invalidas! Tente novamente.\n");
        scanf("%d %d", &lin, &col);
    }

    inicializaRegiao(regiao, lin, col); // preenche a matriz com o cenário
    imprimeRegiao(regiao, lin, col); // mostra a matriz

    // usuário: escolha da região 1
    printf("Digite a linha inicial e final: ");
    scanf("%d %d", &li, &lf);

    printf("Digite a coluna inicial e final: ");
    scanf("%d %d", &ci, &cf);

    while (li < 1 || lf > lin || li > lf ||ci < 1 || cf > col || ci > cf) {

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

    // usuário: escolha da região 2
    printf("Digite a linha inicial e final: ");
    scanf("%d %d", &li2, &lf2);

    printf("Digite a coluna inicial e final: ");
    scanf("%d %d", &ci2, &cf2);

    while (li2 < 1 || lf2 > lin || li2 > lf2 ||ci2 < 1 || cf2 > col || ci2 > cf2) {

        printf("Regiao invalida! tente novamente.\n");
        printf("Digite a linha inicial e final: ");
        scanf("%d %d", &li2, &lf2);

        printf("Digite a coluna inicial e final: ");
        scanf("%d %d", &ci2, &cf2);
    }

    li2--;
    lf2--;
    ci2--;
    cf2--;

    cont_ponto = contabilizaOcorrencias(regiao, '.', li2, lf2, ci2, cf2);
    cont_g = contabilizaOcorrencias(regiao, 'G', li2, lf2, ci2, cf2);
    cont_f = contabilizaOcorrencias(regiao, 'F', li2, lf2, ci2, cf2);
    cont_a = contabilizaOcorrencias(regiao, 'A', li2, lf2, ci2, cf2);
    cont_s = contabilizaOcorrencias(regiao, 'S', li2, lf2, ci2, cf2);
    cont_t = contabilizaOcorrencias(regiao, 'T', li2, lf2, ci2, cf2);

    geraRelatorio(cont_ponto, cont_g, cont_f, cont_a, cont_s, cont_t);
    localizaMaiorRisco(regiao, li2, lf2, ci2, cf2);

    comparaRegioes(regiao, lin, col, li, lf, ci, cf, li2, lf2, ci2, cf2);

    return 0;
}
