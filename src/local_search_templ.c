#include <stdlib.h>
#include <limits.h>
#include <assert.h>
#include <omp.h>

#include <stdio.h>

// #ifndef LOCAL_SEARCH_GRAPH_NAME
// #define LOCAL_SEARCH_GRAPH_NAME graph
// #endif

#define MAX_GUESS 128
#define MAX_TWO_ONE_DEGREE (1 << 8)
#define AAP_LIMIT (1 << 19)
#define DEFAULT_QUEUE_SIZE 32

#define PASTE_INNER(a, b) a ## b
#define PASTE(a, b) PASTE_INNER(a, b)
#define LOCAL_SEARCH_METHOD(method_name) PASTE(LOCAL_SEARCH_GRAPH_NAME, method_name)

#if LOCAL_SEARCH_GRAPH_ID == GRAPH_ID_GRAPH
#define LOCAL_SEARCH_ITER_NH_STATE NHIterStateGraph
#elif LOCAL_SEARCH_GRAPH_ID == GRAPH_ID_HYPERGRAPH
#define LOCAL_SEARCH_ITER_NH_STATE NHIterStateHypergraph
#endif

// Define local_search methods for graph type `LOCAL_SEARCH_GRAPH_NAME` and paste the class name in front of method names

// Implementations

local_search * LOCAL_SEARCH_METHOD(_local_search_init) (LOCAL_SEARCH_GRAPH_NAME *g, unsigned int seed)
{
    local_search *ls = malloc(sizeof(local_search));

    ls->independent_set = malloc(sizeof(int) * g->n);

    ls->queue = malloc(sizeof(int) * g->n);
    ls->in_queue = malloc(sizeof(int) * g->n);
    ls->prev_queue = malloc(sizeof(int) * g->n);
    ls->in_prev_queue = malloc(sizeof(int) * g->n);

    ls->max_queue = DEFAULT_QUEUE_SIZE;
    ls->adjacent_weight = malloc(sizeof(long long) * g->n);
    ls->tabu = malloc(sizeof(int) * g->n);
    ls->tightness = malloc(sizeof(int) * g->n);
    ls->temp = malloc(sizeof(int) * g->n * 2);
    ls->mask = malloc(sizeof(int) * g->n);

    ls->log_alloc = g->n;
    ls->log = malloc(sizeof(int) * ls->log_alloc);

    ls->seed = seed;

    local_search_reset(g, ls);

    return ls;
}

void LOCAL_SEARCH_METHOD(_local_search_reset) (LOCAL_SEARCH_GRAPH_NAME *g, local_search *ls)
{
    ls->cost = 0;
    ls->size = 0;
    ls->time = 0.0;
    ls->time_ref = omp_get_wtime();

    ls->queue_count = g->n;

    ls->log_count = 0;
    ls->log_enabled = 0;

    for (int u = 0; u < g->n; u++)
    {
        ls->independent_set[u] = 0;
        ls->queue[u] = u;
        ls->in_queue[u] = 1;
        ls->prev_queue[u] = 0;
        ls->in_prev_queue[u] = 0;

        ls->adjacent_weight[u] = 0;
        ls->tabu[u] = 0;
        ls->tightness[u] = 0;
        ls->temp[u] = 0;
        ls->mask[u] = 0;
    }
}

void LOCAL_SEARCH_METHOD(_local_search_in_order_solution) (LOCAL_SEARCH_GRAPH_NAME *g, local_search *ls)
{
    for (int u = 0; u < g->n; u++)
    {
        if (!ls->tabu[u] && ls->adjacent_weight[u] < g->W[u])
            local_search_add_vertex(g, ls, u);
    }
}

