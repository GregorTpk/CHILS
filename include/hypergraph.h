#pragma once

#include <stdio.h>
#include <signal.h>

#define GRAPH_ID_HYPERGRAPH 2

extern volatile sig_atomic_t keep_running;

typedef int vtx_t;
typedef long long edge_t;
typedef long long clique_t;
typedef long long member_t;

typedef struct {
    vtx_t n;        // Number of vertices
    edge_t m;       // Number of edges
    clique_t C_count;
    member_t total_memberships;
    member_t *V;    // Clique-array pointers
    member_t *C;    // Member-array pointers
    clique_t *CpV;
    vtx_t *VpC;

    // int *E;      // Edgelist
    long long *W;   // Vertex weights
} hypergraph;

hypergraph *hypergraph_parse(FILE *f);

void hypergraph_store(FILE *f, hypergraph *hg);

void hypergraph_free(hypergraph *hg);

int hypergraph_validate(hypergraph *hg);

hypergraph *hypergraph_subgraph(hypergraph *hg, int *Mask, int *RM);

// Should be called inside parallel region
void hypergraph_subgraph_par(hypergraph *hg, hypergraph *shg, int *Mask, int *RM, int *FM, long long *S1, long long *S2);

typedef struct
{
    const hypergraph* hg;
    const int u;
    long long i;
} NHIterStateHypergraph;

inline NHIterStateHypergraph init_nh_iter_hypergraph(hypergraph* hg, int u) {
    // return (NHIterStateHypergraph){.hg = hg, .u = u, .i = g->V[u]};
    // TODO
}

inline char continue_nh_iter_hypergraph(NHIterStateHypergraph* state) {
    // TODO
}

inline void incr_nh_iter_hypergraph(NHIterStateHypergraph* state) {
    // TODO
}

inline int get_nh_iter_hypergraph(NHIterStateHypergraph* state) {
    // TODO
}

inline void cleanup_nh_iter_hypergraph(NHIterStateHypergraph* state) {
    // TODO
}

#ifdef GRAPH_TYPE_HYPERGRAPH
#include "select_graph_type.h"
#endif