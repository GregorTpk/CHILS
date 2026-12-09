#include "hypergraph.h"

#include <omp.h>
#include <stdlib.h>
#include <limits.h>

static inline void parse_id(char *Data, size_t *p, long long *v)
{
    while (Data[*p] < '0' || Data[*p] > '9')
        (*p)++;

    *v = 0;
    while (Data[*p] >= '0' && Data[*p] <= '9')
        *v = (*v) * 10 + Data[(*p)++] - '0';
}

static inline void skip_line(char *Data, size_t *p)
{
    while (Data[*p] != '\n')
        (*p)++;
    (*p)++;
}

static inline int graph_compare(const void *a, const void *b)
{
    return (*(int *)a - *(int *)b);
}

void hypergraph_init(hypergraph* hg) {
    hg->max_c_per_v = 0;
    for (vtx_t u = 0; u < hg->n; u++) {
        clique_t ccount = hg->V[u+1] - hg->V[u];
        if (ccount > hg->max_c_per_v) {
            hg->max_c_per_v = ccount;
        }
    }

    printf("malloc with size %lld\n", hg->max_c_per_v);
    hg->heap = malloc(sizeof(CliqueIterator) * 2 * hg->max_c_per_v);
}

// graph_name store_weights store_csr_edges repr_desc
// n m C_count total_memberships [E_size]
// V
// C
// CpV
// VpC
// [V_edges]
// [E]
// [W]
hypergraph *hypergraph_parse(FILE *f)
{
    fseek(f, 0, SEEK_END);
    size_t size = ftell(f);
    fseek(f, 0, SEEK_SET);

    char *Data = malloc(size);
    size_t red = fread(Data, 1, size, f);
    size_t p = 0;

    // First header line
    while (Data[p] != ' ') // Skip graph_name
        p++;
    while (Data[p] == ' ')
        p++;
    long long t = 0;
    parse_id(Data, &p, &t);
    int vertex_weights = t;
    parse_id(Data, &p, &t);
    int store_csr_edges = t;
    if (store_csr_edges) {
        fprintf(stderr, "Hypergraph with csr edges is currently not supported.");
        exit(1);
    }
    skip_line(Data, &p);

    // Second header line
    long long n, m, C_count, total_memberships;
    parse_id(Data, &p, &n);
    parse_id(Data, &p, &m);
    parse_id(Data, &p, &C_count);
    parse_id(Data, &p, &total_memberships);
    if (store_csr_edges) {
        // E_size...
    }
    skip_line(Data, &p);

    if (n >= INT_MAX)
    {
        fprintf(stderr, "Number of vertices must be less than %d, got %lld\n", INT_MAX, n);
        exit(1);
    }

    member_t *V = malloc(sizeof(member_t) * (n + 1));
    member_t *C = malloc(sizeof(member_t) * (C_count + 1));
    clique_t *CpV = malloc(sizeof(clique_t) * total_memberships);
    vtx_t *VpC = malloc(sizeof(vtx_t) * total_memberships);
    // int *E = malloc(sizeof(int) * (m * 2));

    long long *W = malloc(sizeof(long long) * n);

    // long long ei = 0;
    for (vtx_t u = 0; u < n; u++)
    {
        parse_id(Data, &p, V + u);
        // W[u] = 1;
        // V[u] = ei;

        // // while (p < size && Data[p] == '%')
        // //     skip_line(Data, &p);

        // // if (vertex_weights)
        // //     parse_id(Data, &p, W + u);

        // while (ei < m * 2)
        // {
        //     while (Data[p] == ' ')
        //         p++;
        //     if (Data[p] == '\n' || Data[p] == EOF)
        //         break;

        //     long long e;
        //     parse_id(Data, &p, &e);

        //     if (e > n || e <= 0)
        //     {
        //         fprintf(stderr, "Edge endpoint out of bounds, {%lld, %lld}\n", u + 1ll, e);
        //         exit(1);
        //     }

        //     E[ei++] = e - 1;

        //     if (edge_weights)
        //         parse_id(Data, &p, &e);
        // }
        // p++;

        // qsort(E + V[u], ei - V[u], sizeof(int), graph_compare);
    }
    V[n] = total_memberships;
    skip_line(Data, &p);

    for (clique_t c = 0; c < C_count; c++) {
        parse_id(Data, &p, C + c);
    }
    C[C_count] = total_memberships;
    skip_line(Data, &p);

    for (member_t m = 0; m < total_memberships; m++) {
        parse_id(Data, &p, CpV + m);
    }
    skip_line(Data, &p);

    for (member_t m = 0; m < total_memberships; m++) {
        long long v;
        parse_id(Data, &p, &v);
        VpC[m] = v;
    }
    skip_line(Data, &p);
    
    if (store_csr_edges) {
        // V_edges
        // E
    }
    for (vtx_t u = 0; u < n; u++)
    {
        parse_id(Data, &p, W + u);
    }
    skip_line(Data, &p);

    free(Data);

    hypergraph *hg = malloc(sizeof(hypergraph));
    *hg = (hypergraph){.n = n, .m = m, .C_count = C_count, .total_memberships = total_memberships,
        .V = V, .C = C, .CpV = CpV, .VpC = VpC, .W = W, .heap_idx = 0};


    hypergraph_init(hg);

    return hg;
}

