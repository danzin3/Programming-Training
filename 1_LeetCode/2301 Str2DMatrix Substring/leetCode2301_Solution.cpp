#include <string>
#include <vector>

using namespace std;

class Solution {
public:
    bool matchReplacement(string s, string sub, vector<vector<char>>& mappings) {
        // 1. Matriz de consulta rápida O(1) usando a tabela ASCII (0 a 127)
        bool podeTrocar[128][128] = {false};
        
        for (const auto& m : mappings) {
            char antigo = m[0];
            char novo = m[1];
            podeTrocar[antigo][novo] = true;
        }
        
        int n = s.size();
        int m = sub.size();
        
        // 2. Desliza 'sub' sobre cada posição inicial válida 'i' em 's'
        for (int i = 0; i <= n - m; ++i) {
            bool encaixou = true;
            
            // 3. Compara caractere por caractere de 'sub' com a fatia de 's'
            for (int j = 0; j < m; ++j) {
                char charSub = sub[j];
                char charS = s[i + j];
                
                // Se não forem iguais E não houver regra de troca direta, falha
                if (charSub != charS && !podeTrocar[charSub][charS]) {
                    encaixou = false;
                    break; // Otimização: abandona esta janela imediatamente
                }
            }
            
            // Se todos os caracteres de 'sub' passaram no teste, achamos a resposta
            if (encaixou) {
                return true;
            }
        }
        
        return false;
    }
};
