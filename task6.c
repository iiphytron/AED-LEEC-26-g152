/*
 *
 * A Task6 tem de encontrar uma rota que:
 *
 * 1. Comece na cidade indicada pelo utilizador.
 * 2. Percorra todas as ligações de restauro da Task5.
 * 3. Regresse à cidade inicial.
 * 4. Minimize a distância adicional percorrida.
 *
 *
 * ESTRATÉGIA
 * ----------
 *
 * Utilizamos:
 *
 * - DFS (Depth First Search);
 * - Backtracking;
 * - Branch and Bound.
 *
 * Em cada nível da DFS escolhemos uma ligação de
 * restauro ainda não percorrida.
 *
 * Cada ligação pode ser executada em duas orientações:
 *
 *      cidade1 -> cidade2
 *      cidade2 -> cidade1
 *
 * Antes de executar a ligação, a equipa desloca-se
 * da cidade atual até à cidade de entrada.
 *
 * Essa deslocação é acrescentada à distância adicional.
 *
 * Quando todas as ligações tiverem sido percorridas,
 * calculamos a distância de regresso à cidade inicial.
 *
 * Se o percurso for melhor do que o melhor encontrado
 * até ao momento, guardamos uma cópia da solução.
 *
 *
 * BRANCH AND BOUND
 * ----------------
 *
 * Eliminamos um ramo quando a distância adicional
 * já acumulada é igual ou superior à melhor solução
 * completa conhecida.
 *
 * Como as distâncias são não negativas, esse ramo
 * não poderá produzir uma solução melhor.
 *
 *
 * COMPLEXIDADE
 * ------------
 *
 * Sendo K o número de ligações de restauro:
 *
 * Número máximo de ordens: K!
 *
 * Número máximo de orientações: 2^K
 *
 * Como percorremos a lista de ligações em cada chamada,
 * a complexidade temporal no pior caso é:
 *
 *      O(K * K! * 2^K)
 *
 * A memória auxiliar é O(K).
 */

#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <float.h>
#include <stdint.h>

#include "task6.h"


/*
 * Estrutura privada que guarda o estado da pesquisa.
 *
 * Não é necessário colocar esta estrutura no header,
 * porque só é utilizada internamente neste ficheiro.
 */
typedef struct {

    /* Ligações obrigatórias calculadas pela Task5. */
    const ArvoreMST *arvore;

    /* Coordenadas das cidades, indexadas pelo identificador. */
    const Posicao *cidades;

    /* Número total de cidades. */
    int numero_cidades;

    /* Cidade onde a equipa começa e termina. */
    int cidade_inicial;

    /*
     * Vetor que indica se cada ligação de restauro
     * já foi percorrida.
     *
     * 0 = ainda não foi percorrida
     * 1 = já foi percorrida
     */
    int *visitada;

    /* Percurso que está atualmente a ser explorado. */
    int *percurso_atual;

    size_t tamanho_percurso_atual;

    /* Melhor percurso encontrado até ao momento. */
    int *melhor_percurso;

    size_t tamanho_melhor_percurso;

    /* Menor distância adicional encontrada. */
    double melhor_distancia_adicional;

} ContextoDFS6;


/*
 * Calcula a distância euclidiana entre duas cidades.
 *
 * O vetor Posicao é indexado diretamente pelo ID:
 *
 *      cidades[1]
 *      cidades[2]
 *      ...
 *      cidades[C]
 *
 * Esta convenção corresponde à implementação existente
 * no módulo position.c.
 */
static double distancia_entre_cidades(
    const Posicao *cidades,
    int cidade_a,
    int cidade_b)
{
    double dx = (double)cidades[cidade_a].x
              - (double)cidades[cidade_b].x;

    double dy = (double)cidades[cidade_a].y
              - (double)cidades[cidade_b].y;

    return sqrt(dx * dx + dy * dy);
}


/*
 * Guarda o percurso atual como a melhor solução.
 *
 * É necessária uma cópia porque, depois de regressar
 * da chamada recursiva, o backtracking vai alterar
 * o percurso atual.
 */
static void guardar_melhor_solucao(
    ContextoDFS6 *ctx,
    double distancia_adicional)
{
    ctx->melhor_distancia_adicional =
        distancia_adicional;

    ctx->tamanho_melhor_percurso =
        ctx->tamanho_percurso_atual;

    for (size_t i = 0;
         i < ctx->tamanho_percurso_atual;
         i++) {

        ctx->melhor_percurso[i] =
            ctx->percurso_atual[i];
    }
}


