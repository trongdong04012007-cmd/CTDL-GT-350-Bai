#include <cassert>
#include <cctype>
#include <iostream>
#include <string>

// Kiem tra mot cau co dung cu phap theo cac quy tac chuan hay khong:
// 1. Bat dau bang chu cai in hoa (A-Z).
// 2. Ket thuc bang dau cham ('.') va khong co dau cham o giua cau.
// 3. Khong co hai khoang trang lien tiep va khong co khoang trang ngay truoc dau cham.
// 4. Khong co hai chu cai in hoa lien tiep.
// 5. Chu cai in hoa chi duoc xuat hien o dau cau hoac ngay sau khoang trang.
bool isValidSentence(const std::string& sentence) {
    size_t n = sentence.size();
    // Cau hop le phai co it nhat 2 ky tu (vd: "A.") va bat dau bang chu hoa, ket thuc bang '.'
    if (n < 2) {
        return false;
    }
    if (!std::isupper(static_cast<unsigned char>(sentence[0]))) {
        return false;
    }
    if (sentence[n - 1] != '.') {
        return false;
    }

    // Trang thai truoc do: 0 = chu hoa, 1 = khoang trang, 2 = chu thuong
    int prevState = 0;

    for (size_t i = 1; i < n; ++i) {
        unsigned char ch = static_cast<unsigned char>(sentence[i]);

        if (ch == '.') {
            // Dau cham chi duoc phep o cuoi cau va khong duoc dung sau khoang trang
            return (i == n - 1) && (prevState != 1);
        } else if (ch == ' ') {
            // Khong cho phep hai khoang trang lien tiep
            if (prevState == 1) {
                return false;
            }
            prevState = 1;
        } else if (std::isupper(ch)) {
            // Chu hoa khong duoc dung ngay sau chu hoa hoac chu thuong
            if (prevState == 0 || prevState == 2) {
                return false;
            }
            prevState = 0;
        } else if (std::islower(ch)) {
            // Chu thuong hop le sau chu hoa, khoang trang, hoac chu thuong
            prevState = 2;
        } else {
            // Ky tu khong thuoc tap ky tu cho phep
            return false;
        }
    }

    return false;
}

int main() {
    // Test 1: Cac cau dung cu phap
    {
        std::string s1 = "I love cinema.";
        std::string s2 = "The vertex is S.";
        std::string s3 = "A.";
        bool o1 = isValidSentence(s1);
        bool o2 = isValidSentence(s2);
        bool o3 = isValidSentence(s3);

        std::cout << "Test 1\nInput: \"" << s1 << "\", \"" << s2 << "\", \"" << s3 << "\"\n";
        std::cout << "Output: " << (o1 ? "true" : "false") << ", "
                  << (o2 ? "true" : "false") << ", "
                  << (o3 ? "true" : "false") << "\n";
        std::cout << "Expected: true, true, true\n\n";
        assert(o1 && o2 && o3);
    }

    // Test 2: Vi pham chu hoa lien tiep hoac chu hoa sau chu thuong
    {
        std::string s1 = "My name is KG.";
        std::string s2 = "I lovE cinema.";
        bool o1 = isValidSentence(s1);
        bool o2 = isValidSentence(s2);

        std::cout << "Test 2\nInput: \"" << s1 << "\", \"" << s2 << "\"\n";
        std::cout << "Output: " << (o1 ? "true" : "false") << ", "
                  << (o2 ? "true" : "false") << "\n";
        std::cout << "Expected: false, false\n\n";
        assert(!o1 && !o2);
    }

    // Test 3: Vi pham khoang trang, dau cham, hoac chuoi rong/qua ngan
    {
        std::string s1 = "I love  cinema.";
        std::string s2 = "I love cinema .";
        std::string s3 = "hello world.";
        std::string s4 = "";
        bool o1 = isValidSentence(s1);
        bool o2 = isValidSentence(s2);
        bool o3 = isValidSentence(s3);
        bool o4 = isValidSentence(s4);

        std::cout << "Test 3\nInput: \"" << s1 << "\", \"" << s2 << "\", \"" << s3 << "\", \"" << s4 << "\"\n";
        std::cout << "Output: " << (o1 ? "true" : "false") << ", "
                  << (o2 ? "true" : "false") << ", "
                  << (o3 ? "true" : "false") << ", "
                  << (o4 ? "true" : "false") << "\n";
        std::cout << "Expected: false, false, false, false\n\n";
        assert(!o1 && !o2 && !o3 && !o4);
    }

    // Test 4: Dau cham o giua cau hoac thieu dau cham cuoi cau
    {
        std::string s1 = "GeeksQuiz. is a quiz site.";
        std::string s2 = "I love cinema";
        bool o1 = isValidSentence(s1);
        bool o2 = isValidSentence(s2);

        std::cout << "Test 4\nInput: \"" << s1 << "\", \"" << s2 << "\"\n";
        std::cout << "Output: " << (o1 ? "true" : "false") << ", "
                  << (o2 ? "true" : "false") << "\n";
        std::cout << "Expected: false, false\n\n";
        assert(!o1 && !o2);
    }

    std::cout << "All tests passed!" << std::endl;
    return 0;
}
