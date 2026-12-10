#ifndef TASK6_H
#define TASK6_H

#include <stdio.h>
#include "task5.h"
#include "position.h"

/* saida:
 *      Ficheiro onde será escrito o resultado.
 *
 * arvore:
 *      Árvore de extensão mínima produzida pela Task5.
 *
 * cidades:
 *      Vetor com as coordenadas das cidades,
 *      indexado pelo identificador (1..C).
 *
 * numero_cidades:
 *      Número total de cidades.
 *
 * cidade_inicial:
 *      Cidade onde a equipa começa e termina.
 *
 * Formato de saída:
 *
 *      Task6 <distancia_adicional>
 *      <cidade_origem> <cidade_destino> <distancia>
 */
int escrever_task6(FILE *saida,
                   const ArvoreMST *arvore,
                   const Posicao *cidades,
                   int numero_cidades,
                   int cidade_inicial);

#endif /* TASK6_H */