#include "../include/graph.h"

#include <stdio.h>
#include <string.h>

Graph* graph_new(size_t max_vertices) {
    Graph* g = malloc(sizeof(Graph));
    if (!g) return NULL;
    size_t m_v = 1;
    while (m_v < max_vertices) m_v *= 2;
    g->nodes = NULL;
    im_reserve(g->nodes, max_vertices);

    g->adj = calloc(m_v * m_v, sizeof(bool));
    if (!g->adj) {
        free(g);
        return NULL;
    }

    g->capacity = max_vertices;
    return g;
}

void graph_free(Graph* g) {
    if (!g) return;

    im_free(g->nodes);
    free(g->adj);
    free(g);
}

static bool graph_expand(Graph* g) {
    size_t current_nodes = im_len(g->nodes);

    if (current_nodes >= g->capacity) {
        size_t new_cap = (g->capacity == 0) ? IM_INIT_CAP : g->capacity * 2;

        bool* new_adj = calloc(new_cap * new_cap, sizeof(bool));
        if (!new_adj) return false;

        if (g->adj) {
            for (size_t i = 0; i < current_nodes; i++) {
                memcpy(&new_adj[i * new_cap], &g->adj[i * g->capacity], current_nodes * sizeof(bool));
            }
            free(g->adj);
        }

        g->adj = new_adj;
        g->capacity = new_cap;
    }
    return true;
}

size_t graph_add_node(Graph* g, VertexKey key) {
    auto existing = im_get(g->nodes, key);
    if (is_some(existing)) return unwrap_opt(existing);

    if (im_len(g->nodes) >= g->capacity) {
        if (!graph_expand(g)) return false;
    }

    VertexData data = { .in_degree = 0, .is_active = true };
    auto res = im_insert(g->nodes, key, data);
    return unwrap(res);
}

bool graph_connect(Graph* g, VertexKey from, VertexKey to) {
    auto res_u = im_get(g->nodes, from);
    auto res_v = im_get(g->nodes, to);

    if (!is_some(res_u) || !is_some(res_v)) return false;

    size_t u = unwrap_opt(res_u);
    size_t v = unwrap_opt(res_v);
    if (!g->nodes[u].value.is_active || !g->nodes[v].value.is_active) return false;
    size_t idx = u * g->capacity + v;

    if (!g->adj[idx]) {
        g->adj[idx] = true;
        g->nodes[v].value.in_degree++;
    }
    return true;
}

void graph_remove_node(Graph* g, VertexKey key) {
    auto res = im_get(g->nodes, key);
    if (!is_some(res)) return;

    size_t idx = unwrap_opt(res);
    if (!g->nodes[idx].value.is_active) return;

    g->nodes[idx].value.is_active = false;
    g->nodes[idx].value.in_degree = 0;

    size_t n = im_len(g->nodes);
    for (size_t i = 0; i < n; i++) {
        if (g->adj[idx * g->capacity + i]) {
            g->adj[idx * g->capacity + i] = false;
            if (g->nodes[i].value.in_degree > 0) g->nodes[i].value.in_degree--;
        }
        g->adj[i * g->capacity + idx] = false;
    }
}

TopoSortResult graph_topological_sort(Graph* g) {
    size_t n = im_len(g->nodes);
    size_t active_nodes = 0;

    for (size_t i = 0; i < n; i++) {
        if (g->nodes[i].value.is_active) active_nodes++;
    }

    TopoSortResult res = {
        .data = malloc(sizeof(size_t) * active_nodes),
        .len = 0,
        .has_cycle = false
    };

    if (!res.data || active_nodes == 0) return res;

    int* temp_in_degree = malloc(n * sizeof(int));
    for (size_t i = 0; i < n; i++) temp_in_degree[i] = g->nodes[i].value.in_degree;

    size_t head = 0;
    size_t tail = 0;

    for (size_t i = 0; i < n; i++) {
        if (g->nodes[i].value.is_active && temp_in_degree[i] == 0) {
            res.data[tail++] = i;
        }
    }

    while (head < tail) {
        size_t u = res.data[head++];
        for (size_t v = 0; v < n; v++) {
            if (g->adj[u * g->capacity + v]) {
                temp_in_degree[v]--;
                if (temp_in_degree[v] == 0) {
                    res.data[tail++] = v;
                }
            }
        }
    }

    res.len = tail;
    res.has_cycle = (res.len != active_nodes);

    free(temp_in_degree);
    return res;
}

void graph_print(const Graph* g) {
    if (!g) return;

    size_t n = im_len(g->nodes);
    size_t active_count = 0;
    for (size_t i = 0; i < n; i++) {
        if (g->nodes[i].value.is_active) active_count++;
    }
    printf("\n--- Graph Structure (Nodes: %zu active, %zu total) ---\n", active_count, n);
    printf("Adjacency List:\n");
    for (size_t i = 0; i < n; i++) {
        if (!g->nodes[i].value.is_active) {
            printf("[%zu] %-10s [DELETED]\n", i, g->nodes[i].key.name);
            continue;
        }

        printf("[%zu] %-10s (in: %2d) -> ", i, g->nodes[i].key.name, g->nodes[i].value.in_degree);

        bool has_neighbors = false;
        for (size_t j = 0; j < n; j++) {
            if (g->adj[i * g->capacity + j]) {
                printf("%s ", g->nodes[j].key.name);
                has_neighbors = true;
            }
        }
        printf(has_neighbors ? "\n" : "none\n");
    }

    printf("\nAdjacency Matrix (active only):\n    ");
    for (size_t i = 0; i < n; i++) {
        if (g->nodes[i].value.is_active) printf("%zu ", i % 10);
    }
    printf("\n");

    for (size_t i = 0; i < n; i++) {
        if (!g->nodes[i].value.is_active) continue;

        printf("%2zu | ", i);
        for (size_t j = 0; j < n; j++) {
            if (!g->nodes[j].value.is_active) continue;
            printf("%c ", g->adj[i * g->capacity + j] ? '1' : '.');
        }
        printf("\n");
    }
    printf("----------------------------------------------\n\n");
}