#include <stdio.h>
#include <stdlib.h>
#define MAX(a, b) (a >= b ? a : b)

typedef struct Vertex {
    int id;
    int scc_id;
    int* pointed_by; /* array with all the vertexes that point to this one*/
    int size_by; 
    int* pointing_to; /* array with all the vertexes this one is pointing to*/
    int size_to;
} Vertex;

typedef struct SCC {
    int id;
    int added_after; /* flag to check if this SCC has already been added to the connects_to array of other SCC */
    int added_before; /* flag to check if this SCC has already been added to the connected_to array of other SCC */
    int* connects_to; /* array with all the scc this one is pointing to*/
    int n_forward; /*size of the connects_to array*/
    int* connected_by; /* array with all the scc that point to this one*/
    int n_back; /*size of the connected_by array*/
    int* vertexes; /* array with all the vertexes that make up the scc*/
    int size; /* number of vertexes in the scc*/
} SCC;

Vertex* total = NULL;
int size_total;
SCC* dag = NULL;
int dag_size;

void free_total() {
    for (int i = 0; i < size_total; i++) {
        if (total[i].size_by > 0) {
            free(total[i].pointed_by);
        }
        if (total[i].size_to > 0) {
            free(total[i].pointing_to);
        }
    }
    free(total);
}

void free_dag() {
    for (int i = 0; i < dag_size; i++) {
        if (dag[i].size > 0) {
            free(dag[i].vertexes);
        }
        if (dag[i].n_forward > 0) {
            free(dag[i].connects_to);
        }
        if (dag[i].n_back > 0) {
            free(dag[i].connected_by);
        }
    }
    free(dag); 
}

void addVertex(int x, int y) {
    Vertex* _x = &total[x - 1];
    if (_x->size_to == 0) {
        _x->pointing_to = (int*) malloc(sizeof(int));
    }
    else {
        _x->pointing_to = (int*) realloc(_x->pointing_to, sizeof(int) * (_x->size_to + 1));
    }
    _x->pointing_to[_x->size_to] = y;
    _x->size_to++;
    Vertex* _y = &total[y - 1];
    if (_y->size_by == 0) {
        _y->pointed_by = (int*) malloc(sizeof(int));
    }
    else {
        _y->pointed_by = (int*) realloc(_y->pointed_by, sizeof(int) * (_y->size_by + 1));
    }
    _y->pointed_by[_y->size_by] = x;
    _y->size_by++;    
}

void connectSCC_after(int id, int destination) {
    SCC* target = &dag[destination - 1];
    int size = target->n_forward;
    if (size == 0) {
        target->connects_to = (int*) malloc(sizeof(int));
    }
    else {
        target->connects_to = (int*) realloc(target->connects_to, sizeof(int) * (size + 1));
    }
    target->connects_to[size] = id;
    target->n_forward++;
}

void connectSCC_before(int id, int destination) {
    SCC* target = &dag[destination - 1];
    int size = target->n_back;
    if (size == 0) {
        target->connected_by = (int*) malloc(sizeof(int));
    }
    else {
        target->connected_by = (int*) realloc(target->connected_by, sizeof(int) * (size + 1));
    }
    target->connected_by[size] = id;
    target->n_back++;
}


// Function to perform DFS
void DFS(int v, int* visited, int* stack, int* stackSize) {
    visited[v] = 1;

    for (int i = 0; i < total[v].size_to; i++) {
        int adjacentVertex = total[v].pointing_to[i];
        if (!visited[adjacentVertex - 1]) {
            DFS(adjacentVertex - 1, visited, stack, stackSize);
        }
    }

    stack[(*stackSize)++] = v;
}

// Function to perform reverse DFS
void reverseDFS(int v, int* visited, int sccId, int* sccGroup) {
    visited[v] = 1;
    total[v].scc_id = sccId;
    
    sccGroup[v] = sccId;

    for (int i = 0; i < total[v].size_by; i++) {
        int adjacentVertex = total[v].pointed_by[i];
        if (!visited[adjacentVertex - 1]) {
            reverseDFS(adjacentVertex - 1, visited, sccId, sccGroup);
        }
    }
}

// Function to find and print SCCs
void findSCCs() {
    int* stack = (int*)malloc(size_total * sizeof(int));
    int stackSize = 0;

    int* visited = (int*)malloc(size_total * sizeof(int));
    for (int i = 0; i < size_total; i++) {
        visited[i] = 0;
    }

    // Step 1: Perform DFS and fill the stack
    for (int i = 0; i < size_total; i++) {
        if (!visited[i]) {
            DFS(i, visited, stack, &stackSize);
        }
    }

    // Reset visited array for the second DFS
    for (int i = 0; i < size_total; i++) {
        visited[i] = 0;
    }

    // Allocate an array to store SCC group information
    int* sccGroup = (int*)malloc(size_total * sizeof(int));

    // Step 2: Perform reverse DFS using the stack
    int sccId = 0;
    for (int i = stackSize - 1; i >= 0; i--) {
        int vertex = stack[i];
        if (!visited[vertex]) {
            sccId++;
            reverseDFS(vertex, visited, sccId, sccGroup);
            //printf("SCC %d: ", sccId);
            if (dag_size == 0) {
                dag = (SCC*) malloc(sizeof(SCC));
            }
            else {
                dag = (SCC*) realloc(dag, sizeof(SCC) * (sccId));
            }
            dag[sccId-1].id = sccId;
            dag[sccId-1].added_after = 0;
            dag[sccId-1].added_before = 0;
            dag[sccId-1].connects_to = NULL;
            dag[sccId-1].n_forward = 0;
            dag[sccId-1].connected_by = NULL;
            dag[sccId-1].n_back = 0;
            dag[sccId-1].size = 0;
            dag[sccId-1].vertexes = NULL;
            dag_size++;

            for (int j = 0; j < size_total; j++) {
                if (sccGroup[j] == sccId) {
                    //printf("%d ", j + 1);
                    int size = dag[sccId-1].size;
                    if (size == 0) {
                        dag[sccId-1].vertexes = (int*) malloc(sizeof(int));
                    }
                    else {
                        dag[sccId-1].vertexes = (int*) realloc(dag[sccId-1].vertexes, sizeof(int) * (size + 1));
                    }
                    dag[sccId-1].vertexes[size] = j + 1;
                    dag[sccId-1].size++;
                }
            }
            //printf("\n");
        }
    }

    free(stack);
    free(visited);
    free(sccGroup);
}

