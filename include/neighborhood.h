#pragma once

#include "graph.h"
#include "hypergraph.h"

#define init_nh_iter(g, u) _Generic((g),            \
    graph*: init_nh_iter_graph                      \
)(g, u)

#define continue_nh_iter(state) _Generic((state),   \
    NHIterStateGraph*: continue_nh_iter_graph       \
)(state)

#define incr_nh_iter(state) _Generic((state),       \
    NHIterStateGraph*: incr_nh_iter_graph           \
)(state)

#define get_nh_iter(state) _Generic((state),        \
    NHIterStateGraph*: get_nh_iter_graph            \
)(state)

#define cleanup_nh_iter(state) _Generic((state),    \
    NHIterStateGraph*: cleanup_nh_iter_graph        \
)(state)
