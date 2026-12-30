# Bài 109: Find the minimum number of inversions needed to make the given expression balanced (Tìm số lần đảo ngoặc tối thiểu để cân bằng biểu thức)

- **Tuần:** Tuần 2 — String
- **Thư mục:** `_109_find_the_minimum_number_of_inversions_needed_to_make_th_tuan_2_`
- **Ngôn ngữ:** C++ (chuẩn C++11)

## 1. Mô tả bài toán
Cho một biểu thức chuỗi `exp` chỉ gồm các dấu ngoặc nhọn mở `'{'` và đóng `'}'`. Mỗi phép đảo (inversion) cho phép đổi `'{'` thành `'}'` hoặc ngược lại. Hãy tìm **số phép đảo ít nhất** để biến biểu thức trở nên cân bằng hợp lệ. Nếu không thể làm cân bằng, trả về `-1`.
- **Đầu vào:** Chuỗi `exp` gồm các ký tự `'{'` và `'}'`.
- **Đầu ra:** Số nguyên biểu thị số phép đảo tối thiểu, hoặc `-1` nếu không thể cân bằng.

## 2. Ý tưởng & Cấu trúc dữ liệu
- **Nhận xét then chốt:** Nếu độ dài chuỗi $n$ là số lẻ thì không thể chia thành các cặp ngoặc cân bằng, kết quả là `-1`.
- **Đếm tham lam O(1) bộ nhớ (tương đương Stack thu gọn):** Thay vì dùng `std::stack` tốn $O(n)$ bộ nhớ để loại bỏ các cặp `{}` hợp lệ, ta chỉ cần một biến đếm `openCount` lưu số dấu `'{'` chưa được ghép cặp:
  - Khi gặp `'{'`: tăng `openCount`.
  - Khi gặp `'}'`: nếu `openCount > 0`, ghép với một `'{'` sẵn có (`openCount--`). Nếu `openCount == 0`, dấu `'}'` này không thể ghép với dấu nào phía trước nên bắt buộc phải đảo thành `'{'` (`inversions++`, đặt `openCount = 1`).
  - Sau khi duyệt hết chuỗi, `openCount` luôn là số chẵn; ta cần đảo đúng một nửa số `'{'` còn dư thành `'}'`, nên cộng thêm `openCount / 2` vào `inversions`.

## 3. Các bước thực hiện giải thuật
1. **Bước 1:** Kiểm tra `n = exp.length()`. Nếu `n % 2 != 0`, trả về `-1`.
2. **Bước 2:** Khởi tạo `inversions = 0` và `openCount = 0`.
3. **Bước 3:** Duyệt từng ký tự trong `exp`:
   - Nếu là `'{'`, tăng `openCount` lên `1`.
   - Nếu là `'}'`:
     - Nếu `openCount > 0`, giảm `openCount` đi `1`.
     - Ngược lại, tăng `inversions` lên `1` và đặt `openCount = 1`.
4. **Bước 4:** Trả về `inversions + openCount / 2`.

## 4. Phân tích độ phức tạp
- **Độ phức tạp thời gian:** $O(n)$ với $n$ là độ dài biểu thức, duyệt đúng một vòng qua chuỗi.
- **Độ phức tạp không gian:** $O(1)$ vì chỉ sử dụng các biến đếm nguyên, tối ưu hơn cách dùng ngăn xếp $O(n)$.

## 5. Test Cases (Input & Output)
| STT | Mô tả | Input | Output mong đợi |
| --- | --- | --- | --- |
| 1 | Độ dài lẻ, không thể cân bằng | `"{{}{{}{"` | `-1` |
| 2 | Dư dấu mở ngoặc | `"{{}{{{"` | `2` |
| 3 | Ngoặc đóng ở đầu và mở ở cuối | `"}{{}}{"` | `2` |
| 4 | Đã cân bằng sẵn | `"{{}}"` | `0` |
| 5 | Ngoặc đóng dư lẻ và mở dư lẻ | `"}}}{"` | `3` |
| 6 | Chuỗi rỗng (biểu thức cân bằng) | `""` | `0` |

## 6. Hướng dẫn biên dịch và chạy
~~~bash
g++ -std=c++11 -O2 -Wall main.cpp -o main
./main
~~~
