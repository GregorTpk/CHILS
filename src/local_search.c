#include "local_search.h"
#include "neighborhood.h"

#include <stdlib.h>
#include <limits.h>
#include <assert.h>
#include <omp.h>

#define MAX_GUESS 128
#define MAX_TWO_ONE_DEGREE (1 << 8)
#define AAP_LIMIT (1 << 19)
#define DEFAULT_QUEUE_SIZE 32

void local_search_free(local_search *ls)
{
    if (ls == NULL)
        return;

    free(ls->independent_set);

    free(ls->queue);
    free(ls->in_queue);
    free(ls->prev_queue);
    free(ls->in_prev_queue);

    free(ls->adjacent_weight);
    free(ls->tabu);
    free(ls->tightness);
    free(ls->temp);
    free(ls->mask);

    free(ls->log);

    free(ls);
}

static inline void local_search_shuffle(int *list, int n, unsigned int *seed)
{
    for (int i = 0; i < n - 1; i++)
    {
        int j = i + (my_rand_r(seed) % (n - i));
        int t = list[j];
        list[j] = list[i];
        list[i] = t;
    }
}

static inline void local_search_swap(int **a, int **b)
{
    int *t = *a;
    *a = *b;
    *b = t;
}

#define LOCAL_SEARCH_GRAPH_NAME graph
#define LOCAL_SEARCH_GRAPH_ID GRAPH_ID_GRAPH
#include "local_search_templ.c"
#undef LOCAL_SEARCH_GRAPH_NAME
#undef LOCAL_SEARCH_GRAPH_ID
// #define LOCAL_SEARCH_GRAPH_NAME hypergraph
// #define LOCAL_SEARCH_GRAPH_ID GRAPH_ID_HYPERGRAPH
// #include "local_search_templ.c"
// #undef LOCAL_SEARCH_GRAPH_NAME
// #undef LOCAL_SEARCH_GRAPH_ID


#undef MAX_GUESS
#undef MAX_TWO_ONE_DEGREE
#undef AAP_LIMIT
#undef DEFAULT_QUEUE_SIZE
