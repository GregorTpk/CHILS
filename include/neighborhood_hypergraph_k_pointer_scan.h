
typedef struct
{
    hypergraph* hg;
    const vtx_t u;
    vtx_t v;
    // clique_t heap_size;
    CliqueIterator* heap;
} NHIterStateHypergraph;

static inline NHIterStateHypergraph init_nh_iter_hypergraph(hypergraph* hg, const vtx_t u) {
    CliqueIterator* heap = hg->heap + (hg->max_c_per_v * (hg->heap_idx++)); // TODO very crude memory handling...
    for (clique_t ci = 0; ci < hg->V[u+1] - hg->V[u]; ci++) {
        heap[ci] = 0;
    }
    return (NHIterStateHypergraph){.hg = hg, .u = u, .v = -1, .heap = heap};
}

static inline char continue_nh_iter_hypergraph(const NHIterStateHypergraph* state) {
    vtx_t u = state->u;
    CliqueIterator* heap = state->heap;
    const hypergraph *hg = state->hg;
    for (clique_t ci = 0; ci < hg->V[u + 1] - hg->V[u]; ci++) {
        clique_t c = hg->CpV[hg->V[u] + ci];
        if (heap[ci] < hg->C[c+1] - hg->C[c]) {
            return 1;
        }
    }
    return 0;
}

static inline void incr_nh_iter_hypergraph(NHIterStateHypergraph* state);

static inline vtx_t get_nh_iter_hypergraph(NHIterStateHypergraph* state) {
    if (state->v == -1) {
        incr_nh_iter_hypergraph(state);
    }
    return state->v;
}

static inline void incr_nh_iter_hypergraph(NHIterStateHypergraph* state) {
    const vtx_t u = state->u;
    const vtx_t v = state->v;
    CliqueIterator* heap = state->heap;
    const hypergraph *hg = state->hg;
    vtx_t nxt_v = VTX_T_MAX;
    for (clique_t ci = 0; ci < hg->V[u + 1] - hg->V[u]; ci++) {
        clique_t c = hg->CpV[hg->V[u] + ci];
        vtx_t w = hg->VpC[hg->C[c] + heap[ci]];
        while (heap[ci] < hg->C[c+1] - hg->C[c] && (w == u || w == v)) {
            heap[ci]++;
            w = hg->VpC[hg->C[c] + heap[ci]];
        }
        if (heap[ci] < hg->C[c+1] - hg->C[c] && w < nxt_v) {
            nxt_v = w;
        }
    }
    state->v = nxt_v;
}

static inline void cleanup_nh_iter_hypergraph(NHIterStateHypergraph* state) {
    state->hg->heap_idx--;
}