void LOCAL_SEARCH_METHOD(_local_search_add_vertex) (LOCAL_SEARCH_GRAPH_NAME *g, local_search *ls, int u)
{
    assert(!ls->independent_set[u] && !ls->tabu[u]);

    ls->independent_set[u] = 1;
    ls->cost += g->W[u];
    ls->size += 1;

    if (!ls->in_queue[u])
    {
        ls->in_queue[u] = 1;
        ls->queue[ls->queue_count] = u;
        ls->queue_count++;
    }

    // for (long long i = g->V[u]; i < g->V[u + 1]; i++) // - medium - nested 0
    // {
    //     int v = g->E[i];
    //     if (ls->independent_set[v])
    //         local_search_remove_vertex(g, ls, v);

    //     ls->adjacent_weight[v] += g->W[u];
    //     ls->tightness[v]++;
    // }
    // //printf("iter nh in local_search.c::local_search_add_vertex\n");
    LOCAL_SEARCH_ITER_NH_STATE state = init_nh_iter(g, u); // iter nh new
    for (; continue_nh_iter(&state); incr_nh_iter(&state))
    {
        int v = get_nh_iter(&state);

        if (ls->independent_set[v])
            local_search_remove_vertex(g, ls, v);

        ls->adjacent_weight[v] += g->W[u];
        ls->tightness[v]++;
    }
    cleanup_nh_iter(&state);
}

void LOCAL_SEARCH_METHOD(_local_search_remove_vertex) (LOCAL_SEARCH_GRAPH_NAME *g, local_search *ls, int u)
{
    assert(ls->independent_set[u] && !ls->tabu[u]);

    if (ls->log_enabled)
    {
        if (ls->log_count >= ls->log_alloc)
        {
            ls->log_alloc *= 2;
            ls->log = realloc(ls->log, sizeof(int) * ls->log_alloc);
        }
        ls->log[ls->log_count++] = u;
    }

    ls->independent_set[u] = 0;
    ls->cost -= g->W[u];
    ls->size -= 1;

    if (!ls->in_queue[u])
    {
        ls->in_queue[u] = 1;
        ls->queue[ls->queue_count] = u;
        ls->queue_count++;
    }

    // for (long long i = g->V[u]; i < g->V[u + 1]; i++) // - medium - nested 1 (local_search_add_vertex)
    // {
    //     int v = g->E[i];
    //     ls->adjacent_weight[v] -= g->W[u];
    //     ls->tightness[v]--;

    //     if (!ls->in_queue[v] && !ls->tabu[v])
    //     {
    //         ls->in_queue[v] = 1;
    //         ls->queue[ls->queue_count] = v;
    //         ls->queue_count++;
    //     }
    // }
    // //printf("iter nh in local_search.c::local_search_remove_vertex\n");
    LOCAL_SEARCH_ITER_NH_STATE state = init_nh_iter(g, u); // iter nh new
    for (; continue_nh_iter(&state); incr_nh_iter(&state))
    {
        int v = get_nh_iter(&state);

        ls->adjacent_weight[v] -= g->W[u];
        ls->tightness[v]--;

        if (!ls->in_queue[v] && !ls->tabu[v])
        {
            ls->in_queue[v] = 1;
            ls->queue[ls->queue_count] = v;
            ls->queue_count++;
        }
    }
    cleanup_nh_iter(&state);
}

void LOCAL_SEARCH_METHOD(_local_search_lock_vertex) (LOCAL_SEARCH_GRAPH_NAME *g, local_search *ls, int u)
{
    ls->tabu[u]++;
    if (ls->independent_set[u])
    {
        // for (long long i = g->V[u]; i < g->V[u + 1]; i++) //  - easy
        //     ls->tabu[g->E[i]]++;
        // //printf("iter nh in local_search.c::local_search_lock_vertex\n");
        LOCAL_SEARCH_ITER_NH_STATE state = init_nh_iter(g, u); // iter nh new
        for (; continue_nh_iter(&state); incr_nh_iter(&state))
        {
            int v = get_nh_iter(&state);
            ls->tabu[v]++;
        }
        cleanup_nh_iter(&state);
    }
}

