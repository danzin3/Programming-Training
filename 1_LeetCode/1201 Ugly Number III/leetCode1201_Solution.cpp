using namespace std;

class Solution {
public:
    long long gcd(long long x, long long y) {
        return y ? gcd(y, x % y) : x;
    }
    long long lcm(long long x, long long y) {
        if (x == 0 || y == 0) return 0;
        return (x / gcd(x, y)) * y;
    }
    int nthUglyNumber(int n, int a, int b, int c) {
        // Usamos long long para evitar overflow no cálculo do MMC (lcm)
        long long la = a, lb = b, lc = c;
        
        long long ab = lcm(la, lb);
        long long ac = lcm(la, lc);
        long long bc = lcm(lb, lc);
        long long abc = lcm(ab, lc);
        
        long long left = 1;
        long long right = 2000000000LL; // Limite máximo garantido pelo enunciado (2 * 10^9)
        
        while (left < right) {
            long long mid = left + (right - left) / 2;
            
            // Princípio da Inclusão-Exclusão: quantos múltiplos <= mid existem
            long long count = (mid / la) + (mid / lb) + (mid / lc)
                            - (mid / ab) - (mid / ac) - (mid / bc)
                            + (mid / abc);
            
            if (count < n) {
                left = mid + 1; // Ainda faltam números, busca na metade direita
            } else {
                right = mid;    // Já temos pelo menos n números, tenta achar um menor
            }
        }
        
        return (int)left;
    }
};
