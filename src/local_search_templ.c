#include <stdlib.h>
#include <limits.h>
#include <assert.h>
#include <omp.h>

#include <stdio.h>

// #ifndef LOCAL_SEARCH_GRAPH_NAME
// #define LOCAL_SEARCH_GRAPH_NAME graph
// #endif

#define MAX_GUESS 128
#define MAX_TWO_ONE_DEGREE (1 << 8)
#define AAP_LIMIT (1 << 19)
#define DEFAULT_QUEUE_SIZE 32

#define PASTE_INNER(a, b) a ## b
#define PASTE(a, b) PASTE_INNER(a, b)
#define LOCAL_SEARCH_METHOD(method_name) PASTE(LOCAL_SEARCH_GRAPH_NAME, method_name)

// Define local_search methods for graph type `LOCAL_SEARCH_GRAPH_NAME` and paste the class name in front of method names

// Implementations

local_search * LOCAL_SEARCH_METHOD(_local_search_init) (LOCAL_SEARCH_GRAPH_NAME *g, unsigned int seed)
{
    #if LOCAL_SEARCH_GRAPH_ID == GRAPH_ID_GRAPH
        printf("local_search_init for graph\n");
    #endif
    #if LOCAL_SEARCH_GRAPH_ID == GRAPH_ID_HYPERGRAPH
        printf("local_search_init for hypergraph\n");
    #endif

    local_search *ls = malloc(sizeof(local_search));

    ls->independent_set = malloc(sizeof(int) * g->n);

    ls->queue = malloc(sizeof(int) * g->n);
    ls->in_queue = malloc(sizeof(int) * g->n);
    ls->prev_queue = malloc(sizeof(int) * g->n);
    ls->in_prev_queue = malloc(sizeof(int) * g->n);

    ls->max_queue = DEFAULT_QUEUE_SIZE;
    ls->adjacent_weight = malloc(sizeof(long long) * g->n);
    ls->tabu = malloc(sizeof(int) * g->n);
    ls->tightness = malloc(sizeof(int) * g->n);
    ls->temp = malloc(sizeof(int) * g->n * 2);
    ls->mask = malloc(sizeof(int) * g->n);

    ls->log_alloc = g->n;
    ls->log = malloc(sizeof(int) * ls->log_alloc);

    ls->seed = seed;

    local_search_reset(g, ls);

    return ls;
}

void LOCAL_SEARCH_METHOD(_local_search_reset) (LOCAL_SEARCH_GRAPH_NAME *g, local_search *ls) // used on d_core
{
    ls->cost = 0;
    ls->size = 0;
    ls->time = 0.0;
    ls->time_ref = omp_get_wtime();

    ls->queue_count = g->n;

    ls->log_count = 0;
    ls->log_enabled = 0;

    for (int u = 0; u < g->n; u++)
    {
        ls->independent_set[u] = 0;
        ls->queue[u] = u;
        ls->in_queue[u] = 1;
        ls->prev_queue[u] = 0;
        ls->in_prev_queue[u] = 0;

        ls->adjacent_weight[u] = 0;
        ls->tabu[u] = 0;
        ls->tightness[u] = 0;
        ls->temp[u] = 0;
        ls->mask[u] = 0;
    }
}

#undef PASTE_INNER
#undef PASTE
#undef LOCAL_SEARCH_METHOD