/*  Ficheiro Tasks.c:
    Implementa funções para processar as tarefas.
*/

#include <ctype.h>
#include <stdio.h>
#include <string.h>
#include "task.h"
#include "Task3Task4.h"
#include "task5.h"
#include "task.6h"

/* verifica se uma linha contém apenas uma palavra
    não tenho a certeza se é necessário mas depois
    tiramos se necessário.
    Se for, também temos de fazer para as outras tasks que não recebem argumentos */
static int linha_tem_uma_palavra(const char *linha)
{
    char primeira[32];
    char segunda[32];

    return sscanf(linha, " %31s %31s",
                  primeira, segunda) == 1;
}

static void escrever_invalida(FILE *out,
                              const char *linha)
{
    size_t n = strlen(linha);

    while (n > 0 && isspace((unsigned char)linha[n - 1]))
        n--;

    fprintf(out, "%.*s -2\n\n", (int)n, linha);
}

int processar_quests(FILE *f_quests,
                     FILE *f_results,
                     const Rede *rede,
                     const Posicao *cidades)
{
    char linha[1024];

    ArvoreMST arvore = {0};

    int arvore_tentada = 0;
    int arvore_valida = 0;

    if (!f_quests || !f_results || !rede || !cidades)
        return 0;

    while (fgets(linha, sizeof(linha), f_quests) != NULL) {
        char original[sizeof(linha)];
        strcpy(original, linha);

        size_t nlinha = strlen(linha);

        while (nlinha > 0 &&
               (linha[nlinha - 1] == '\n' ||
                linha[nlinha - 1] == '\r')) {
            linha[--nlinha] = '\0';
        }

        int so_espacos = 1;

        for (size_t i = 0; linha[i]; i++) {
            if (!isspace((unsigned char)linha[i])) {
                so_espacos = 0;
                break;
            }
        }

        if (so_espacos)
            continue;

        char tarefa[32], extra[32];
        int referencia = 0;

        int n = sscanf(linha, " %31s %d %31s",
                       tarefa, &referencia, extra);

        if (n == 1 && strcmp(tarefa, "Task1") == 0) {
            fprintf(f_results, "Task1 %d\n\n",
                    rede->num_clusters);

        } else if (n == 1 &&
                   strcmp(tarefa, "Task2") == 0) {

            fprintf(f_results, "Task2 %d\n",
                    rede->num_clusters);

            for (int k = 0; k < rede->num_clusters; k++) {
                fputs("Cluster:", f_results);

                for (int j = 0;
                     j < rede->cluster_sizes[k]; j++) {
                    fprintf(f_results, " %d",
                            rede->clusters[k][j]);
                }

                fputc('\n', f_results);
            }

            fputc('\n', f_results);

        } else if (n == 2 &&
                   strcmp(tarefa, "Task3") == 0) {

            fprintf(f_results, "Task3 %d %d\n\n",
                    referencia,
                    Task3(referencia, rede, cidades));

        } else if (n == 2 &&
                   strcmp(tarefa, "Task4") == 0) {

            fprintf(f_results, "Task4 %d %d\n\n",
                    referencia,
                    Task4(referencia, rede, cidades));

        } else if (strcmp(tarefa, "Task5") == 0 &&
                   linha_tem_uma_palavra(linha)) {

            /* Construir a árvore apenas na primeira ocorrência da Task5 */
            if (!arvore_tentada) {

                arvore_tentada = 1;

                arvore_valida = construir_arvore_prim(
                    rede,
                    cidades,
                    &arvore
                );
            }

            /* Se não foi possível construir a árvore, interrompe */
            if (!arvore_valida) {

                libertar_arvore_mst(&arvore);

                return 0;
            }

            /* Escrever o resultado da Task5 */
            escrever_task5(f_results, &arvore);

        } else {
            escrever_invalida(f_results, original);
        }

    }
    libertar_arvore_mst(&arvore);

    return !ferror(f_quests) && !ferror(f_results);


             else if (strcmp(tarefa, "Task5") == 0 &&
                   linha_tem_uma_palavra(linha)) {

            /* Construir a árvore apenas na primeira ocorrência da Task5 */
            if (!arvore_tentada) {

                arvore_tentada = 1;

                arvore_valida = construir_arvore_prim(
                    rede,
                    cidades,
                    &arvore
                );
            }
            if (!arvore_valida) {

                libertar_arvore_mst(&arvore);

                return 0;
            escrever_task5(f_results, &arvore);
            }
             else if (n == 2 &&
                   strcmp(tarefa, "Task6") == 0) {

            /*
             * Verificar se a cidade inicial existe.
             */
            if (referencia < 1 || referencia > rede->C) {

                escrever_invalida(f_results, original);

            } else {

                /*
                 * Construir a árvore caso ainda não exista.
                 *
                 * Se a Task5 já tiver sido executada,
                 * reutilizamos a mesma árvore.
                 */
                if (!arvore_tentada) {

                    arvore_tentada = 1;

                    arvore_valida = construir_arvore_prim(
                        rede,
                        cidades,
                        &arvore
                    );
                }

                /*
                 * Verificar se a árvore foi construída
                 * corretamente.
                 */
                if (!arvore_valida) {

                    libertar_arvore_mst(&arvore);

                    return 0;
                }

                /*
                 * Executar a Task6
                 * A função recebe
                 * - Ficheiro de resultados;
                 * - Árvore de restauro da Task5;
                 * - Coordenadas das cidades;
                 * - Número total de cidades;
                 * - Cidade inicial da rota.
                 */
                if (!escrever_task6(
                        f_results,
                        &arvore,
                        cidades,
                        rede->C,
                        referencia)) {

                    libertar_arvore_mst(&arvore);

                    return 0;
                }
            }

        } else {

            escrever_invalida(f_results, original);
        }
    }


    /*
     * Libertar a árvore de extensão mínima
     * no final do processamento.
     */
    libertar_arvore_mst(&arvore);

    return !ferror(f_quests) && !ferror(f_results);
}