// // store graph in metis format
// void graph_store(FILE *f, graph *g)
// {
//     fprintf(f, "%d %lld 10\n", g->n, g->m / 2);
//     for (int u = 0; u < g->n; u++)
//     {
//         fprintf(f, "%lld", g->W[u]);
//         for (int i = g->V[u]; i < g->V[u + 1]; i++) // iterate neighborhood - easy
//             fprintf(f, " %d", g->E[i] + 1);
//         fprintf(f, "\n");
//     }
// }

void hypergraph_free(hypergraph *hg)
{
    if (hg == NULL)
        return;

    free(hg->V);
    free(hg->C);
    free(hg->CpV);
    free(hg->VpC);
    free(hg->W);
    free(hg->heap);

    free(hg);
}

int hypergraph_validate(hypergraph *hg)
{
    return 1;
    // long long *Edge_pos = malloc(sizeof(long long) * g->n);

    // long long M = 0;
    // for (int u = 0; u < g->n; u++)
    // {
    //     // using V
    //     Edge_pos[u] = g->V[u + 1];

    //     long long d_u = g->V[u + 1] - g->V[u];
    //     if (d_u < 0)
    //     {
    //         fprintf(stderr, "Error in neighborhood list V: Vertex %d starts at position "
    //                         "%lld and ends at position %lld\n",
    //                 u + 1, g->V[u], g->V[u + 1]);
    //         return 0;
    //     }

    //     M += d_u;

    //     int first = 1;
    //     for (long long i = g->V[u]; i < g->V[u + 1]; i++) // iterate neighborhood - easy
    //     {
    //         if (i < 0 || i >= g->m)
    //         {
    //             fprintf(stderr, "Error in neighborhood list V: Vertex %d starts at position "
    //                             "%lld and ends at position %lld\n",
    //                     u + 1, g->V[u], g->V[u + 1]);
    //             return 0;
    //         }

    //         int v = g->E[i]; // using E
    //         if (v < 0 || v >= g->n)
    //         {
    //             fprintf(stderr, "Edge endpoint out of bounds for {%d,%d}\n", u + 1, v + 1);
    //             return 0;
    //         }
    //         if (v == u)
    //         {
    //             fprintf(stderr, "Self edges are not allowd {%d,%d}\n", u + 1, u + 1);
    //             return 0;
    //         }
    //         if (i > g->V[u] && v <= g->E[i - 1]) // using E
    //         {
    //             fprintf(stderr, "Unsorted neighborhood for vertex %d: {...,%d,%d,...}\n", u + 1, g->E[i - 1] + 1, v + 1); // using E
    //             return 0;
    //         }

    //         if (u > v)
    //         {
    //             if (Edge_pos[v] >= g->V[v + 1] || g->E[Edge_pos[v]] != u) // using E
    //             {
    //                 if (Edge_pos[v] >= g->V[v + 1] || g->E[Edge_pos[v]] > u) // using E
    //                     fprintf(stderr, "Undirected edge encountered: Found {%d,%d} but not {%d,%d}\n", u + 1, v + 1, v + 1, u + 1);
    //                 else
    //                     fprintf(stderr, "Undirected edge encountered: Found {%d,%d} but not {%d,%d}\n", v + 1, g->E[Edge_pos[v]] + 1, g->E[Edge_pos[v]] + 1, v + 1); // using E
    //                 return 0;
    //             }
    //             Edge_pos[v]++;
    //         }
    //         else if (first)
    //         {
    //             Edge_pos[u] = i;
    //             first = 0;
    //         }
    //     }
    // }

    // for (int u = 0; u < g->n; u++)
    // {
    //     if (Edge_pos[u] != g->V[u + 1]) // using V
    //     {
    //         int v = g->E[Edge_pos[u]]; // using E
    //         fprintf(stderr, "Undirected edge encountered: Found {%d,%d} but not {%d,%d}\n", u + 1, v + 1, v + 1, u + 1);
    //         return 0;
    //     }
    // }

    // if (M != g->V[g->n] || M != g->m) // using V
    // {
    //     fprintf(stderr, "Wrong edge count, found %lld, but file says %lld\n", M / 2, g->m / 2);
    //     return 0;
    // }

    // free(Edge_pos);

    // return 1;
}

