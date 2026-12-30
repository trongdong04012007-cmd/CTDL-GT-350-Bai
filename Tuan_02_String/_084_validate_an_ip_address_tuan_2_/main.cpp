#include <cassert>
#include <cctype>
#include <iostream>
#include <string>

// Kiem tra mot phan (octet) cua dia chi IPv4 co hop le hay khong
bool isValidOctet(const std::string& segment) {
    int len = static_cast<int>(segment.size());
    // Moi octet phai co tu 1 den 3 chu so
    if (len == 0 || len > 3) {
        return false;
    }

    // Khong cho phep so 0 dung dau neu octet co tu 2 chu so tro len (vi du "01", "00")
    if (len > 1 && segment[0] == '0') {
        return false;
    }

    int value = 0;
    for (int i = 0; i < len; ++i) {
        if (!std::isdigit(static_cast<unsigned char>(segment[i]))) {
            return false;
        }
        value = value * 10 + (segment[i] - '0');
    }

    return value >= 0 && value <= 255;
}

// Kiem tra chuoi co phai dia chi IPv4 hop le hay khong
bool validateIPv4(const std::string& ip) {
    if (ip.empty()) {
        return false;
    }

    int n = static_cast<int>(ip.size());
    int segmentCount = 0;
    int start = 0;

    for (int i = 0; i <= n; ++i) {
        if (i == n || ip[i] == '.') {
            std::string segment = ip.substr(static_cast<std::size_t>(start),
                                            static_cast<std::size_t>(i - start));
            if (!isValidOctet(segment)) {
                return false;
            }
            ++segmentCount;
            start = i + 1;
        }
    }

    // IPv4 chuan gom dung 4 octet
    return segmentCount == 4;
}

int main() {
    // Test 1: Cac dia chi IPv4 hop le (co ban va gia tri bien 0, 255)
    {
        std::string ip1 = "192.168.1.1";
        std::string ip2 = "0.0.0.0";
        std::string ip3 = "255.255.255.255";

        bool out1 = validateIPv4(ip1);
        bool out2 = validateIPv4(ip2);
        bool out3 = validateIPv4(ip3);

        std::cout << "Test 1\n";
        std::cout << "Input: " << ip1 << ", " << ip2 << ", " << ip3 << "\n";
        std::cout << "Output: " << out1 << ", " << out2 << ", " << out3 << "\n";
        std::cout << "Expected: 1, 1, 1\n\n";

        assert(out1 == true);
        assert(out2 == true);
        assert(out3 == true);
    }

    // Test 2: Cac truong hop khong hop le do vuot nguong hoac so 0 dung dau
    {
        std::string ip1 = "256.1.1.1";
        std::string ip2 = "192.168.01.1";
        std::string ip3 = "172.16.254.00";

        bool out1 = validateIPv4(ip1);
        bool out2 = validateIPv4(ip2);
        bool out3 = validateIPv4(ip3);

        std::cout << "Test 2\n";
        std::cout << "Input: " << ip1 << ", " << ip2 << ", " << ip3 << "\n";
        std::cout << "Output: " << out1 << ", " << out2 << ", " << out3 << "\n";
        std::cout << "Expected: 0, 0, 0\n\n";

        assert(out1 == false);
        assert(out2 == false);
        assert(out3 == false);
    }

    // Test 3: Cac truong hop bien va sai dinh dang (rong, thieu/thua dau cham, ky tu la)
    {
        std::string ip1 = "";
        std::string ip2 = "192.168.1";
        std::string ip3 = "192.168.1.1.";
        std::string ip4 = "192.168.a.1";

        bool out1 = validateIPv4(ip1);
        bool out2 = validateIPv4(ip2);
        bool out3 = validateIPv4(ip3);
        bool out4 = validateIPv4(ip4);

        std::cout << "Test 3\n";
        std::cout << "Input: \"\", 192.168.1, 192.168.1.1., 192.168.a.1\n";
        std::cout << "Output: " << out1 << ", " << out2 << ", " << out3 << ", " << out4 << "\n";
        std::cout << "Expected: 0, 0, 0, 0\n\n";

        assert(out1 == false);
        assert(out2 == false);
        assert(out3 == false);
        assert(out4 == false);
    }

    std::cout << "All tests passed!\n";
    return 0;
}
