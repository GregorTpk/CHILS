#pragma once

#include <stdlib.h>

static inline void parse_id(char *Data, size_t *p, long long *v);

static inline void skip_line(char *Data, size_t *p);

static inline int graph_compare(const void *a, const void *b);
