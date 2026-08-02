#include <iostream>
#include <vector>
#include <string>
#include <iomanip>

using namespace std;

typedef uint64_t uint64;

// SHA-512 Right Rotate
uint64 rotr(uint64 x, uint64 n) {
    return (x >> n) | (x << (64 - n));
}

// SHA-512 Sigma0 function used for message schedule
uint64 sigma0(uint64 x) {
    return rotr(x, 1) ^ rotr(x, 8) ^ (x >> 7);
}

// SHA-512 Sigma1 function used for message schedule
uint64 sigma1(uint64 x) {
    return rotr(x, 19) ^ rotr(x, 61) ^ (x >> 6);
}

int main() {
    // --- a. Prepare a message (Using name as input) ---
    string name = "Aniket Kundu";
    cout << "Input Name: " << name << endl;

    // A block in SHA-512 is 1024 bits (128 bytes)
    // We represent the message schedule W as an array of 80 64-bit words
    vector<uint64> W(80, 0);

    // Fill W0 - W15 with the message data (Big Endian)
    for (size_t i = 0; i < name.length() && i < 128; ++i) {
        // Shift bits into the correct 64-bit word
        W[i / 8] |= (uint64)(unsigned char)name[i] << (56 - (i % 8) * 8);
    }

    // --- b. Derive Word W16 ---
    // Formula: W[i] = sigma1(W[i-2]) + W[i-7] + sigma0(W[i-15]) + W[i-16]
    int i = 16;
    W[i] = sigma1(W[i - 2]) + W[i - 7] + sigma0(W[i - 15]) + W[i - 16];

    cout << "--------------------------------------" << endl;
    cout << "Word W16 (Hex): 0x" << hex << setfill('0') << setw(16) << W[i] << endl;
    cout << "--------------------------------------" << endl;

    return 0;
}