void LOCAL_SEARCH_METHOD(_local_search_unlock_vertex) (LOCAL_SEARCH_GRAPH_NAME *g, local_search *ls, int u)
{
    ls->tabu[u]--;
    if (!ls->in_queue[u] && !ls->tabu[u])
    {
        ls->in_queue[u] = 1;
        ls->queue[ls->queue_count] = u;
        ls->queue_count++;
    }
    if (!ls->independent_set[u])
        return;

    // for (long long i = g->V[u]; i < g->V[u + 1]; i++) // - easy
    // {
    //     int v = g->E[i];
    //     ls->tabu[v]--;

    //     if (!ls->in_queue[v] && !ls->tabu[v])
    //     {
    //         ls->in_queue[v] = 1;
    //         ls->queue[ls->queue_count] = v;
    //         ls->queue_count++;
    //     }
    // }
    // //printf("iter nh in local_search.c::local_search_unlock_vertex\n");
    LOCAL_SEARCH_ITER_NH_STATE state = init_nh_iter(g, u); // iter nh new
    for (; continue_nh_iter(&state); incr_nh_iter(&state))
    {
        int v = get_nh_iter(&state);

        ls->tabu[v]--;

        if (!ls->in_queue[v] && !ls->tabu[v])
        {
            ls->in_queue[v] = 1;
            ls->queue[ls->queue_count] = v;
            ls->queue_count++;
        }
    }
    cleanup_nh_iter(&state);
}

void LOCAL_SEARCH_METHOD(_local_search_two_one) (LOCAL_SEARCH_GRAPH_NAME *g, local_search *ls, int u)
{
    assert(ls->independent_set[u] && !ls->tabu[u]);

    int adjacent_count = 0;
    // for (long long i = g->V[u]; i < g->V[u + 1]; i++) // - easy
    // {
    //     if (ls->tightness[g->E[i]] == 1 && !ls->tabu[g->E[i]])
    //         ls->temp[adjacent_count++] = g->E[i];
    // }
    {
        //printf("iter nh in local_search.c::local_search_two_one (early)\n");
        LOCAL_SEARCH_ITER_NH_STATE state = init_nh_iter(g, u); // iter nh new
        for (; continue_nh_iter(&state); incr_nh_iter(&state))
        {
            int v = get_nh_iter(&state);

            if (ls->tightness[v] == 1 && !ls->tabu[v])
                ls->temp[adjacent_count++] = v;
        }
        cleanup_nh_iter(&state);
    }


    if (adjacent_count < 2)
        return;

    int b1 = -1, b2 = -1;
    long long best = LLONG_MIN;
    for (int i = 0; i < adjacent_count; i++)
    {
        int v = ls->temp[i];

        int i1 = 0;
        // long long i2 = g->V[v]; // - medium - earlier break, conditional increment
        // while (i1 < adjacent_count && i2 < g->V[v + 1])
        // {
        //     int w1 = ls->temp[i1], w2 = g->E[i2];
        //     if (w1 > w2)
        //         i2++;
        //     else if (w1 == w2)
        //         i1++, i2++;
        //     else if (w1 == v)
        //         i1++;
        //     else // (w1 < w2) Found 2-1 swap
        //     {
        //         i1++;
        //         if (g->W[w1] + g->W[v] <= g->W[u])
        //             continue;

        //         long long gain = (my_rand_r(&ls->seed) % (1 << 30)) - (1 << 29);
        //         long long diff = (g->W[w1] + g->W[v]) - g->W[u];

        //         if (diff + gain > best)
        //         {
        //             best = diff + gain;
        //             b1 = v;
        //             b2 = w1;
        //         }
        //     }
        // }
        //printf("iter nh in local_search.c::local_search_two_one (late)\n");
        LOCAL_SEARCH_ITER_NH_STATE state = init_nh_iter(g, v); // iter nh new
        while (i1 < adjacent_count && continue_nh_iter(&state)) {
            int w1 = ls->temp[i1];
            int w2 = get_nh_iter(&state);

            if (w1 > w2)
                incr_nh_iter(&state);
            else if (w1 == w2)
            {
                i1++;
                incr_nh_iter(&state);
            }
            else if (w1 == v)
                i1++;
            else // (w1 < w2) Found 2-1 swap
            {
                i1++;
                if (g->W[w1] + g->W[v] <= g->W[u])
                    continue;

                long long gain = (my_rand_r(&ls->seed) % (1 << 30)) - (1 << 29);
                long long diff = (g->W[w1] + g->W[v]) - g->W[u];

                if (diff + gain > best)
                {
                    best = diff + gain;
                    b1 = v;
                    b2 = w1;
                }
            }
        }
        cleanup_nh_iter(&state);
    }
    if (b1 >= 0)
    {
        local_search_add_vertex(g, ls, b1);
        local_search_add_vertex(g, ls, b2);
    }
}

