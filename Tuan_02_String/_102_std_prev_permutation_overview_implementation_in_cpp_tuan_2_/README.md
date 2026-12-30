# Bài 102: std::prev_permutation | Overview & Implementation in C++ (Tổng quan và cài đặt std::prev_permutation trong C++)

- **Tuần:** Tuần 2 — String
- **Thư mục:** `_102_std_prev_permutation_overview_implementation_in_cpp_tuan_2_`
- **Ngôn ngữ:** C++ (chuẩn C++11)

## 1. Mô tả bài toán
Cho một chuỗi ký tự `s`. Yêu cầu tìm hoán vị liền trước theo thứ tự từ điển (**lexicographical previous permutation**) ngay tại chỗ (in-place):
- **Input:** Chuỗi ký tự `s`.
- **Output:** Trả về `true` nếu tồn tại hoán vị nhỏ hơn liền trước và biến đổi `s` thành hoán vị đó; trả về `false` nếu `s` đang là hoán vị nhỏ nhất (sắp xếp tăng dần) và quay vòng `s` về hoán vị lớn nhất (sắp xếp giảm dần).

## 2. Ý tưởng & Cấu trúc dữ liệu
Thuật toán đối xứng hoàn toàn với `next_permutation`:
- Một đoạn hậu tố tăng dần từ trái sang phải (`s[i+1] <= s[i+2] <= ... <= s[n-1]`) đã đạt giá trị nhỏ nhất có thể.
- Để giảm chuỗi ít nhất nhưng vẫn nhỏ hơn hiện tại, ta tìm vị trí **pivot** `i` lớn nhất mà tại đó `s[i] > s[i + 1]`, giảm `s[i]` xuống phần tử lớn nhất bên phải nhưng nhỏ hơn `s[i]`, sau đó đảo ngược phần hậu tố sau `i` (đang tăng dần) thành giảm dần để thu được hậu tố lớn nhất.
- **Cấu trúc dữ liệu:** Thao tác trực tiếp trên `std::string` tại chỗ.

## 3. Các bước thực hiện giải thuật
1. **Bước 1 (Tìm pivot):** Duyệt từ phải sang trái, tìm chỉ số `i` lớn nhất sao cho `s[i] > s[i + 1]`.
2. **Bước 2 (Xử lý biên nhỏ nhất):** Nếu `i < 0`, chuỗi đang ở hoán vị nhỏ nhất. Đảo ngược toàn bộ chuỗi `s` để chuyển thành hoán vị lớn nhất và trả về `false`.
3. **Bước 3 (Tìm phần tử thay thế):** Duyệt từ cuối chuỗi về `i + 1`, tìm chỉ số `j` lớn nhất thỏa mãn `s[j] < s[i]`.
4. **Bước 4 (Hoán đổi và tối đa hóa hậu tố):** Hoán đổi `s[i]` và `s[j]`, rồi đảo ngược đoạn `s[i + 1 .. n - 1]`. Trả về `true`.

## 4. Phân tích độ phức tạp
- **Độ phức tạp thời gian:** $O(n)$ trong trường hợp xấu nhất cho mỗi lần gọi (với $n$ là độ dài chuỗi), và $O(1)$ trung bình (amortized) khi duyệt qua tất cả hoán vị.
- **Độ phức tạp không gian:** $O(1)$ bộ nhớ phụ do thực hiện biến đổi trực tiếp trên chuỗi đầu vào.

## 5. Test Cases (Input & Output)
| STT | Mô tả | Input | Output mong đợi |
| --- | --- | --- | --- |
| 1 | Cơ bản: sinh toàn bộ hoán vị ngược `"cba"` và 1 bước với `"acbd"` | `"cba"`, `"acbd"` | `6` hoán vị (`cba..abc`); `"acbd"` $\rightarrow$ `"abdc"` (`true`) |
| 2 | Biên: chuỗi nhỏ nhất `"abc"`, 1 ký tự `"z"`, chuỗi rỗng `""` | `"abc"`, `"z"`, `""` | `false` (`"cba"`), `false` (`"z"`), `false` (`""`) |
| 3 | Đặc biệt: ký tự trùng lặp `"baa"` và đối chiếu `"3211"` với `std::prev_permutation` | `"baa"`, `"3211"` | `baa, aba, aab`; khớp 100% với `std::prev_permutation` |

## 6. Hướng dẫn biên dịch và chạy
~~~bash
g++ -std=c++11 -O2 -Wall main.cpp -o main
./main
~~~
