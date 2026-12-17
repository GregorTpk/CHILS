#pragma once

#include <stdio.h>
#include <signal.h>
#include <limits.h>

#define GRAPH_ID_HYPERGRAPH 2

extern volatile sig_atomic_t keep_running;

typedef int vtx_t;
typedef long long edge_t;
typedef long long clique_t;
typedef long long member_t;
const static vtx_t VTX_T_MAX = INT_MAX;

#ifdef NH_HYPERGRAPH_TYPE_HEAP
typedef struct {
    clique_t c;     // Idx of clique
    vtx_t mi;        // Idx of member of clique
} CliqueIterator;
#endif

#ifdef NH_HYPERGRAPH_TYPE_K_POINTER_SCAN
typedef vtx_t CliqueIterator;
#endif

typedef struct {
    vtx_t n;        // Number of vertices
    edge_t m;       // Number of edges
    clique_t C_count;
    member_t total_memberships;
    member_t *V;    // Clique-array pointers
    member_t *C;    // Member-array pointers
    clique_t *CpV;
    vtx_t *VpC;

    long long *W;   // Vertex weights

    vtx_t* degrees;

    clique_t max_c_per_v;

    CliqueIterator* heap;
    int heap_idx;
} hypergraph;

void hypergraph_init(hypergraph* hg);

hypergraph *hypergraph_parse(FILE *f);

void hypergraph_store(FILE *f, hypergraph *hg);

void hypergraph_free(hypergraph *hg);

int hypergraph_validate(hypergraph *hg);

hypergraph *hypergraph_subgraph(hypergraph *hg, int *Mask, int *RM);

// Should be called inside parallel region
void hypergraph_subgraph_par(hypergraph *hg, hypergraph *shg, int *Mask, int *RM, int *FM, long long *S1, long long *S2);

static inline int degree_hypergraph(hypergraph *hg, int u) {
    return hg->degrees[u];
}

#ifdef NH_HYPERGRAPH_TYPE_HEAP
#include "neighborhood_hypergraph_heap.h"
#endif

#ifdef NH_HYPERGRAPH_TYPE_K_POINTER_SCAN
#include "neighborhood_hypergraph_k_pointer_scan.h"
#endif