// graph *graph_subgraph(graph *g, int *Mask, int *RM)
// {
//     int *FM = malloc(sizeof(int) * g->n);
//     long long n = 0, m = 0;
//     for (int u = 0; u < g->n; u++)
//     {
//         if (!Mask[u])
//             continue;

//         FM[u] = n;
//         RM[n] = u;
//         n++;

//         for (long long i = g->V[u]; i < g->V[u + 1]; i++) // iterate neighborhood
//             if (Mask[g->E[i]]) // using E
//                 m++;
//     }

//     graph *sg = malloc(sizeof(graph));
//     *sg = (graph){.n = n};

//     sg->V = malloc(sizeof(long long) * (n + 1)); // using V
//     sg->E = malloc(sizeof(int) * m); // using E
//     sg->W = malloc(sizeof(long long) * n);

//     m = 0;
//     for (int u = 0; u < g->n; u++)
//     {
//         if (!Mask[u])
//             continue;

//         sg->W[FM[u]] = g->W[u];
//         sg->V[FM[u]] = m;

//         for (long long i = g->V[u]; i < g->V[u + 1]; i++) // iterate neighborhood
//         {
//             int v = g->E[i];
//             if (!Mask[v])
//                 continue;

//             sg->E[m] = FM[v];
//             m++;
//         }
//     }
//     sg->V[sg->n] = m; // using V

//     free(FM);

//     return sg;
// }

// void hypergraph_subgraph_par(hypergraph *hg, hypergraph *sg, int *Mask, int *RM, int *FM, long long *S1, long long *S2)
// {
//     int nt = omp_get_num_threads();
//     int tid = omp_get_thread_num();
//     long long n = 0, m = 0;

// #pragma omp for nowait
//     for (int u = 0; u < hg->n; u++)
//     {
//         if (!Mask[u])
//             continue;

//         n++;

//         for (long long i = g->V[u]; i < g->V[u + 1]; i++) // iterate neighborhood
//             if (Mask[g->E[i]])
//                 m++;
//     }

//     S1[tid] = n;
//     S2[tid] = m;

// #pragma omp barrier

//     long long n_offset = 0;
//     for (int i = 0; i < tid; i++)
//         n_offset += S1[i];

//     n = n_offset;
//     // Write masked vtxs in RM, each thread corresponds to a continuous subarray
//     // Vtx map: FM maps old -> new label, RM reversed
// #pragma omp for
//     for (int u = 0; u < hg->n; u++)
//     {
//         if (!Mask[u])
//             continue;

//         FM[u] = n;
//         RM[n] = u;
//         sg->W[n] = hg->W[u];
//         n++;
//     }

//     long long m_offset = 0;
//     for (int i = 0; i < tid; i++)
//         m_offset += S2[i];

//     m = m_offset;
// #pragma omp for nowait
//     for (int u = 0; u < hg->n; u++)
//     {
//         if (!Mask[u])
//             continue;

//         sg->V[FM[u]] = m; // using V

//         // Build new neighborhood for vtx
//         for (long long i = g->V[u]; i < g->V[u + 1]; i++) // iterate neighborhood
//         {
//             int v = g->E[i];
//             if (!Mask[v])
//                 continue;

//             sg->E[m] = FM[v];
//             m++;
//         }
//     }

//     if (tid == nt - 1)
//     {
//         sg->n = n;
//         sg->m = m;
//         sg->V[sg->n] = m; // using V
//     }
// #pragma omp barrier
// }