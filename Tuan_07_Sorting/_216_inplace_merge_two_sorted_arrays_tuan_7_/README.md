# Bài 216: Inplace merge two sorted arrays (Trộn tại chỗ hai mảng đã sắp xếp)

- **Tuần:** Tuần 7 — Sorting
- **Thư mục:** `_216_inplace_merge_two_sorted_arrays_tuan_7_`
- **Ngôn ngữ:** C++ (chuẩn C++11)

## 1. Mô tả bài toán
Cho hai mảng số nguyên đã được sắp xếp tăng dần `X` (kích thước `m`) và `Y` (kích thước `n`). Hãy trộn tại chỗ (in-place, không dùng mảng phụ có kích thước phụ thuộc đầu vào) hai mảng sao cho:
- Mảng `X` chứa `m` phần tử nhỏ nhất theo thứ tự tăng dần.
- Mảng `Y` chứa `n` phần tử lớn nhất theo thứ tự tăng dần.

**Đầu vào (Input):** Hai mảng số nguyên `X` và `Y` đã sắp xếp tăng dần.  
**Đầu ra (Output):** Hai mảng `X` và `Y` sau khi trộn tại chỗ, đảm bảo toàn bộ dãy nối `X + Y` là dãy tăng dần.

## 2. Ý tưởng & Cấu trúc dữ liệu
Ta sử dụng **phương pháp khoảng cách (Gap Method)** lấy cảm hứng từ Shell Sort, hoạt động trực tiếp trên `std::vector<int>` mà không cần cấp phát thêm mảng phụ:
- Xem hai mảng `X` (độ dài `m`) và `Y` (độ dài `n`) như một dãy ảo liên tiếp có độ dài `m + n`.
- Bắt đầu với khoảng cách `gap = ceil((m + n) / 2)`. Ở mỗi vòng lặp, so sánh mọi cặp phần tử cách nhau đúng `gap` vị trí; nếu phần tử bên trái lớn hơn phần tử bên phải thì hoán đổi chúng.
- Sau mỗi lượt, giảm `gap` đi một nửa (làm tròn lên) cho đến khi `gap == 1` hoàn tất. Nhờ bất biến giảm dần của Shell Sort, sau lượt `gap = 1`, toàn bộ dãy ảo chắc chắn được sắp xếp hoàn chỉnh.

## 3. Các bước thực hiện giải thuật
1. **Bước 1:** Kiểm tra điều kiện biên; nếu `m == 0` hoặc `n == 0` thì kết thúc ngay vì không cần trộn.
2. **Bước 2:** Tính tổng số phần tử `total = m + n` và khởi tạo `gap = nextGap(total)` với `nextGap(g) = (g <= 1) ? 0 : (g / 2 + g % 2)`.
3. **Bước 3:** Lặp chừng nào `gap > 0`:
   - Duyệt chỉ số ảo `i` từ `0` đến `total - gap - 1`.
   - Ánh xạ chỉ số ảo `idx` về `X[idx]` (nếu `idx < m`) hoặc `Y[idx - m]` (nếu `idx >= m`).
   - Nếu phần tử tại `i` lớn hơn phần tử tại `i + gap`, thực hiện hoán đổi hai phần tử.
   - Cập nhật `gap = nextGap(gap)`.
4. **Bước 4:** Kết thúc vòng lặp, `X` và `Y` đã chứa các phần tử đúng vị trí theo thứ tự tăng dần.

## 4. Phân tích độ phức tạp
- **Độ phức tạp thời gian:** $O((m + n) \log(m + n))$, vì có $\lceil \log_2(m + n) \rceil$ vòng lặp giảm `gap`, mỗi vòng duyệt tối đa $m + n$ phần tử.
- **Độ phức tạp không gian:** $O(1)$ bộ nhớ phụ, chỉ sử dụng một vài biến chỉ số cục bộ.

## 5. Test Cases (Input & Output)
| STT | Mô tả | Input | Output mong đợi |
| --- | --- | --- | --- |
| 1 | Hai mảng cơ bản có phần tử xen kẽ | `X = [1, 4, 7, 8, 10]`, `Y = [2, 3, 9]` | `X = [1, 2, 3, 4, 7]`, `Y = [8, 9, 10]` |
| 2 | Mảng chứa số âm và phần tử trùng lặp | `X = [-5, -1, 3, 3, 8]`, `Y = [-10, -1, 2, 10]` | `X = [-10, -5, -1, -1, 2]`, `Y = [3, 3, 8, 10]` |
| 3 | Trường hợp biên với một mảng rỗng | `X = []`, `Y = [1, 2, 3]` | `X = []`, `Y = [1, 2, 3]` |
| 4 | Hai mảng gồm 1 phần tử bị đảo thứ tự | `X = [9]`, `Y = [4]` | `X = [4]`, `Y = [9]` |

## 6. Hướng dẫn biên dịch và chạy
~~~bash
g++ -std=c++11 -O2 -Wall main.cpp -o main
./main
~~~
