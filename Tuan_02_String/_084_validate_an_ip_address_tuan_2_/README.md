# Bài 084: Validate an IP address (Kiểm tra tính hợp lệ của địa chỉ IP)

- **Tuần:** Tuần 2 — String
- **Thư mục:** `_084_validate_an_ip_address_tuan_2_`
- **Ngôn ngữ:** C++ (chuẩn C++11)

## 1. Mô tả bài toán
Cho một chuỗi ký tự `ip`. Hãy viết chương trình kiểm tra xem chuỗi đó có phải là một địa chỉ **IPv4** hợp lệ hay không.

Một địa chỉ IPv4 hợp lệ phải thỏa mãn đồng thời các điều kiện:
1. Gồm đúng **4 phần (octet)** ngăn cách bởi dấu chấm `.`.
2. Mỗi phần chỉ chứa các chữ số thập phân `'0'` đến `'9'` và có giá trị nguyên nằm trong đoạn `[0, 255]`.
3. Không chứa số `0` dư thừa ở đầu (leading zero), ví dụ `"01"` hoặc `"00"` là không hợp lệ, trong khi `"0"` là hợp lệ.

- **Đầu vào (Input):** Chuỗi `ip`.
- **Đầu ra (Output):** `true` nếu hợp lệ, `false` nếu không hợp lệ.

## 2. Ý tưởng & Cấu trúc dữ liệu
- **Ý tưởng:** Tách chuỗi `ip` theo ký tự phân cách `'.'` trong một lần duyệt tuyến tính. Với mỗi phân đoạn (segment) thu được, kiểm tra trực tiếp độ dài (từ 1 đến 3), kiểm tra số `0` đứng đầu, kiểm tra từng ký tự đều là chữ số và tính giá trị số nguyên để đối chiếu với khoảng `[0, 255]`. Cuối cùng kiểm tra tổng số phân đoạn phải bằng đúng `4`.
- **Cấu trúc dữ liệu:** Không cần cấu trúc dữ liệu phức tạp; chỉ sử dụng `std::string` và các biến nguyên cục bộ.

## 3. Các bước thực hiện giải thuật
1. **Bước 1:** Nếu chuỗi `ip` rỗng, trả về `false`.
2. **Bước 2:** Khởi tạo `segmentCount = 0` và `start = 0`.
3. **Bước 3:** Duyệt chỉ số `i` từ `0` đến `n` (với `n` là độ dài `ip`):
   - Khi `i == n` hoặc `ip[i] == '.'`, tách đoạn con từ `start` có độ dài `i - start`.
   - Gọi hàm `isValidOctet(segment)`:
     - Nếu độ dài bằng `0` hoặc `> 3`, trả về `false`.
     - Nếu độ dài `> 1` và ký tự đầu là `'0'`, trả về `false`.
     - Duyệt từng ký tự kiểm tra `std::isdigit` và tính giá trị số `value`. Trả về `true` nếu `0 <= value <= 255`.
   - Nếu `isValidOctet` trả về `false`, kết luận ngay `false`.
   - Tăng `segmentCount` và cập nhật `start = i + 1`.
4. **Bước 4:** Trả về `segmentCount == 4`.

## 4. Phân tích độ phức tạp
- **Độ phức tạp thời gian:** $O(n)$ với $n$ là độ dài chuỗi đầu vào (mỗi ký tự được xét tối đa hai lần khi tách và kiểm tra octet).
- **Độ phức tạp không gian:** $O(1)$ không gian phụ (mỗi phân đoạn hợp lệ dài tối đa 3 ký tự).

## 5. Test Cases (Input & Output)
| STT | Mô tả | Input | Output mong đợi |
| --- | --- | --- | --- |
| 1 | Các địa chỉ IPv4 hợp lệ (cơ bản và biên 0, 255) | `"192.168.1.1"`, `"0.0.0.0"`, `"255.255.255.255"` | `true`, `true`, `true` |
| 2 | Sai giá trị vượt ngưỡng 255 hoặc có số 0 đứng đầu | `"256.1.1.1"`, `"192.168.01.1"`, `"172.16.254.00"` | `false`, `false`, `false` |
| 3 | Chuỗi rỗng, thiếu/thừa dấu chấm, chứa chữ cái | `""`, `"192.168.1"`, `"192.168.1.1."`, `"192.168.a.1"` | `false`, `false`, `false`, `false` |

## 6. Hướng dẫn biên dịch và chạy
~~~bash
g++ -std=c++11 -O2 -Wall main.cpp -o main
./main
~~~
