
#include <stdio.h>
#include <stdlib.h>


struct Edge {
    int u, v, weight;
};


struct Subset {
    int parent;
    int rank;
};


int find(struct Subset subsets[], int i) {
    if (subsets[i].parent != i)
        subsets[i].parent = find(subsets, subsets[i].parent);
    return subsets[i].parent;
}


void Union(struct Subset subsets[], int x, int y) {
    int rootX = find(subsets, x);
    int rootY = find(subsets, y);

    if (subsets[rootX].rank < subsets[rootY].rank)
        subsets[rootX].parent = rootY;
    else if (subsets[rootX].rank > subsets[rootY].rank)
        subsets[rootY].parent = rootX;
    else {
        subsets[rootY].parent = rootX;
        subsets[rootX].rank++;
    }
}

int compareEdges(const void* a, const void* b) {
    return ((struct Edge*)a)->weight - ((struct Edge*)b)->weight;
}

int main() {
    int V, E;

    printf("Enter number of vertices: ");
    scanf("%d", &V);

    printf("Enter number of edges: ");
    scanf("%d", &E);

    struct Edge edges[E];

    printf("Enter edges in format: u v weight (vertices from 0 to %d)\n", V - 1);
    for (int i = 0; i < E; i++) {
        scanf("%d %d %d", &edges[i].u, &edges[i].v, &edges[i].weight);
    }

   
    qsort(edges, E, sizeof(struct Edge), compareEdges);

  
    struct Subset subsets[V];
    for (int v = 0; v < V; v++) {
        subsets[v].parent = v;
        subsets[v].rank = 0;
    }

    printf("\nMinimum Spanning Tree (MST) edges:\n");

    int mstCost = 0;
    int edgesAdded = 0;

    for (int i = 0; i < E && edgesAdded < V - 1; i++) {
        int u = edges[i].u;
        int v = edges[i].v;

        int setU = find(subsets, u);
        int setV = find(subsets, v);

        if (setU != setV) {
            printf("%d -- %d  weight: %d\n", u, v, edges[i].weight);
            mstCost += edges[i].weight;
            edgesAdded++;

            Union(subsets, setU, setV);
        }
    }

    printf("\nTotal cost of MST: %d\n", mstCost);

    return 0;
}