void LOCAL_SEARCH_METHOD(_local_search_aap) (LOCAL_SEARCH_GRAPH_NAME *g, local_search *ls, int u, int imp)
{
    assert(ls->independent_set[u] || ls->tightness[u] == 1);

    int current = -1, candidate_size = 0;
    ls->temp[candidate_size++] = u;

    if (ls->independent_set[u])
    {
        current = u;
    }
    else
    {
        // for (long long i = g->V[u]; i < g->V[u + 1]; i++) // - easy
        // {
        //     int v = g->E[i];
        //     if (ls->independent_set[v])
        //     {
        //         current = v;
        //         ls->temp[candidate_size++] = v;
        //         break;
        //     }
        // }
        //printf("iter nh in local_search.c::local_search_aap (early)\n");
        LOCAL_SEARCH_ITER_NH_STATE state = init_nh_iter(g, u); // iter nh new
        for (; continue_nh_iter(&state); incr_nh_iter(&state)) {
            int v = get_nh_iter(&state);

            if (ls->independent_set[v])
            {
                current = v;
                ls->temp[candidate_size++] = v;
                cleanup_nh_iter(&state);
                break;
            }
        }
        cleanup_nh_iter(&state);
        

        if (current < 0 || ls->tabu[current])
            return;
        ls->mask[u] = 1;
    }
    ls->mask[current] = 2;

    int found = 1;
    while (found)
    {
        found = 0;
        long long best = INT_MIN;
        int to_add, to_remove;

        // for (long long i = g->V[current]; i < g->V[current + 1]; i++) // - medium - nested 0
        // {
        //     int v = g->E[i];
        //     if (ls->tightness[v] > 2 || ls->mask[v] == 1 || ls->tabu[v] || g->W[v] < 1)
        //         continue;

        //     int valid = 1, next = current;

        //     for (long long j = g->V[v]; j < g->V[v + 1] && valid; j++) // - medium - nested 1
        //     {
        //         int w = g->E[j];
        //         if (w == current)
        //             continue;

        //         if (ls->mask[w] == 1)
        //             valid = 0;
        //         else if (ls->independent_set[w])
        //             next = w;
        //     }

        //     long long gain;
        //     if (!imp)
        //         gain = (my_rand_r(&ls->seed) % (1 << 30)) - (1 << 29);
        //     else
        //         gain = (my_rand_r(&ls->seed) % (2 * g->W[v])) - (g->W[v]);

        //     long long change = g->W[v];
        //     if (next >= 0 && ls->mask[next] != 2)
        //         change -= g->W[next];

        //     if (valid && !ls->tabu[next] && change + gain > best)
        //     {
        //         to_add = v;
        //         to_remove = next;
        //         best = change + gain;
        //         found = 1;
        //     }
        // }
        //printf("iter nh in local_search.c::local_search_aap (late, outer)\n");
        LOCAL_SEARCH_ITER_NH_STATE state_curr = init_nh_iter(g, current); // iter nh new
        for (; continue_nh_iter(&state_curr); incr_nh_iter(&state_curr))
        {
            int v = get_nh_iter(&state_curr);

            if (ls->tightness[v] > 2 || ls->mask[v] == 1 || ls->tabu[v] || g->W[v] < 1)
                continue;

            int valid = 1, next = current;

            //printf("iter nh in local_search.c::local_search_aap (late, inner)\n");
            LOCAL_SEARCH_ITER_NH_STATE state_v = init_nh_iter(g, v); // iter nh new
            for (; continue_nh_iter(&state_v) && valid; incr_nh_iter(&state_v))
            {

                int w = get_nh_iter(&state_v);

                if (w == current)
                    continue;
    
                if (ls->mask[w] == 1)
                    valid = 0;
                else if (ls->independent_set[w])
                    next = w;
            }
            cleanup_nh_iter(&state_v);

            long long gain;
            if (!imp)
                gain = (my_rand_r(&ls->seed) % (1 << 30)) - (1 << 29);
            else
                gain = (my_rand_r(&ls->seed) % (2 * g->W[v])) - (g->W[v]);

            long long change = g->W[v];
            if (next >= 0 && ls->mask[next] != 2)
                change -= g->W[next];

            if (valid && !ls->tabu[next] && change + gain > best)
            {
                to_add = v;
                to_remove = next;
                best = change + gain;
                found = 1;
            }
        }
        cleanup_nh_iter(&state_curr);

        if (found)
        {
            ls->temp[candidate_size++] = to_add;
            ls->mask[to_add] = 1;
            if (ls->mask[to_remove] != 2)
            {
                ls->temp[candidate_size++] = to_remove;
                ls->mask[to_remove] = 2;
            }
            current = to_remove;
        }
    }

    long long diff = 0, best = LLONG_MIN;
    int best_position = 0;
    int to_add = 0;

    for (int i = 0; i < candidate_size; i++)
    {
        int v = ls->temp[i];
        if (ls->independent_set[v] && ls->mask[v] == 2)
        {
            diff -= g->W[v];
            ls->mask[v] = 1;
        }
        else if (!ls->independent_set[v])
        {
            diff += g->W[v];
            ls->temp[(long long)g->n + to_add++] = v;
        }

        if (ls->independent_set[v] && diff > best)
        {
            best = diff;
            best_position = to_add;
        }
    }

    if (best <= 0)
        best_position = to_add;

    if (best > 0 || !imp)
    {
        for (int i = 0; i < best_position; i++)
        {
            int v = ls->temp[(long long)g->n + i];
            local_search_add_vertex(g, ls, v);
        }
    }

    for (int i = 0; i < candidate_size; i++)
        ls->mask[ls->temp[i]] = 0;
}

