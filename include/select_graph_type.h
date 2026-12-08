#pragma once

#ifdef GRAPH_TYPE_GRAPH

#define init_nh_iter(ARG_G, ARG_U) init_nh_iter_graph(ARG_G, ARG_U)

typedef NHIterStateGraph NHIterState;

#define continue_nh_iter(ARG_STATE) continue_nh_iter_graph(ARG_STATE)

#define incr_nh_iter(ARG_STATE) incr_nh_iter_graph(ARG_STATE)

#define get_nh_iter(ARG_STATE) get_nh_iter_graph(ARG_STATE)

#define cleanup_nh_iter(ARG_STATE)  

#endif