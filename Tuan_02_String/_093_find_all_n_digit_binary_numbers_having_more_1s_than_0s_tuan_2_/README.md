# Bài 093: Find all N-digit binary numbers having more 1’s than 0’s for any prefix (Tìm tất cả số nhị phân N bit có số bit 1 không ít hơn bit 0 ở mọi tiền tố)

- **Tuần:** Tuần 2 — String
- **Thư mục:** `_093_find_all_n_digit_binary_numbers_having_more_1s_than_0s_tuan_2_`
- **Ngôn ngữ:** C++ (chuẩn C++11)

## 1. Mô tả bài toán
Cho một số nguyên $N$. Hãy sinh ra tất cả các số nhị phân (biểu diễn dưới dạng chuỗi gồm `'0'` và `'1'`) có độ dài đúng bằng $N$ sao cho tại **mọi tiền tố** bất kỳ của chuỗi, số lượng ký tự `'1'` luôn lớn hơn hoặc bằng số lượng ký tự `'0'` (`ones >= zeros`, tức chỉ được phép thêm `'0'` khi `ones > zeros` ở tiền tố trước đó — đúng theo chuẩn bài toán gốc).
- **Đầu vào (Input):** Số nguyên $N$ (độ dài số nhị phân).
- **Đầu ra (Output):** Danh sách `std::vector<std::string>` chứa các chuỗi nhị phân $N$ bit hợp lệ (nếu $N \le 0$, trả về danh sách rỗng `[]`).

## 2. Ý tưởng & Cấu trúc dữ liệu
Bài toán này tương đồng chặt chẽ với bài toán sinh ngoặc cân bằng (Bài 091), trong đó `'1'` đóng vai trò giống `'('` và `'0'` đóng vai trò giống `')'`, nhưng không bắt buộc số lượng `'1'` và `'0'` phải bằng nhau ở vị trí cuối cùng (chỉ cần luôn đảm bảo `ones >= zeros`).
Ta sử dụng **Quay lui (Backtracking)** với chuỗi tạm `current` (`std::string`) cùng hai biến đếm `ones` và `zeros`:
- Ở mỗi vị trí, ta luôn có thể chọn thêm `'1'`.
- Ta chỉ chọn thêm `'0'` khi `ones > zeros` (để sau khi thêm `'0'`, số bit `'1'` vẫn lớn hơn hoặc bằng số bit `'0'`).

## 3. Các bước thực hiện giải thuật
1. **Bước 1:** Nếu `N <= 0`, trả về danh sách rỗng.
2. **Bước 2:** Khởi tạo chuỗi tạm `current = ""` và gọi hàm quay lui với `ones = 0`, `zeros = 0`.
3. **Bước 3:** Nếu `current.size() == N`, thêm `current` vào danh sách kết quả và quay lui.
4. **Bước 4:** Thử nhánh thêm `'1'`: đưa `'1'` vào `current`, gọi đệ quy với `(ones + 1, zeros)`, sau đó `pop_back()`.
5. **Bước 5:** Nếu `ones > zeros`, thử nhánh thêm `'0'`: đưa `'0'` vào `current`, gọi đệ quy với `(ones, zeros + 1)`, sau đó `pop_back()`.

## 4. Phân tích độ phức tạp
- **Độ phức tạp thời gian:** $O(N \cdot \binom{N}{\lfloor N/2 \rfloor})$. Tổng số chuỗi hợp lệ chính xác bằng $\binom{N}{\lfloor N/2 \rfloor}$ (theo tính chất đường đi Dyck / Catalan mở rộng), và mỗi chuỗi mất $O(N)$ để sao chép vào kết quả.
- **Độ phức tạp không gian:**
  - *Lưu trữ kết quả:* $O(N \cdot \binom{N}{\lfloor N/2 \rfloor})$.
  - *Không gian phụ trợ:* $O(N)$ cho ngăn xếp lời gọi đệ quy và chuỗi tạm `current`.

## 5. Test Cases (Input & Output)
| STT | Mô tả | Input | Output mong đợi |
| --- | --- | --- | --- |
| 1 | Trường hợp cơ bản: $N = 4$ | `N = 4` | `["1111", "1110", "1101", "1100", "1011", "1010"]` |
| 2 | Trường hợp biên: $N = 1$ | `N = 1` | `["1"]` |
| 3 | Trường hợp $N = 3$ | `N = 3` | `["111", "110", "101"]` |
| 4 | Trường hợp biên: $N = 0$ | `N = 0` | `[]` |

## 6. Hướng dẫn biên dịch và chạy
~~~bash
g++ -std=c++11 -O2 -Wall main.cpp -o main
./main
~~~
