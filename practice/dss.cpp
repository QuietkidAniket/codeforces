#include <iostream>
#include <cmath>

using namespace std;

// Simple modular exponentiation: (base^exp) % mod
long long power(long long base, long long exp, long long mod) {
    long long res = 1;
    base %= mod;
    while (exp > 0) {
        if (exp % 2 == 1) res = (res * base) % mod;
        base = (base * base) % mod;
        exp /= 2;
    }
    return res;
}

// Simple modular inverse using Fermat's Little Theorem
long long modInverse(long long n, long long mod) {
    return power(n, mod - 2, mod);
}

int main() {
    // 1. Setup (Global Public Key Components)
    long long p = 711; // Prime number
    long long q = 71;  // Prime divisor
    long long g = 11;  // Generator
    
    cout << "--- DSS Initialization ---" << endl;
    
    // 2. User Private/Public Keys
    long long x = 12; // Private Key (chosen by sender)
    long long y = power(g, x, p); // Public Key (shared with verifier)
    
    cout << "Public Key (y): " << y << endl;

    // 3. Signing Process (Sender)
    long long M = 55; // The "Message" or Hash of the legal document
    long long k = 15; // Random per-message secret
    
    // Calculate r = (g^k mod p) mod q
    long long r = power(g, k, p) % q;
    
    // Calculate s = [k^-1 * (H(M) + x*r)] mod q
    long long k_inv = modInverse(k, q);
    long long s = (k_inv * (M + x * r)) % q;
    
    cout << "Signature: (r=" << r << ", s=" << s << ")" << endl;

    // 4. Verification Process (Receiver)
    long long w = modInverse(s, q);
    long long u1 = (M * w) % q;
    long long u2 = (r * w) % q;
    
    // v = [(g^u1 * y^u2) mod p] mod q
    long long v = ((power(g, u1, p) * power(y, u2, p)) % p) % q;
    
    cout << "Verification Value (v): " << v << endl;

    if (v == r) {
        cout << "SUCCESS: The signature is valid. Party identity verified." << endl;
    } else {
        cout << "FAILURE: Invalid signature or tampered message." << endl;
    }

    return 0;
}