void LOCAL_SEARCH_METHOD(_local_search_greedy) (LOCAL_SEARCH_GRAPH_NAME *g, local_search *ls)
{
    local_search_shuffle(ls->queue, ls->queue_count, &ls->seed);

    int n = ls->queue_count;
    ls->queue_count = 0;
    while (n > 0)
    {
        local_search_swap(&ls->queue, &ls->prev_queue);
        local_search_swap(&ls->in_queue, &ls->in_prev_queue);

        for (int i = 0; i < n; i++)
        {
            int u = ls->prev_queue[i];
            ls->in_prev_queue[u] = 0;

            if (ls->tabu[u])
                continue;

            if (!ls->independent_set[u] && ls->adjacent_weight[u] < g->W[u])
                local_search_add_vertex(g, ls, u);
            else if (ls->independent_set[u] && g->V[u + 1] - g->V[u] < MAX_TWO_ONE_DEGREE) // using V
                local_search_two_one(g, ls, u);

            if (ls->tightness[u] == 1 && g->m < AAP_LIMIT)
                local_search_aap(g, ls, u, 1);
        }

        local_search_shuffle(ls->queue, ls->queue_count, &ls->seed);

        n = ls->queue_count;
        ls->queue_count = 0;
    }
}

void LOCAL_SEARCH_METHOD(_local_search_perturbe) (LOCAL_SEARCH_GRAPH_NAME *g, local_search *ls)
{
    int u = my_rand_r(&ls->seed) % g->n;
    int q = 0;
    while (q++ < MAX_GUESS && ls->tabu[u])
        u = my_rand_r(&ls->seed) % g->n;

    if (ls->tabu[u])
        return;

    long long best = ls->cost;

    if (g->m < AAP_LIMIT && (ls->independent_set[u] || ls->tightness[u] == 1))
    {
        local_search_aap(g, ls, u, ls->tightness[u] == 1);
    }
    else
    {
        if (ls->independent_set[u])
            local_search_remove_vertex(g, ls, u);
        else
            local_search_add_vertex(g, ls, u);

        local_search_lock_vertex(g, ls, u);

        for (int i = 0; i < MAX_GUESS &&
                        ls->queue_count > 0 &&
                        ls->queue_count < ls->max_queue &&
                        ls->cost <= best;
             i++)
        {
            int v = ls->queue[my_rand_r(&ls->seed) % ls->queue_count];
            q = 0;
            while (q++ < MAX_GUESS && ls->tabu[v])
                v = ls->queue[my_rand_r(&ls->seed) % ls->queue_count];

            if (ls->tabu[v])
                continue;

            if (ls->independent_set[v])
                local_search_remove_vertex(g, ls, v);
            else
                local_search_add_vertex(g, ls, v);
        }

        local_search_unlock_vertex(g, ls, u);
    }
}

