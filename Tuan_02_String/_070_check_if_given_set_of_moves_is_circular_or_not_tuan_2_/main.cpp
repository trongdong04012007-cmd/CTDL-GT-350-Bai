#include <cassert>
#include <iostream>
#include <string>

// Kiem tra chuoi buoc di chuyen cua robot co tao thanh vong tron (quay ve goc (0, 0)) hay khong.
// Quy uoc: 'M' hoac 'G' la tien 1 buoc, 'L' la re trai 90 do, 'R' la re phai 90 do.
bool isCircularMoves(const std::string& moves) {
    // Huong: 0 = Bac (N), 1 = Dong (E), 2 = Nam (S), 3 = Tay (W)
    const int dx[4] = {0, 1, 0, -1};
    const int dy[4] = {1, 0, -1, 0};

    int x = 0;
    int y = 0;
    int dir = 0; // Ban dau dat tai (0, 0) huong ve phia Bac

    for (size_t i = 0; i < moves.size(); ++i) {
        char cmd = moves[i];
        if (cmd == 'R') {
            dir = (dir + 1) % 4;
        } else if (cmd == 'L') {
            dir = (dir + 3) % 4; // Tuong duong (dir - 1 + 4) % 4
        } else if (cmd == 'M' || cmd == 'G') {
            x += dx[dir];
            y += dy[dir];
        }
    }

    return (x == 0 && y == 0);
}

int main() {
    // Test 1: Chuoi buoc di tao thanh hinh vuong khep kin ve goc ("MMRMMRMMRMM")
    {
        std::string moves = "MMRMMRMMRMM";
        bool result = isCircularMoves(moves);
        bool expected = true;
        std::cout << "Test 1 - Input: \"" << moves << "\"\n";
        std::cout << "  Output: " << (result ? "true" : "false")
                  << ", Expected: " << (expected ? "true" : "false") << "\n";
        assert(result == expected);
    }

    // Test 2: Chuoi buoc di khong quay ve (0, 0) ("MRMLMRM")
    {
        std::string moves = "MRMLMRM";
        bool result = isCircularMoves(moves);
        bool expected = false;
        std::cout << "Test 2 - Input: \"" << moves << "\"\n";
        std::cout << "  Output: " << (result ? "true" : "false")
                  << ", Expected: " << (expected ? "true" : "false") << "\n";
        assert(result == expected);
    }

    // Test 3: Truong hop bien - chuoi rong "" va chi xoay tai cho "LLRR"
    {
        bool resEmpty = isCircularMoves("");
        bool resSpin = isCircularMoves("LLRR");
        std::cout << "Test 3 - Input: \"\" and \"LLRR\"\n";
        std::cout << "  Output: " << (resEmpty ? "true" : "false") << ", "
                  << (resSpin ? "true" : "false")
                  << " | Expected: true, true\n";
        assert(resEmpty == true);
        assert(resSpin == true);
    }

    // Test 4: Truong hop dac biet - dung ky hieu 'G' va di tien roi lui ve goc ("GLLG")
    {
        std::string moves = "GLLG";
        bool result = isCircularMoves(moves);
        bool expected = true;
        std::cout << "Test 4 - Input: \"" << moves << "\"\n";
        std::cout << "  Output: " << (result ? "true" : "false")
                  << ", Expected: " << (expected ? "true" : "false") << "\n";
        assert(result == expected);
    }

    std::cout << "All tests passed!\n";
    return 0;
}
