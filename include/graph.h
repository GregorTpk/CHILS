#pragma once
#include <stdio.h>
#include <signal.h>

#define GRAPH_ID_GRAPH 1

extern volatile sig_atomic_t keep_running;

typedef struct
{
    int n;        // Number of vertices
    long long m;  // Number of edges
    long long *V; // Neighborhood pointers
    int *E;       // Edgelist
    long long *W; // Vertex weights
} graph;

graph *graph_parse(FILE *f);

void graph_store(FILE *f, graph *g);

void graph_free(graph *g);

int graph_validate(graph *g);

graph *graph_subgraph(graph *g, int *Mask, int *RM);

// Should be called inside parallel region
void graph_subgraph_par(graph *g, graph *sg, int *Mask, int *RM, int *FM, long long *S1, long long *S2);

typedef struct
{
    const graph* g;
    const int u;
    long long i;
} NHIterStateGraph;

inline NHIterStateGraph init_nh_iter_graph(graph* g, int u) {
    return (NHIterStateGraph){.g = g, .u = u, .i = g->V[u]};
}

inline char continue_nh_iter_graph(NHIterStateGraph* state) {
    return (char)(state->i < state->g->V[state->u + 1]);
}

inline void incr_nh_iter_graph(NHIterStateGraph* state) {
    state->i++;
}

inline int get_nh_iter_graph(NHIterStateGraph* state) {
    return state->g->E[state->i];
}

// inline void cleanup_nh_iter_graph(NHIterStateGraph* state) {} // Implemented by empty macro

#ifdef GRAPH_TYPE_GRAPH
#include "select_graph_type.h"
#endif