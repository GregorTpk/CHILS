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
    clique_t c;     // Idx of clique
    vtx_t mi;        // Idx of member of clique
} CliqueIterator;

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

typedef struct
{
    hypergraph* hg;
    const vtx_t u;
    clique_t heap_size;
    CliqueIterator* heap;
} NHIterStateHypergraph;

inline vtx_t heap_key(const hypergraph* hg, const CliqueIterator* c_it) {
    return hg->VpC[hg->C[c_it->c] + c_it->mi];
}
inline void heap_swap(CliqueIterator* heap, const long long i, const long long j) {
    clique_t temp_c = heap[i].c;
    vtx_t temp_mi = heap[i].mi;
    heap[i].c = heap[j].c;
    heap[i].mi = heap[j].mi;
    heap[j].c = temp_c;
    heap[j].mi = temp_mi;
}
inline long long heap_parent(const long long i) {
    return (i - 1)/2;
}
inline long long heap_left(const long long i) {
    return 2*i + 1;
}
inline long long heap_right(const long long i) {
    return 2*i + 2;
}
static inline void heap_heapify(const hypergraph* hg, CliqueIterator* heap, clique_t heap_size, clique_t ci) {
    do {
        // printf("\theapify at %lld\n", ci);
        clique_t min = ci;
        vtx_t key = heap_key(hg, &heap[ci]);
        long long child = heap_left(ci);
        // printf("\tcheck left\n");
        if (child < heap_size && heap_key(hg, &heap[child]) < key) {
            // printf("\tleft swap\n");
            min = child;
            key = heap_key(hg, &heap[child]);
        }
        child = heap_right(ci);
        // printf("\tcheck right\n");
        if (child < heap_size && heap_key(hg, &heap[child]) < key) {
            // printf("\tright swap\n");
            min = child;
            key = heap_key(hg, &heap[child]);
        }
        if (min == ci) {
            // printf("\tno swap\n");
            break;
        }
        heap_swap(heap, ci, min);
        ci = min;
    } while (1);
}

static inline NHIterStateHypergraph init_nh_iter_hypergraph(hypergraph* hg, const vtx_t u) {
    clique_t c_count = hg->V[u + 1] - hg->V[u];
    CliqueIterator* heap = hg->heap + (hg->max_c_per_v * (hg->heap_idx++)); // TODO very crude memory handling...
    // Build heap
    for (clique_t ci = 0; ci < c_count; ci++) {
        vtx_t mi;
        if (hg->VpC[hg->C[hg->CpV[hg->V[u] + ci]]] == u) { // assumes that clique size is > 1!
            mi = 1;
        } else {
            mi = 0;
        }
        heap[ci] = (CliqueIterator){.c = hg->CpV[hg->V[u] + ci], .mi = mi};
    }
    // printf("Heap before heapify\n");
    for (long long i = 0; i < c_count; i++) {
        // printf("(%lld, %d) ", heap[i].c, heap[i].mi);
    }
    // printf("\n");
    for (clique_t ci = c_count/2 - 1; ci >= 0; ci--) {
        // printf("build at %lld\n", ci);
        // Heapify
        heap_heapify(hg, heap, c_count, ci);
    }
    return (NHIterStateHypergraph){.hg = hg, .u = u, .heap_size = c_count, .heap = heap};
}

static inline char continue_nh_iter_hypergraph(const NHIterStateHypergraph* state) {
    return state->heap_size > 0;
    // return state->heap[0].mi < state->hg->C[state->heap[0].c + 1] - state->hg->C[state->heap[0].c];
}

static inline vtx_t get_nh_iter_hypergraph(NHIterStateHypergraph* state) {
    return state->hg->VpC[state->hg->C[state->heap[0].c] + state->heap[0].mi];
}

static inline void incr_nh_iter_hypergraph(NHIterStateHypergraph* state) {
    vtx_t prev_v = get_nh_iter_hypergraph(state);

    do {
        state->heap_size--;
        // if (state->heap_size > 0) {
        heap_swap(state->heap, 0, state->heap_size);
        heap_heapify(state->hg, state->heap, state->heap_size, 0);

        CliqueIterator* c_it = state->heap + state->heap_size;

        c_it->mi++;
        if (c_it->mi < state->hg->C[c_it->c + 1] - state->hg->C[c_it->c]) {
            // Clique not exhausted, reinsert
            clique_t ci = state->heap_size;
            state->heap_size++;
            clique_t parent = heap_parent(ci);
            while (ci > 0 && heap_key(state->hg, state->heap + parent) > heap_key(state->hg, state->heap + ci)) {
                heap_swap(state->heap, ci, parent);
                ci = parent;
                parent = heap_parent(ci);
            }
        }
        // }
    } while (continue_nh_iter_hypergraph(state) && (get_nh_iter_hypergraph(state) == state->u || get_nh_iter_hypergraph(state) == prev_v));
}

static inline void cleanup_nh_iter_hypergraph(NHIterStateHypergraph* state) {
    state->hg->heap_idx--;
}
