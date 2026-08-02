/**
 *    author: Anicetus_7
**/
#include <bits/stdc++.h>
using namespace std;

class GF{
    private:
    static constexpr int nbits = 8;
    static constexpr int irreducible= 0b00011011; // 27
    int num;
    public:
    GF(int num): num(num) {}
    GF(const GF& obj){
        num = obj.num;
    }
    GF(GF&& obj){
        num = obj.num;
    }
    GF& operator=(const GF& obj){
        if(this != &obj){
            num  = obj.num;
        }
        return *this;
    }
    GF& operator=(GF&& obj){
        if(this != &obj){
            num  = obj.num;
        }
        return *this;
    }
    
    GF operator+(const GF& obj){
        GF res(0);
        for(int bit = 0; bit< 8; bit++){
            int temp = ( (obj.num&(1<<bit)) ^ (num&(1<<bit)) );
            res = res + temp;
        }
        return res;
    }
    GF operator*(const GF& obj){
        int a = num;
        int b = obj.num;
        int res = 0;
        
        for(int bit = 0; bit < 8; bit++){
            if(b & 1){
                res ^= a; // Addition in GF is XOR
            }
            
            int tmp = a & 0x80; // Check 8th bit before shifting
            a <<= 1;
            
            if(tmp) {
                a ^= irreducible; // Reduce if it overflows
            }
            b >>= 1; // Move to the next bit of the multiplier
        }
        return GF(res & 0xFF); // Clamp strictly to 8 bits
    }
};
