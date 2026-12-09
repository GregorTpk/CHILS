
#define PASTE_INNER(a, b) a ## b
#define PASTE(a, b) PASTE_INNER(a, b)
#define LOCAL_SEARCH_METHOD(method_name) PASTE(LOCAL_SEARCH_GRAPH_NAME, method_name)

// Define local_search methods for graph type `LOCAL_SEARCH_GRAPH_NAME` and paste the class name in front of method names

// Forward declarations

local_search * LOCAL_SEARCH_METHOD(_local_search_init) (LOCAL_SEARCH_GRAPH_NAME *g, unsigned int seed);

void LOCAL_SEARCH_METHOD(_local_search_reset) (LOCAL_SEARCH_GRAPH_NAME *g, local_search *ls);

#undef PASTE_INNER
#undef PASTE
#undef LOCAL_SEARCH_METHOD