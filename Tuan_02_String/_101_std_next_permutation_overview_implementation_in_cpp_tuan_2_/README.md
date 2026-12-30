# Bài 101: std::next_permutation | Overview & Implementation in C++ (Tổng quan và cài đặt std::next_permutation trong C++)

- **Tuần:** Tuần 2 — String
- **Thư mục:** `_101_std_next_permutation_overview_implementation_in_cpp_tuan_2_`
- **Ngôn ngữ:** C++ (chuẩn C++11)

## 1. Mô tả bài toán
Cho một chuỗi ký tự `s` (hoặc một dãy phần tử có thể so sánh). Yêu cầu tìm hoán vị kế tiếp theo thứ tự từ điển (**lexicographical next permutation**) ngay tại chỗ (in-place):
- **Input:** Chuỗi ký tự `s`.
- **Output:** Trả về `true` nếu tồn tại hoán vị lớn hơn kế tiếp và biến đổi `s` thành hoán vị đó; trả về `false` nếu `s` đang là hoán vị lớn nhất (sắp xếp giảm dần) và đưa `s` quay vòng về hoán vị nhỏ nhất (sắp xếp tăng dần).

## 2. Ý tưởng & Cấu trúc dữ liệu
Để tạo hoán vị kế tiếp nhỏ nhất nhưng vẫn lớn hơn hoán vị hiện tại, ta giữ nguyên phần tiền tố dài nhất có thể từ bên trái và chỉ tăng nhẹ phần hậu tố bên phải:
- Một đoạn hậu tố giảm dần từ phải sang trái đã đạt giá trị lớn nhất của riêng nó, không thể tăng thêm nếu chỉ hoán đổi bên trong đoạn đó.
- Do đó, ta tìm phần tử **pivot** đầu tiên từ phải sang phá vỡ tính chất giảm dần (`s[i] < s[i + 1]`), thay thế `s[i]` bằng phần tử nhỏ nhất bên phải nhưng lớn hơn `s[i]`, rồi đảo ngược phần hậu tố sau vị trí `i` (đang giảm dần) thành tăng dần để đạt giá trị nhỏ nhất.
- **Cấu trúc dữ liệu:** Sử dụng trực tiếp `std::string` (mảng ký tự động) và thao tác hoàn toàn tại chỗ không cần cấp phát bộ nhớ phụ.

## 3. Các bước thực hiện giải thuật
1. **Bước 1 (Tìm pivot):** Duyệt từ cuối chuỗi về đầu, tìm chỉ số `i` lớn nhất thỏa mãn `s[i] < s[i + 1]`.
2. **Bước 2 (Xử lý biên lớn nhất):** Nếu không tồn tại `i` (`i < 0`), tức là toàn bộ chuỗi đang giảm dần (hoán vị lớn nhất). Đảo ngược toàn bộ chuỗi `s` để đưa về hoán vị nhỏ nhất và trả về `false`.
3. **Bước 3 (Tìm phần tử thay thế):** Duyệt từ cuối chuỗi về `i + 1`, tìm chỉ số `j` lớn nhất sao cho `s[j] > s[i]`.
4. **Bước 4 (Hoán đổi và tối thiểu hóa hậu tố):** Hoán đổi `s[i]` và `s[j]`, sau đó đảo ngược đoạn hậu tố từ `i + 1` đến `n - 1`. Trả về `true`.

## 4. Phân tích độ phức tạp
- **Độ phức tạp thời gian:** $O(n)$ trong trường hợp xấu nhất cho mỗi lần gọi `myNextPermutation` (duyệt tìm `i`, tìm `j`, và đảo ngược hậu tố đều tốn tối đa tuyến tính theo độ dài chuỗi $n$). Độ phức tạp trung bình (amortized) khi sinh toàn bộ hoán vị là $O(1)$ mỗi bước.
- **Độ phức tạp không gian:** $O(1)$ bộ nhớ phụ (xử lý trực tiếp in-place trên `s`). Nếu lưu toàn bộ các hoán vị sinh ra thì cần $O(n \cdot n!)$.

## 5. Test Cases (Input & Output)
| STT | Mô tả | Input | Output mong đợi |
| --- | --- | --- | --- |
| 1 | Cơ bản: sinh toàn bộ hoán vị `"abc"` và 1 bước với `"abdc"` | `"abc"`, `"abdc"` | `6` hoán vị (`abc..cba`); `"abdc"` $\rightarrow$ `"acbd"` (`true`) |
| 2 | Biên: chuỗi lớn nhất `"cba"`, 1 ký tự `"a"`, chuỗi rỗng `""` | `"cba"`, `"a"`, `""` | `false` (`"abc"`), `false` (`"a"`), `false` (`""`) |
| 3 | Đặc biệt: ký tự trùng lặp `"aab"` và đối chiếu `"1123"` với `std::next_permutation` | `"aab"`, `"1123"` | `aab, aba, baa`; khớp 100% với `std::next_permutation` |

## 6. Hướng dẫn biên dịch và chạy
~~~bash
g++ -std=c++11 -O2 -Wall main.cpp -o main
./main
~~~
