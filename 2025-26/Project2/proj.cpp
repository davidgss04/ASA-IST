/***************************************************************************************/
/* IST - ASA 25/26 - Proj 2 - tp11 - Afonso Batos ist1111139 - David Santos ist1107192 */
/***************************************************************************************/
#include <iostream>
#include <vector>
#include <stack>
#include <algorithm>
#define WHITE 0
#define GRAY 1
#define BLACK 2
using namespace std;

struct crossing {
    int id;
    int topologic_id;
    int color;
    vector<int> connected_nodes;
};

struct out {
    int a, b;
};

int main() {
    std::ios::sync_with_stdio(0);
    std::cin.tie(0);
    int n, m, m1, m2, k;
    cin >> n; //número de cruzamentos
    cin >> m; //número de camiões
    cin >> m1 >> m2; //gama dos números de camiões
    cin >> k;
    vector<crossing> dag(n + 1);
    vector<crossing> topologic_order(n + 1);

    for (int i = 1; i <= n; i++) {
        dag[i].id = i;
        dag[i].color = WHITE;
    }

    for (int i = 0; i < k; i++) {
        int a, b;
        cin >> a >> b;
        dag[a].connected_nodes.push_back(b);
    }

    //DFS
    int t_order = n;
    for (int start = 1; start <= n; start++) {
        if (dag[start].color != WHITE) continue;
        stack<pair<int, size_t>> st;
        st.push({start, 0});
        dag[start].color = GRAY;
        while (!st.empty()) {
            int u = st.top().first;
            size_t &idx = st.top().second;

            if (idx < dag[u].connected_nodes.size()) {
                int v = dag[u].connected_nodes[idx++];
                if (dag[v].color == WHITE) {
                    dag[v].color = GRAY;
                    st.push({v, 0});
                }
            } else {
                dag[u].color = BLACK;
                dag[u].topologic_id = t_order;
                topologic_order[t_order] = dag[u];
                t_order--;
                st.pop();
            }
        }
    }

    int gama_size = m2 - m1 + 1;
    vector<vector<out>> output(gama_size);
    vector<int> ways(n + 1);
    vector<char> has_path(n + 1);

    //Dynamic Programming
    for (int v = 1; v <= n; v++) {
        fill(ways.begin(), ways.end(), 0);
        fill(has_path.begin(), has_path.end(), 0);

        ways[v] = 1;
        has_path[v] = 1;

        for (int u = v; u <= n; u++) {
            if (!has_path[u]) continue;

            crossing &U = topologic_order[u];
            for (int node : U.connected_nodes) {
                int w = dag[node].topologic_id;

                has_path[w] = 1;
                ways[w] += ways[u];
                if (ways[w] >= m) {ways[w] -= m;}
            }
        }
        for (int s = v + 1; s <= n; s++) {
            if (has_path[s]) {
                int truck = 1 + ways[s];
                if (truck >= m1 && truck <= m2) {
                    output[truck - m1].push_back({topologic_order[v].id, topologic_order[s].id});
                }
            }
        }
    }
    for (int i = 0; i < gama_size; i++) {
        cout << 'C' << i + m1;

        sort(output[i].begin(), output[i].end(),
            [](const out &x, const out &y) {return (x.a != y.a) ? x.a < y.a : x.b < y.b;});

        for (const out &p : output[i]) {
            cout << ' ' << p.a << ',' << p.b;
        }
        cout << '\n';
    }
    return 0;
}