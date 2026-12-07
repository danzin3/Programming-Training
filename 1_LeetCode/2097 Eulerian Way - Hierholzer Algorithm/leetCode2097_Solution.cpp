#include <vector>
#include <unordered_map>
#include <stack>
#include <algorithm>

using namespace std;

class Solution {
public:
    vector<vector<int>> validArrangement(vector<vector<int>>& pairs) {
        int n = pairs.size();
        
        // Lista de adjacência (cada vetor funciona como uma pilha de vizinhos)
        unordered_map<int, vector<int>> adj;
        // Grau de entrada (in-degree) e grau de saída (out-degree)
        unordered_map<int, int> inDeg, outDeg;
        
        // Pré-aloca buckets nos mapas para acelerar inserções em O(1)
        adj.reserve(n);
        inDeg.reserve(n);
        outDeg.reserve(n);
        
        for (const auto& p : pairs) {
            int u = p[0], v = p[1];
            adj[u].push_back(v);
            outDeg[u]++;
            inDeg[v]++;
        }
        
        // 1. Encontrar o nó inicial (onde outDeg - inDeg == 1)
        // Se for um ciclo fechado, qualquer nó inicial serve (padrão: pairs[0][0])
        int startNode = pairs[0][0];
        for (const auto& entry : outDeg) {
            int node = entry.first;
            if (outDeg[node] - inDeg[node] == 1) {
                startNode = node;
                break;
            }
        }
        
        // 2. Algoritmo de Hierholzer Iterativo (evita estouro de pilha recursiva para N = 10^5)
        stack<int> st;
        st.push(startNode);
        
        vector<int> path;
        path.reserve(n + 1);
        
        while (!st.empty()) {
            int u = st.top();
            auto& neighbors = adj[u];
            
            if (!neighbors.empty()) {
                // Pega o próximo vizinho e já consome a aresta em O(1)
                int v = neighbors.back();
                neighbors.pop_back();
                st.push(v);
            } else {
                // Beco sem saída: registra o nó na volta (pós-ordem)
                path.push_back(u);
                st.pop();
            }
        }
        
        // 3. O caminho foi gravado de trás para frente: inverte e monta os pares
        reverse(path.begin(), path.end());
        
        vector<vector<int>> ans;
        ans.reserve(n);
        for (int i = 0; i < n; i++) {
            ans.push_back({path[i], path[i + 1]});
        }
        
        return ans;
    }
};