/*
 * Pesquisa em profundidade de todas as ordens
 * e orientações possíveis das ligações de restauro.
 *
 * cidade_atual:
 *      Última cidade alcançada no percurso parcial.
 *
 * numero_ligacoes_visitadas:
 *      Número de ligações de restauro já executadas.
 *
 * distancia_adicional:
 *      Soma das distâncias de transição percorridas.
 *
 * IMPORTANTE:
 *
 * Não incluímos aqui o comprimento das ligações
 * de restauro, porque esse valor já foi contabilizado
 * pela Task5.
 */
static void dfs_task6(
    ContextoDFS6 *ctx,
    int cidade_atual,
    int numero_ligacoes_visitadas,
    double distancia_adicional)
{
    int k = ctx->arvore->num_ligacoes;


    /*
     * PODA BRANCH AND BOUND
     *
     * Se a distância parcial já for igual ou superior
     * à melhor distância completa conhecida, não vale
     * a pena continuar a explorar este ramo.
     *
     * Qualquer deslocação futura tem distância
     * não negativa.
     */
    if (distancia_adicional >=
        ctx->melhor_distancia_adicional) {

        return;
    }


    /*
     * CASO TERMINAL
     *
     * Todas as ligações de restauro já foram percorridas.
     *
     * Falta regressar à cidade inicial.
     *
     * Esta deslocação também é contabilizada
     * como distância adicional.
     */
    if (numero_ligacoes_visitadas == k) {

        double distancia_regresso =
            distancia_entre_cidades(
                ctx->cidades,
                cidade_atual,
                ctx->cidade_inicial
            );

        double distancia_total =
            distancia_adicional + distancia_regresso;


        /*
         * Verificar se encontrámos uma solução melhor.
         */
        if (distancia_total <
            ctx->melhor_distancia_adicional) {

            size_t tamanho_anterior =
                ctx->tamanho_percurso_atual;


            /*
             * Acrescentar a cidade inicial ao percurso
             * para representar explicitamente o regresso.
             */
            if (cidade_atual != ctx->cidade_inicial) {

                ctx->percurso_atual[
                    ctx->tamanho_percurso_atual++
                ] = ctx->cidade_inicial;
            }


            /*
             * Guardar a nova melhor solução.
             */
            guardar_melhor_solucao(
                ctx,
                distancia_total
            );


            /*
             * Repor o tamanho anterior do percurso.
             *
             * Esta operação é importante para o
             * funcionamento correto do backtracking.
             */
            ctx->tamanho_percurso_atual =
                tamanho_anterior;
        }

        return;
    }


    /*
     * Experimentar todas as ligações de restauro
     * que ainda não foram utilizadas.
     */
    for (int i = 0; i < k; i++) {

        const LigacaoMST *ligacao;


        /*
         * Se a ligação já foi percorrida,
         * passamos à seguinte.
         */
        if (ctx->visitada[i]) {
            continue;
        }


        ligacao = &ctx->arvore->ligacoes[i];


        /*
         * Experimentar as duas orientações possíveis.
         *
         * Orientação 0:
         *      cidade1 -> cidade2
         *
         * Orientação 1:
         *      cidade2 -> cidade1
         */
        for (int orientacao = 0;
             orientacao < 2;
             orientacao++) {

            int cidade_entrada;
            int cidade_saida;

            double distancia_transicao;
            double nova_distancia_adicional;

            size_t tamanho_anterior;


            /*
             * Determinar a orientação da ligação.
             */
            if (orientacao == 0) {

                cidade_entrada = ligacao->cidade1;
                cidade_saida = ligacao->cidade2;

            } else {

                cidade_entrada = ligacao->cidade2;
                cidade_saida = ligacao->cidade1;
            }


            /*
             * Calcular a distância entre a cidade atual
             * e a cidade de entrada da próxima ligação.
             *
             * Esta é uma deslocação de transição.
             */
            distancia_transicao =
                distancia_entre_cidades(
                    ctx->cidades,
                    cidade_atual,
                    cidade_entrada
                );


            /*
             * Atualizar a distância adicional.
             */
            nova_distancia_adicional =
                distancia_adicional + distancia_transicao;


            /*
             * Segunda poda Branch and Bound.
             *
             * Se apenas a transição até à próxima
             * ligação já não permitir melhorar a solução,
             * saltamos esta possibilidade.
             */
            if (nova_distancia_adicional >=
                ctx->melhor_distancia_adicional) {

                continue;
            }


            /*
             * Guardar o tamanho atual do percurso.
             *
             * Será utilizado posteriormente
             * para desfazer a escolha.
             */
            tamanho_anterior =
                ctx->tamanho_percurso_atual;


            /*
             * REGISTAR A TRANSIÇÃO
             *
             * Se já estivermos na cidade de entrada,
             * não precisamos de acrescentar um passo
             * redundante da cidade para ela própria.
             */
            if (cidade_atual != cidade_entrada) {

                ctx->percurso_atual[
                    ctx->tamanho_percurso_atual++
                ] = cidade_entrada;
            }


            /*
             * REGISTAR O RESTAURO
             *
             * Acrescentar a cidade de saída da ligação.
             *
             * Este passo tem obrigatoriamente de aparecer
             * no percurso, porque representa uma ligação
             * que tem de ser restaurada.
             */
            ctx->percurso_atual[
                ctx->tamanho_percurso_atual++
            ] = cidade_saida;


            /*
             * Marcar a ligação como utilizada.
             */
            ctx->visitada[i] = 1;


            /*
             * Continuar a pesquisa a partir da cidade
             * de saída da ligação.
             */
            dfs_task6(
                ctx,
                cidade_saida,
                numero_ligacoes_visitadas + 1,
                nova_distancia_adicional
            );


            /*
             * BACKTRACKING
             *
             * Desfazer a escolha atual.
             *
             * 1. Desmarcar a ligação.
             * 2. Repor o tamanho do percurso.
             *
             * Assim podemos experimentar outra ligação
             * ou a orientação inversa.
             */
            ctx->visitada[i] = 0;

            ctx->tamanho_percurso_atual =
                tamanho_anterior;
        }
    }
}


