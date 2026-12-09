#pragma once

#ifdef GRAPH_TYPE_GRAPH
typedef graph graph_t;
typedef NHIterStateGraph NHIterState;
#endif

#ifdef GRAPH_TYPE_HYPERGRAPH
typedef hypergraph graph_t;
typedef NHIterStateHypergraph NHIterState;
#endif