void buildDAG() {
    // Create an array to store the indices of vertices in each SCC
    int* sccIndices = (int*)malloc(size_total * sizeof(int));

    // Iterate over SCCs in topological order
    for (int i = dag_size - 1; i >= 0; i--) {
        SCC scc = dag[i];
        int id = scc.id;

        // Iterate over vertices in the SCC
        for (int j = 0; j < scc.size; j++) {
            Vertex v = total[scc.vertexes[j] - 1];
            int s1 = v.size_by;
            int s2 = v.size_to;
            int* a1 = v.pointed_by;
            int* a2 = v.pointing_to;

            // Check for each vertex pointing to this one
            for (int k = 0; k < s1; k++) {
                int scc_id = total[a1[k] - 1].scc_id;

                // Connect the current SCC to the SCC that points to it
                if (scc_id != id && !dag[scc_id - 1].added_before) {
                    connectSCC_before(scc_id, id);
                    dag[scc_id - 1].added_before = 1;
                }
            }

            // Check for each vertex this one is pointing to
            for (int l = 0; l < s2; l++) {
                int scc_id = total[a2[l] - 1].scc_id;

                // Connect the current SCC to the SCC that points to it
                if (scc_id != id && !dag[scc_id - 1].added_after) {
                    connectSCC_after(scc_id, id);
                    dag[scc_id - 1].added_after = 1;
                }
            }

            // Track the index of each vertex in its SCC
            sccIndices[v.id - 1] = j;
        }

        // Reset the 'added_before' flag for the next iteration
        for (int j = 0; j < dag_size; j++) {
            dag[j].added_before = 0;
            dag[j].added_after = 0;
        }
    }

    free(sccIndices);
}

int longestPathInDAGUtil(int v, int* visited, int* dp) {
    if (visited[v]) {
        return dp[v];
    }

    visited[v] = 1;

    int maxPath = 0;

    // Iterate over the SCCs this SCC is pointing to
    for (int i = 0; i < dag[v].n_forward; i++) {
        int nextSCC = dag[v].connects_to[i] - 1;
        maxPath = MAX(maxPath, longestPathInDAGUtil(nextSCC, visited, dp));
    }

    dp[v] = maxPath + 1;

    return dp[v];
}

int longestPathInDAG() {
    int* visited = (int*)malloc(dag_size * sizeof(int));
    int* dp = (int*)malloc(dag_size * sizeof(int));

    for (int i = 0; i < dag_size; i++) {
        visited[i] = 0;
        dp[i] = -1;
    }

    int longestPath = 0;

    // Iterate over SCCs and find the longest path starting from each SCC
    for (int i = 0; i < dag_size; i++) {
        if (!visited[i]) {
            longestPath = MAX(longestPath, longestPathInDAGUtil(i, visited, dp));
        }
    }

    free(visited);
    free(dp);

    return longestPath - 1;
}

void print_dag() {
    for (int i = 0; i < dag_size; i++) {
        printf("SCC: %d\n", dag[i].id);
        printf("Vértices (amigos) neste SCC: ");
        for (int k = 0; k < dag[i].size; k++) {
            printf("%d ", dag[i].vertexes[k]);
        }
        printf("\n");
        printf("IDs de SCCs q este vai conectar: ");
        for (int j = 0; j < dag[i].n_forward; j++) {
            printf("%d ", dag[i].connects_to[j]);
        }
        printf("\n");
        printf("IDs de SCCs q conectam-se a este SCC: ");
        for (int l = 0; l < dag[i].n_back; l++) {
            printf("%d ", dag[i].connected_by[l]);
        }
        printf("\n\n");        
    }    
}

int main() {
    int n;
    int m;
    scanf("%d %d", &n, &m);
    size_total = n;
    total = (Vertex*) malloc(n * sizeof(Vertex));
    for (int i = 0; i < n; i++) {
        total[i].id = i + 1;
        total[i].scc_id = 0;
        total[i].pointed_by = NULL;
        total[i].size_by = 0;
        total[i].pointing_to = NULL;
        total[i].size_to = 0;
    }

    for (int j = 0; j < m; j++) {
        int x, y;
        scanf("%d %d", &x, &y);
        addVertex(x, y);
    }

    //printf("SCC:\n");
    findSCCs();
    buildDAG();
    //print_dag();
    int longest_path = longestPathInDAG();
    printf("%d\n", longest_path);
    free_total();
    free_dag();
    return 0;
}
