#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

typedef struct {
    int from;
    int to;
} Edge;

int main(void) {
    int vertex_count;
    int edge_count;

    if (scanf("%d %d", &vertex_count, &edge_count) != 2 ||
        vertex_count < 0 || edge_count < 0) {
        fprintf(stderr, "Expected non-negative vertex and edge counts.\n");
        return EXIT_FAILURE;
    }

    if ((size_t)vertex_count > SIZE_MAX / sizeof(unsigned char) ||
        (size_t)edge_count > SIZE_MAX / sizeof(Edge)) {
        fprintf(stderr, "Graph is too large.\n");
        return EXIT_FAILURE;
    }

    Edge *edges = edge_count > 0
        ? malloc((size_t)edge_count * sizeof(*edges))
        : NULL;
    unsigned char *in_cover = vertex_count > 0
        ? calloc((size_t)vertex_count, sizeof(*in_cover))
        : NULL;

    if ((edge_count > 0 && edges == NULL) ||
        (vertex_count > 0 && in_cover == NULL)) {
        fprintf(stderr, "Unable to allocate memory for the graph.\n");
        free(edges);
        free(in_cover);
        return EXIT_FAILURE;
    }

    for (int i = 0; i < edge_count; i++) {
        int from;
        int to;
        if (scanf("%d %d", &from, &to) != 2 ||
            from < 1 || from > vertex_count ||
            to < 1 || to > vertex_count) {
            fprintf(stderr, "Each edge must contain two valid 1-based vertex IDs.\n");
            free(edges);
            free(in_cover);
            return EXIT_FAILURE;
        }
        edges[i].from = from - 1;
        edges[i].to = to - 1;
    }

    /*
     * Choose both endpoints of each uncovered edge. The chosen edges are
     * disjoint, so this cover is at most twice the size of an optimal cover.
     */
    for (int i = 0; i < edge_count; i++) {
        int from = edges[i].from;
        int to = edges[i].to;
        if (!in_cover[from] && !in_cover[to]) {
            in_cover[from] = 1;
            in_cover[to] = 1;
        }
    }

    int cover_size = 0;
    for (int i = 0; i < vertex_count; i++) {
        cover_size += in_cover[i] != 0;
    }

    printf("Approximate vertex cover (2-approximation)\n");
    printf("Size: %d\n", cover_size);
    printf("Vertices (1-based):");
    for (int i = 0; i < vertex_count; i++) {
        if (in_cover[i]) {
            printf(" %d", i + 1);
        }
    }
    putchar('\n');

    free(edges);
    free(in_cover);
    return EXIT_SUCCESS;
}