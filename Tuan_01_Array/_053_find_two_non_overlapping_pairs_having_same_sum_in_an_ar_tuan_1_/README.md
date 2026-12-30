# Bài 053: Find two non-overlapping pairs having same sum in an array (Tìm hai cặp phần tử không giao nhau có cùng tổng trong mảng)

- **Tuần:** Tuần 1 — Array
- **Thư mục:** `_053_find_two_non_overlapping_pairs_having_same_sum_in_an_ar_tuan_1_`
- **Ngôn ngữ:** C++ (chuẩn C++11)

## 1. Mô tả bài toán
Cho một mảng số nguyên `arr` gồm $n$ phần tử. Hãy xác định xem trong mảng có tồn tại hai cặp chỉ số $(i_1, j_1)$ và $(i_2, j_2)$ ($i_1 < j_1, i_2 < j_2$) sao cho:
1. Bốn chỉ số $i_1, j_1, i_2, j_2$ đôi một khác nhau (hai cặp không giao nhau).
2. Tổng giá trị hai cặp bằng nhau: `arr[i1] + arr[j1] == arr[i2] + arr[j2]`.

- **Input:** Mảng số nguyên `arr`.
- **Output:** `true` kèm theo hai cặp chỉ số thỏa mãn (nếu tìm thấy), hoặc `false` nếu không tồn tại.

## 2. Ý tưởng & Cấu trúc dữ liệu
- Nếu duyệt vét cạn 4 vòng lặp lồng nhau thì độ phức tạp là $O(n^4)$, không hiệu quả.
- Ta sử dụng **Bảng băm (`std::unordered_map<long long, std::pair<int, int>>`)** để ánh xạ mỗi giá trị tổng `sum` tới cặp chỉ số **đầu tiên** tạo ra tổng đó.
- **Nhận xét toán học quan trọng:** Chỉ cần lưu **duy nhất cặp chỉ số đầu tiên** $(x, y)$ ứng với mỗi tổng `S` là đủ. Thật vậy, giả sử tồn tại hai cặp rời nhau $(a, b)$ và $(c, d)$ có cùng tổng `S`, và cả hai đều trùng chỉ số với $(x, y)$ (chẳng hạn $a = x, c = y$). Khi đó `arr[b] + arr[d] = (S - arr[x]) + (S - arr[y]) = 2S - S = S`, tức cặp $(b, d)$ cũng có tổng `S` và hoàn toàn không giao nhau với $(x, y)$. Vì thế, chỉ cần lưu cặp đầu tiên $(x, y)$, ta chắc chắn sẽ bắt gặp cặp rời nhau nếu nó tồn tại.

## 3. Các bước thực hiện giải thuật
1. **Bước 1:** Kiểm tra điều kiện biên: nếu kích thước mảng $n < 4$, trả về `false` ngay lập tức vì không thể chọn đủ 4 chỉ số khác nhau.
2. **Bước 2:** Khởi tạo bảng băm `sumMap` lưu cặp `(sum -> (i, j))`. Dùng kiểu `long long` cho tổng để tránh tràn số nguyên.
3. **Bước 3:** Duyệt mọi cặp chỉ số $(i, j)$ với $0 \le i < j < n$:
   - Tính `s = (long long)arr[i] + arr[j]`.
   - Tra cứu `s` trong `sumMap`:
     - Nếu chưa có: lưu `sumMap[s] = (i, j)`.
     - Nếu đã có cặp `(x, y)`: kiểm tra xem `x, y, i, j` có đôi một khác nhau không (`x != i && x != j && y != i && y != j`). Nếu thỏa mãn, ghi nhận kết quả và trả về `true`.
4. **Bước 4:** Sau khi duyệt hết mọi cặp mà không tìm được hai cặp rời nhau có cùng tổng, trả về `false`.

## 4. Phân tích độ phức tạp
- **Độ phức tạp thời gian:** $O(n^2)$ trong trường hợp trung bình (với $n$ là số phần tử của mảng), vì ta xét tối đa $\frac{n(n-1)}{2}$ cặp chỉ số và mỗi thao tác tra cứu/chèn bảng băm tốn $O(1)$ trung bình.
- **Độ phức tạp không gian:** $O(n^2)$ trong trường hợp xấu nhất khi các tổng cặp đều phân biệt và được lưu vào `sumMap`.

## 5. Test Cases (Input & Output)
| STT | Mô tả | Input | Output mong đợi |
| --- | --- | --- | --- |
| 1 | Trường hợp cơ bản có lặp giá trị | `arr = [3, 4, 7, 3, 4]` | Tìm thấy: `(3, 4)` và `(3, 4)`, `sum = 7` |
| 2 | Mảng nhỏ hơn 4 phần tử | `arr = [1, 1, 1]` | Không tìm thấy (`None`) |
| 3 | Bốn phần tử với 2 cặp rời nhau | `arr = [1, 2, 3, 4]` | Tìm thấy: `(1, 4)` và `(2, 3)`, `sum = 5` |
| 4 | Có số âm nhưng các cặp cùng tổng đều giao nhau | `arr = [-5, 5, 5, 10]` | Không tìm thấy (`None`) |

## 6. Hướng dẫn biên dịch và chạy
~~~bash
g++ -std=c++11 -O2 -Wall main.cpp -o main
./main
~~~
