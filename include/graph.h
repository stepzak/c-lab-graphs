#ifndef GRAPH_H
#define GRAPH_H
#include <im.h>
#define GRAPH_MAX_KEY_SIZE 32

typedef struct {
    char name[GRAPH_MAX_KEY_SIZE];
} VertexKey;

typedef struct {
    int in_degree;
    bool is_active;
} VertexData;

typedef struct {
    IndexMap(VertexKey, VertexData) nodes;
    bool* adj;
    size_t capacity;
} Graph;

typedef struct {
    size_t* data;
    size_t len;
    bool has_cycle;
} TopoSortResult;

Graph* graph_new(size_t max_vertices);
void graph_free(Graph* g);
size_t graph_add_node(Graph* g, VertexKey key);
bool graph_connect(Graph* g, VertexKey from, VertexKey to);
void graph_remove_node(Graph* g, VertexKey key);
TopoSortResult graph_topological_sort(Graph* g);
void graph_print(const Graph* g);

#endif //GRAPH_H
