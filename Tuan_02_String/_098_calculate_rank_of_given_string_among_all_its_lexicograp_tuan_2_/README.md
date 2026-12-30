# Bài 098: Calculate rank of given string among all its lexicographically sorted permutations (Tính thứ hạng từ điển của chuỗi trong tất cả các hoán vị)

- **Tuần:** Tuần 2 — String
- **Thư mục:** `_098_calculate_rank_of_given_string_among_all_its_lexicograp_tuan_2_`
- **Ngôn ngữ:** C++ (chuẩn C++11)

## 1. Mô tả bài toán
Cho một chuỗi ký tự $S$ độ dài $N$ (với $N \le 20$ để giá trị giai thừa vừa trong kiểu 64-bit không dấu). Hãy tính thứ hạng (đánh số từ $1$) của chuỗi $S$ khi liệt kê toàn bộ các hoán vị phân biệt của nó theo thứ tự từ điển tăng dần.
- **Input:** Chuỗi `s` (có thể chứa ký tự trùng lặp).
- **Output:** Thứ hạng từ điển (1-based) của `s` (trả về `0` nếu `s` rỗng).

## 2. Ý tưởng & Cấu trúc dữ liệu
Để tìm thứ hạng của $S$, ta đếm tổng số hoán vị phân biệt đứng **trước** $S$ theo thứ tự từ điển, rồi cộng thêm $1$:
- Xét từ trái sang phải tại vị trí `i`: bất kỳ hoán vị nào có cùng tiền tố `s[0..i-1]` nhưng tại vị trí `i` đặt một ký tự `c < s[i]` (và `c` vẫn còn chưa dùng hết) đều đứng trước $S$.
- Số lượng hoán vị phân biệt cho phần đuôi dài `N - 1 - i` còn lại được tính bằng công thức hoán vị lặp (multinomial):
  $$\frac{(N - 1 - i)!}{\prod_{k} (\text{freq}[k]!)}$$
- **Cấu trúc dữ liệu:** Mảng `fact` (`std::vector<unsigned long long>`) lưu trước giá trị giai thừa $0! \dots N!$ và mảng tĩnh `freq[256]` đếm tần suất ký tự ASCII còn lại.

## 3. Các bước thực hiện giải thuật
1. **Bước 1:** Nếu chuỗi rỗng, trả về `0`. Ngược lại, tính trước bảng giai thừa `fact[0..N]`.
2. **Bước 2:** Đếm tần suất xuất hiện ban đầu của mọi ký tự trong `s` vào mảng `freq[256]`. Khởi tạo `rank = 0`.
3. **Bước 3:** Duyệt `i` từ `0` đến `N - 1`:
   - Với mọi mã ký tự `c < s[i]` có `freq[c] > 0`:
     - Tạm giảm `freq[c]` đi `1` (đặt `c` tại vị trí `i`).
     - Tính mẫu số `denom` là tích các `freq[k]!` với `freq[k] > 1`.
     - Cộng thêm `fact[N - 1 - i] / denom` vào `rank`.
     - Khôi phục lại `freq[c]`.
   - Giảm `freq[s[i]]` đi `1` để cố định ký tự `s[i]` tại vị trí `i`.
4. **Bước 4:** Trả về `rank + 1`.

## 4. Phân tích độ phức tạp
- **Độ phức tạp thời gian:** $O(N \cdot \Sigma^2)$ trong cách cài đặt duyệt bảng chữ cái cố định $\Sigma = 256$; vì $\Sigma$ là hằng số nhỏ ($256$), thời gian thực tế tuyến tính theo $N$ (rất nhanh với $N \le 20$).
- **Độ phức tạp không gian:** $O(N + \Sigma) = O(N)$ để lưu bảng giai thừa và mảng tần suất cố định 256 phần tử.

## 5. Test Cases (Input & Output)
| STT | Mô tả | Input | Output mong đợi |
| --- | --- | --- | --- |
| 1 | Hoán vị lớn nhất theo thứ tự từ điển | `"DCBA"` | `24` |
| 2 | Chuỗi các ký tự phân biệt thông thường | `"ACB"` | `2` |
| 3 | Chuỗi có ký tự trùng lặp (`AAB=1, ABA=2, BAA=3`) | `"BAA"` | `3` |
| 4 | Trường hợp biên 1 ký tự và chuỗi rỗng | `"Z"`, `""` | `1, 0` |

## 6. Hướng dẫn biên dịch và chạy
~~~bash
g++ -std=c++11 -O2 -Wall main.cpp -o main
./main
~~~
