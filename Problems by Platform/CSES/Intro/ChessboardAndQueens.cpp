#include <string>
#include <iostream> 
#include <array>
using namespace std;
using u64 = unsigned long long;


bool at(u64 board, int i, int j) { return (1ULL << (8*i + j)) & board; }
void set(u64& board, int i, int j) { board |= (1ULL << (8*i + j)); }  

constexpr array<array<u64, 8>, 8> queen_attacks = []() {
    array<array<u64, 8>, 8> a{};
    for (int i = 0; i < 8; i++) {
        for (int j = 0; j < 8; j++) {
            u64 col = u64(0x0101010101010101) << j;
            u64 row = u64(0xFF) << 8*i; 
            u64 diag1 = u64(0x8040201008040201); 
            int dist = i-j;
            if (dist >= 0) diag1 <<=  dist * 8;
            else           diag1 >>= -dist * 8;
            dist = i - (7-j);
            u64 diag2 = u64(0x0102040810204080);
            if (dist >= 0) diag2 <<=  dist * 8;
            else           diag2 >>= -dist * 8;

            a[i][j] = col | row | diag1 | diag2; 
        }
    }
    return a;
}();

u64 search(u64 board, int i) {
    if (i == 7) return 1;
    u64 moves = 0;
    for (int j = 0; j < 8; j++) {
        if (!at(board, i+1, j))
            moves += search(board | queen_attacks[i+1][j], i+1);
    }
    return moves;
}
int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    u64 board = 0;
    for (int i = 0; i < 8; i++) {
        string row; cin >> row;
        for (int j = 0; j < 8; j++) 
            if (row[j] == '*') set(board, i, j);
    }
    u64 moves = search(board, -1);
    cout << moves;
}