#include <iostream>
#include <vector>
#include <string>
#include <sstream>
#include <iomanip>
#include <cmath>

typedef uint32_t uint32;

// MD5 Transformation Functions
#define F(x, y, z) (((x) & (y)) | (~(x) & (z)))
#define G(x, y, z) (((x) & (z)) | ((y) & ~(z)))
#define H(x, y, z) ((x) ^ (y) ^ (z))
#define I(x, y, z) ((y) ^ ((x) | ~(z)))

// Left rotate bits
#define LEFT_ROTATE(x, n) (((x) << (n)) | ((x) >> (32 - (n))))

class MD5 {
private:
    uint32 state[4]; // A, B, C, D
    const uint32 S[64] = {
        7, 12, 17, 22, 7, 12, 17, 22, 7, 12, 17, 22, 7, 12, 17, 22,
        5, 9, 14, 20, 5, 9, 14, 20, 5, 9, 14, 20, 5, 9, 14, 20,
        4, 11, 16, 23, 4, 11, 16, 23, 4, 11, 16, 23, 4, 11, 16, 23,
        6, 10, 15, 21, 6, 10, 15, 21, 6, 10, 15, 21, 6, 10, 15, 21
    };
    uint32 K[64];

    void transform(const uint8_t block[64]) {
        uint32 a = state[0], b = state[1], c = state[2], d = state[3];
        uint32 M[16];

        // Decode 64 bytes into 16 uint32 words (Little Endian)
        for (int i = 0, j = 0; i < 16; i++, j += 4)
            M[i] = ((uint32)block[j]) | (((uint32)block[j+1]) << 8) |
                   (((uint32)block[j+2]) << 16) | (((uint32)block[j+3]) << 24);

        for (int i = 0; i < 64; i++) {
            uint32 f, g;
            if (i < 16) { f = F(b, c, d); g = i; }
            else if (i < 32) { f = G(b, c, d); g = (5 * i + 1) % 16; }
            else if (i < 48) { f = H(b, c, d); g = (3 * i + 5) % 16; }
            else { f = I(b, c, d); g = (7 * i) % 16; }

            uint32 temp = d;
            d = c;
            c = b;
            b = b + LEFT_ROTATE((a + f + K[i] + M[g]), S[i]);
            a = temp;
        }

        state[0] += a; state[1] += b; state[2] += c; state[3] += d;
    }

public:
    MD5() {
        state[0] = 0x67452301; state[1] = 0xefcdab89;
        state[2] = 0x98badcfe; state[3] = 0x10325476;
        for (int i = 0; i < 64; i++) K[i] = (uint32)(pow(2, 32) * abs(sin(i + 1)));
    }

    std::string compute(std::string msg) {
        size_t orig_len = msg.length();
        msg += (char)0x80; // Padding bit '1'
        while ((msg.length() * 8) % 512 != 448) msg += (char)0x00;

        // Append original length as 64-bit little-endian
        uint64_t bits = (uint64_t)orig_len * 8;
        for (int i = 0; i < 8; i++) msg += (char)((bits >> (i * 8)) & 0xFF);

        for (size_t i = 0; i < msg.length(); i += 64)
            transform((const uint8_t*)&msg[i]);

        std::stringstream ss;
        for (int i = 0; i < 4; i++)
            for (int j = 0; j < 4; j++)
                ss << std::hex << std::setw(2) << std::setfill('0') << ((state[i] >> (j * 8)) & 0xFF);
        return ss.str();
    }
};

int main() {
    MD5 md5;
    std::string input = "The quick brown fox jumps over the lazy dog";
    std::cout << "Input: " << input << "\nMD5:   " << md5.compute(input) << std::endl;
    return 0;
}