void LOCAL_SEARCH_METHOD(_local_search_explore) (LOCAL_SEARCH_GRAPH_NAME *g, local_search *ls, double tl, long long il, int verbose)
{
    long long best = ls->cost, c = 0;

    if (verbose)
    {
        if (il < LLONG_MAX)
            printf("Running baseline local search for %.2lf seconds or %lld iterations\n", tl, il);
        else
            printf("Running baseline local search for %.2lf seconds\n", tl);
        printf("%11s %12s %8s\n", "It.", "WIS", "Time");
        printf("\r%10lld: %12lld %8.2lf", 0ll, ls->cost, 0.0);
        fflush(stdout);
    }

    double start = omp_get_wtime();

    ls->log_enabled = 0;
    if (ls->cost == 0)
        local_search_in_order_solution(g, ls);
    local_search_greedy(g, ls);

    if (ls->cost > best)
    {
        best = ls->cost;
        ls->time = omp_get_wtime() - ls->time_ref;
        if (verbose)
        {
            printf("\r%10lld: %12lld %8.2lf", 0ll, ls->cost, ls->time);
            fflush(stdout);
        }
    }

    while (c < il)
    {
        if ((c++ & ((1 << 7) - 1)) == 0)
        {
            // c = 0;
            if (omp_get_wtime() - start > tl || !keep_running)
                break;

            if (verbose)
            {
                printf("\r%10lld: %12lld %8.2lf", c, ls->cost, ls->time);
                fflush(stdout);
            }
        }

        ls->log_count = 0;
        ls->log_enabled = 1;

        local_search_perturbe(g, ls);

        local_search_greedy(g, ls);

        if (ls->cost > best)
        {
            best = ls->cost;
            ls->time = omp_get_wtime() - ls->time_ref;
            ls->log_count = 0;
            if (verbose)
            {
                printf("\r%10lld: %12lld %8.2lf", c, ls->cost, ls->time);
                fflush(stdout);
            }
        }
        if (ls->cost < best)
        {
            local_search_unwind(g, ls, 0);
        }
    }
    if (verbose)
        printf("\n");
}

void LOCAL_SEARCH_METHOD(_local_search_unwind) (LOCAL_SEARCH_GRAPH_NAME *g, local_search *ls, int t)
{
    ls->log_enabled = 0;
    while (ls->log_count > t)
    {
        ls->log_count--;
        int u = ls->log[ls->log_count];

        if (!ls->independent_set[u])
            local_search_add_vertex(g, ls, u);
    }
}


#undef PASTE_INNER
#undef PASTE
#undef LOCAL_SEARCH_METHOD
#undef LOCAL_SEARCH_ITER_NH_STATE