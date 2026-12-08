#pragma once

#ifdef GRAPH_TYPE_GRAPH

typedef graph graph_t;
typedef NHIterStateGraph NHIterState;

#define init_nh_iter(ARG_G, ARG_U) init_nh_iter_graph(ARG_G, ARG_U)

#define continue_nh_iter(ARG_STATE) continue_nh_iter_graph(ARG_STATE)

#define incr_nh_iter(ARG_STATE) incr_nh_iter_graph(ARG_STATE)

#define get_nh_iter(ARG_STATE) get_nh_iter_graph(ARG_STATE)

#define cleanup_nh_iter(ARG_STATE)  

#endif

#ifdef GRAPH_TYPE_HYPERGRAPH

typedef hypergraph graph_t;
typedef NHIterStateHypergraph NHIterState;

#define init_nh_iter(ARG_G, ARG_U) init_nh_iter_hypergraph(ARG_G, ARG_U)

#define continue_nh_iter(ARG_STATE) continue_nh_iter_hypergraph(ARG_STATE)

#define incr_nh_iter(ARG_STATE) incr_nh_iter_hypergraph(ARG_STATE)

#define get_nh_iter(ARG_STATE) get_nh_iter_hypergraph(ARG_STATE)

#define cleanup_nh_iter(ARG_STATE) cleanup_nh_iter_hypergraph(ARG_STATE)

#endif