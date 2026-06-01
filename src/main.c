#include <stdio.h>
#include <string.h>

#include "../include/graph.h"
#include <cli/cli.h>
#define UNUSED(x) (void)(x)

void handle_help(cli_app_t *app, cli_result_t *result) {
    UNUSED(result);
    printf("Example help command\n");
    for (size_t i = 0; i < app->cmds_count; i++) {
        cli_cmd_t cmd = app->cmds[i];
        printf("%s: \t%s", cmd.name, cmd.help);
        if (cmd.args_count != 0) {
            printf(". Usage: %s", cmd.name);
            for (size_t j = 0; j < app->cmds[i].args_count; j++) {
                char *arg_type;
                const arg_type_t arg = cmd.args_spec[j];
                switch (arg) {
                    case CLI_TYPE_DOUBLE: arg_type = "double";
                    break;
                    case CLI_TYPE_INT: arg_type = "int";
                    break;
                    case CLI_TYPE_STRING: arg_type = "string";
                    break;
                    case CLI_TYPE_NONE: arg_type = "none(fot flags only)";
                    break;
                    default: arg_type = "unknown";
                    break;
                }
                printf(" <%s>", arg_type);
            }
        }
        printf("\n");
    }
}

void handle_add_node(cli_app_t *app, cli_result_t *result) {
    Graph* graph = app->context;
    const char* from_arg = result->pos_args[0].as.s;
    if (from_arg[0] == '\0') {
        printf("Error: node name cannot be empty\n");
        return;
    }
    VertexKey k;
    memset(&k, 0, sizeof(k));
    strncpy(k.name, from_arg, GRAPH_MAX_KEY_SIZE - 1);
    graph_add_node(graph, k);
    printf("Added node %s\n", k.name);
}

void handle_connect(cli_app_t *app, cli_result_t *result) {
    Graph* graph = app->context;
    const char* from_arg = result->pos_args[0].as.s;
    const char* to_arg = result->pos_args[1].as.s;

    VertexKey k_from, k_to;
    memset(&k_from, 0, sizeof(k_from));
    memset(&k_to, 0, sizeof(k_to));

    strncpy(k_from.name, from_arg, GRAPH_MAX_KEY_SIZE - 1);
    strncpy(k_to.name, to_arg, GRAPH_MAX_KEY_SIZE - 1);
    if (!graph_connect(graph, k_from, k_to)) {
        printf("One of nodes not found; \n");
    } else {
        printf("Success\n");
    }
}

void handle_node_remove(cli_app_t *app, cli_result_t *result) {
    Graph* graph = app->context;
    const char* from_arg = result->pos_args[0].as.s;

    VertexKey k_from;
    memset(&k_from, 0, sizeof(k_from));
    strncpy(k_from.name, from_arg, GRAPH_MAX_KEY_SIZE - 1);

    graph_remove_node(graph, k_from);
}

void handle_topo_sort(cli_app_t *app, cli_result_t *result) {
    UNUSED(result);
    Graph* graph = app->context;
    TopoSortResult res = graph_topological_sort(graph);

    if (res.has_cycle) {
        printf("Topological sort failed: cycle detected\n");
        free(res.data);
        return;
    }

    if (res.len == 0) {
        printf("Sort result is empty(segfault)\n");
        free(res.data);
        return;
    }

    printf("Result: ");
    for (size_t i = 0; i < res.len; i++) {
        auto node = graph->nodes[res.data[i]];
        printf("%s%s", node.key.name, (i == res.len - 1) ? "" : " -> ");
    }
    printf("\n");

    free(res.data);
}

void handle_print(cli_app_t *app, cli_result_t *result) {
    UNUSED(result);
    Graph* graph = app->context;
    graph_print(graph);
}

void handle_exit(cli_app_t *app, cli_result_t *result) {
    UNUSED(result);
    app->running = false;
}

static arg_type_t args_spec_add_rm[] = {CLI_TYPE_STRING};
static arg_type_t args_spec_connect[] = {CLI_TYPE_STRING, CLI_TYPE_STRING};

static cli_cmd_t cmds[] = {
    {.name = "add", .help = "Add node", .handler = handle_add_node, .args_spec = args_spec_add_rm, .args_count = 1},
    {.name = "print", .help = "Print graph", .handler = handle_print},
    {.name = "remove", .help = "Remove node", .handler = handle_node_remove, .args_spec = args_spec_add_rm, .args_count = 1},
    {.name = "toposort", .help = "Topo sort", .handler = handle_topo_sort, .args_count = 0},
    {.name = "help", .help = "...", .handler = handle_help},
    {.name = "connect", .help = "Connect nodes", .handler = handle_connect, .args_spec = args_spec_connect, .args_count = 2},
    {.name = "exit", .help = "...", .handler = handle_exit, .args_count = 0}
};

int main(void) {
    Graph* graph = graph_new(IM_INIT_CAP);
    if (!graph) {
        printf("Failed to create graph\n");
        return 1;
    }
    size_t argc = sizeof(cmds) / sizeof(cli_cmd_t);
    cli_app_t* app = cli_app_init(graph, cmds, argc, NULL);
    if (!app) {
        printf("Failed to create app\n");
        return 1;
    }
    cli_app_run(app);
    Graph* g = app->context;
    graph_free(g);
    cli_app_destroy(app);
    return 0;
}