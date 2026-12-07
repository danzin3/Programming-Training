#include<string>
using namespace std;
class Solution {
public:
    int minimumBuckets(string hamsters) {
        int ans = 0, n = hamsters.length();
        for(int i = 0; i < n; i++) {
            if(hamsters[i] == 'H') {
                if(i + 1 < n && hamsters[i + 1] == '.') {
                    ans++;
                    i += 2;
                } else if (i - 1 >= 0 && hamsters[i - 1] == '.') {
                    ans++;
                } else {
                    return -1;
                }
            }
        }
        return ans;
    }
};

/**
   if(i + 1 < n && hamsters[i + 1] == '.')
   if (i - 1 >= 0 && hamsters[i - 1] == '.')
   Essa e uma tecnica chamada: curto-circuito (short-circuit evaluation)
   Em C++, quando você escreve condicao1 && condicao2, o compilador avalia
   da esquerda para a direita. Se a condicao1 for falsa,
   ele nem sequer executa a condicao2 (não acessa a memória).
 */
