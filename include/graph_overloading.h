#pragma once

#include "graph.h"
#include "hypergraph.h"

#define degree(g, u) _Generic((g),                          \
    graph*: degree_graph,                                   \
    hypergraph*: degree_hypergraph                          \
)(g, u)                                                     \

#define init_nh_iter(g, u) _Generic((g),                    \
    graph*: init_nh_iter_graph,                             \
    hypergraph*: init_nh_iter_hypergraph                    \
)(g, u)

#define continue_nh_iter(state) _Generic((state),           \
    NHIterStateGraph*: continue_nh_iter_graph,              \
    NHIterStateHypergraph*: continue_nh_iter_hypergraph     \
)(state)

#define incr_nh_iter(state) _Generic((state),               \
    NHIterStateGraph*: incr_nh_iter_graph,                  \
    NHIterStateHypergraph*: incr_nh_iter_hypergraph         \
)(state)

#define get_nh_iter(state) _Generic((state),                \
    NHIterStateGraph*: get_nh_iter_graph,                   \
    NHIterStateHypergraph*: get_nh_iter_hypergraph          \
)(state)

#define cleanup_nh_iter(state) _Generic((state),            \
    NHIterStateGraph*: cleanup_nh_iter_graph,               \
    NHIterStateHypergraph*: cleanup_nh_iter_hypergraph      \
)(state)
