#include <vector>
#include <algorithm>
#include <climits>

using namespace std;

class Solution {
public:
    long long maximumSaleItems(vector<vector<int>>& items, int budget) {
        int n = items.size();
        
        // 1. Contar frequência de cada factor (1 <= factor <= n)
        vector<int> freq(n + 1, 0);
        long long minPrice = LLONG_MAX;
        
        for (const auto& item : items) {
            freq[item[0]]++;
            minPrice = min(minPrice, (long long)item[1]);
        }
        
        // 2. Calcular quantos múltiplos cada factor possui usando Série Harmônica: O(n log n)
        vector<int> multiplesCount(n + 1, 0);
        for (int f = 1; f <= n; f++) {
            if (freq[f] == 0) continue;
            for (int m = f; m <= n; m += f) {
                multiplesCount[f] += freq[m];
            }
        }
        
        // 3. Agrupar itens úteis que geram ganho duplo (custo = price, ganho = 2 itens)
        // Só faz sentido comprar como "valor 2" se price < 2 * minPrice
        struct Offer {
            long long price;
            long long maxCopies;
            bool operator<(const Offer& other) const {
                return price < other.price;
            }
        };
        
        vector<Offer> doubleOffers;
        doubleOffers.reserve(n);
        
        for (const auto& item : items) {
            int f = item[0];
            long long p = item[1];
            int gain = multiplesCount[f] - 1; // Exclui o próprio item i
            
            if (gain > 0 && p < 2 * minPrice) {
                doubleOffers.push_back({p, gain});
            }
        }
        
        sort(doubleOffers.begin(), doubleOffers.end());
        
        // 4. Compra gulosa dos pacotes de valor 2
        long long remBudget = budget;
        long long totalItems = 0;
        long long lastBoughtPrice = -1;
        
        for (const auto& offer : doubleOffers) {
            if (remBudget < offer.price) break;
            
            long long canBuy = min(offer.maxCopies, remBudget / offer.price);
            totalItems += canBuy * 2;
            remBudget -= canBuy * offer.price;
            
            if (canBuy > 0) {
                lastBoughtPrice = offer.price;
            }
        }
        
        // 5. Gastar o orçamento restante no item mais barato (valor 1)
        long long ans = totalItems + (remBudget / minPrice);
        
        // Caso de borda: verificar se desfazer 1 compra do último pacote "valor 2"
        // libera dinheiro suficiente para comprar 3+ itens avulsos de minPrice
        if (lastBoughtPrice != -1) {
            long long refundBudget = remBudget + lastBoughtPrice;
            long long altAns = (totalItems - 2) + (refundBudget / minPrice);
            ans = max(ans, altAns);
        }
        
        return ans;
    }
};