/*
 * FUNÇÃO PÚBLICA DA TASK6
 *
 * Esta função:
 *
 * 1. Valida os argumentos.
 * 2. Reserva a memória necessária.
 * 3. Inicializa o contexto da pesquisa.
 * 4. Executa a DFS.
 * 5. Escreve a melhor rota encontrada.
 * 6. Liberta toda a memória reservada.
 */
int escrever_task6(
    FILE *saida,
    const ArvoreMST *arvore,
    const Posicao *cidades,
    int numero_cidades,
    int cidade_inicial)
{
    ContextoDFS6 ctx;

    size_t capacidade_percurso;

    int k;


    /*
     * VALIDAÇÃO DOS ARGUMENTOS
     */
    if (saida == NULL ||
        arvore == NULL ||
        cidades == NULL ||
        numero_cidades <= 0 ||
        cidade_inicial < 1 ||
        cidade_inicial > numero_cidades ||
        arvore->num_ligacoes < 0) {

        return 0;
    }


    k = arvore->num_ligacoes;


    /*
     * Se existem ligações, o vetor que as contém
     * também tem de existir.
     */
    if (k > 0 && arvore->ligacoes == NULL) {
        return 0;
    }


    /*
     * Validar os identificadores das cidades
     * presentes nas ligações de restauro.
     */
    for (int i = 0; i < k; i++) {

        int a = arvore->ligacoes[i].cidade1;
        int b = arvore->ligacoes[i].cidade2;


        /*
         * As duas cidades têm de existir
         * e têm de ser diferentes.
         */
        if (a < 1 || a > numero_cidades ||
            b < 1 || b > numero_cidades ||
            a == b) {

            return 0;
        }
    }


    /*
     * RESERVA DO PERCURSO
     *
     * Capacidade máxima:
     *
     *      2*K + 2 inteiros
     *
     * Explicação:
     *
     * - Uma cidade inicial;
     * - Até duas cidades por ligação:
     *   entrada e saída;
     * - Uma cidade inicial no final, para representar
     *   o regresso.
     *
     * Verificamos previamente se o cálculo da dimensão
     * pode provocar overflow.
     */
    if ((size_t)k >
        (SIZE_MAX / sizeof(int) - 2) / 2) {

        return 0;
    }


    capacidade_percurso =
        2 * (size_t)k + 2;


    /*
     * INICIALIZAÇÃO DO CONTEXTO
     */
    ctx.arvore = arvore;

    ctx.cidades = cidades;

    ctx.numero_cidades = numero_cidades;

    ctx.cidade_inicial = cidade_inicial;


    ctx.visitada = NULL;

    ctx.percurso_atual = NULL;

    ctx.melhor_percurso = NULL;


    ctx.tamanho_percurso_atual = 1;

    ctx.tamanho_melhor_percurso = 0;


    /*
     * Inicialmente ainda não existe uma solução.
     *
     * Por isso, utilizamos DBL_MAX como melhor distância.
     */
    ctx.melhor_distancia_adicional = DBL_MAX;


    /*
     * ALOCAÇÃO DE MEMÓRIA
     *
     * Vetor visitada:
     *      Guarda o estado de utilização das ligações.
     *
     * percurso_atual:
     *      Guarda o ramo que está a ser explorado.
     *
     * melhor_percurso:
     *      Guarda a melhor solução encontrada.
     */
    if (k > 0) {

        ctx.visitada =
            calloc((size_t)k, sizeof(int));
    }


    ctx.percurso_atual =
        malloc(capacidade_percurso * sizeof(int));

    ctx.melhor_percurso =
        malloc(capacidade_percurso * sizeof(int));


    /*
     * Verificar se todas as alocações tiveram sucesso.
     *
     * Se alguma falhar, libertamos imediatamente
     * a memória que já tenha sido reservada.
     */
    if ((k > 0 && ctx.visitada == NULL) ||
        ctx.percurso_atual == NULL ||
        ctx.melhor_percurso == NULL) {

        free(ctx.visitada);

        free(ctx.percurso_atual);

        free(ctx.melhor_percurso);

        return 0;
    }


    /*
     * A rota começa obrigatoriamente
     * na cidade indicada pelo utilizador.
     */
    ctx.percurso_atual[0] = cidade_inicial;


    /*
     * INICIAR A DFS
     *
     * Começamos:
     *
     * - Na cidade inicial;
     * - Com zero ligações percorridas;
     * - Com distância adicional igual a zero.
     *
     * Se não existirem ligações (K == 0), a função
     * entra imediatamente no caso terminal.
     */
    dfs_task6(
        &ctx,
        cidade_inicial,
        0,
        0.0
    );


    /*
     * Verificar se foi encontrada alguma solução.
     *
     * Com coordenadas válidas e uma árvore válida,
     * existe sempre uma rota possível.
     */
    if (ctx.tamanho_melhor_percurso == 0) {

        free(ctx.visitada);

        free(ctx.percurso_atual);

        free(ctx.melhor_percurso);

        return 0;
    }


    /*
     * ESCREVER O RESULTADO
     *
     * A primeira linha contém apenas a distância
     * adicional, sem incluir o custo dos cabos.
     *
     * O custo das ligações de restauro já foi
     * contabilizado pela Task5.
     */
    fprintf(
        saida,
        "Task6 %.2f\n",
        ctx.melhor_distancia_adicional
    );


    /*
     * Escrever todos os passos da rota pela ordem
     * efetiva de passagem pelas cidades.
     *
     * Inclui:
     *
     * - Transições entre ligações de restauro;
     * - Ligações de restauro propriamente ditas.
     *
     * A distância de cada passo é calculada através
     * das coordenadas das duas cidades consecutivas.
     */
    for (size_t i = 1;
         i < ctx.tamanho_melhor_percurso;
         i++) {

        int origem =
            ctx.melhor_percurso[i - 1];

        int destino =
            ctx.melhor_percurso[i];

        double distancia =
            distancia_entre_cidades(
                ctx.cidades,
                origem,
                destino
            );


        fprintf(
            saida,
            "%d %d %.2f\n",
            origem,
            destino,
            distancia
        );
    }


    /*
     * Linha em branco para separar esta tarefa
     * das restantes tarefas no ficheiro .results.
     */
    fputc('\n', saida);


    free(ctx.visitada);

    free(ctx.percurso_atual);

    free(ctx.melhor_percurso);


    /* Verificar se ocorreu algum erro de escrita.*/
    return !ferror(saida);
}