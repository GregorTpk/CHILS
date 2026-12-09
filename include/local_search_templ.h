
#define PASTE_INNER(a, b) a ## b
#define PASTE(a, b) PASTE_INNER(a, b)
#define LOCAL_SEARCH_METHOD(method_name) PASTE(LOCAL_SEARCH_GRAPH_NAME, method_name)

// Define local_search methods for graph type `LOCAL_SEARCH_GRAPH_NAME` and paste the class name in front of method names

// Forward declarations

local_search * LOCAL_SEARCH_METHOD(_local_search_init) (LOCAL_SEARCH_GRAPH_NAME *g, unsigned int seed);

void LOCAL_SEARCH_METHOD(_local_search_reset) (LOCAL_SEARCH_GRAPH_NAME *g, local_search *ls);

void LOCAL_SEARCH_METHOD(_local_search_in_order_solution) (LOCAL_SEARCH_GRAPH_NAME *g, local_search *ls);

void LOCAL_SEARCH_METHOD(_local_search_add_vertex) (LOCAL_SEARCH_GRAPH_NAME *g, local_search *ls, int u);

void LOCAL_SEARCH_METHOD(_local_search_remove_vertex) (LOCAL_SEARCH_GRAPH_NAME *g, local_search *ls, int u);

void LOCAL_SEARCH_METHOD(_local_search_lock_vertex) (LOCAL_SEARCH_GRAPH_NAME *g, local_search *ls, int u);

void LOCAL_SEARCH_METHOD(_local_search_unlock_vertex) (LOCAL_SEARCH_GRAPH_NAME *g, local_search *ls, int u);

void LOCAL_SEARCH_METHOD(_local_search_two_one) (LOCAL_SEARCH_GRAPH_NAME *g, local_search *ls, int u);

void LOCAL_SEARCH_METHOD(_local_search_aap) (LOCAL_SEARCH_GRAPH_NAME *g, local_search *ls, int u, int imp);

void LOCAL_SEARCH_METHOD(_local_search_greedy) (LOCAL_SEARCH_GRAPH_NAME *g, local_search *ls);

void LOCAL_SEARCH_METHOD(_local_search_perturbe) (LOCAL_SEARCH_GRAPH_NAME *g, local_search *ls);

void LOCAL_SEARCH_METHOD(_local_search_explore) (LOCAL_SEARCH_GRAPH_NAME *g, local_search *ls, double tl, long long il, int verbose);

void LOCAL_SEARCH_METHOD(_local_search_unwind) (LOCAL_SEARCH_GRAPH_NAME *g, local_search *ls, int t);

#undef PASTE_INNER
#undef PASTE
#undef LOCAL_SEARCH_METHOD