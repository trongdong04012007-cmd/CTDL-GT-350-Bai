# Bài 038: Print all triplets that forms Geometric Progression (In tất cả các bộ ba tạo thành cấp số nhân)

- **Tuần:** Tuần 1 — Array
- **Thư mục:** `_038_print_all_triplets_that_forms_geometric_progression_tuan_1_`
- **Ngôn ngữ:** C++ (chuẩn C++11)

## 1. Mô tả bài toán
Cho một mảng số nguyên dương `arr` gồm $n$ phần tử. Hãy tìm tất cả các bộ ba phần tử $(a, b, c)$ ($0 < a \le b \le c$) sao cho chúng tạo thành một **cấp số nhân (Geometric Progression — GP)**, nghĩa là tồn tại công bội $r$ để $\frac{b}{a} = \frac{c}{b} = r$, tương đương với điều kiện nhân chéo tránh sai số dấu phẩy động: $b^2 = a \cdot c$.

- **Input:** Mảng số nguyên `arr` có $n$ phần tử.
- **Output:** Danh sách các bộ ba $(a, b, c)$ duy nhất tạo thành cấp số nhân ($b^2 = a \cdot c$).

## 2. Ý tưởng & Cấu trúc dữ liệu
Để giải quyết trong thời gian $O(n^2)$:
- Sắp xếp mảng tăng dần để các phần tử dương thỏa mãn tính đơn điệu của phép nhân.
- Cố định phần tử ở giữa `arr[j]`, ta cần tìm các cặp `(arr[i], arr[k])` ($0 < arr[i] < arr[j] < arr[k]$) sao cho `arr[i] * arr[k] == arr[j] * arr[j]`.
- Vì các phần tử đều dương, khi tăng `k` thì tích `arr[i] * arr[k]` tăng, còn khi giảm `i` thì tích `arr[i] * arr[k]` giảm. Do đó kỹ thuật **hai con trỏ** hoạt động chính xác.
- Cách kiểm tra `b^2 == a * c` dùng `long long` vừa không bị sai số số thực, vừa tìm được cả công bội nguyên lẫn công bội hữu tỷ (ví dụ `(4, 6, 9)` với $r = 3/2$). Trường hợp $r = 1$ (bộ ba `(v, v, v)`) được xử lý riêng để tránh trùng lặp.

## 3. Các bước thực hiện giải thuật
1. **Bước 1:** Nếu $n < 3$, trả về danh sách rỗng.
2. **Bước 2:** Sắp xếp mảng `arr` theo thứ tự tăng dần bằng `std::sort`.
3. **Bước 3:** Duyệt chỉ số phần tử giữa `j` từ `1` đến `n - 2` (bỏ qua nếu `arr[j] <= 0`):
   - Xử lý công bội $r = 1$: nếu `arr[j - 1] == arr[j] == arr[j + 1]` tại cụm lặp đầu tiên, ghi nhận `(arr[j], arr[j], arr[j])`.
   - Nếu `arr[j] == arr[j - 1]`, bỏ qua tìm kiếm $r > 1$ vì đã được xử lý ở lần đầu gặp giá trị `arr[j]`.
4. **Bước 4:** Khởi tạo `i = j - 1` và đẩy `k = j + 1` qua hết các phần tử bằng `arr[j]`. Trong khi `i >= 0`, `arr[i] > 0`, và `k < n`:
   - Tính `target = (long long)arr[j] * arr[j]` và `prod = (long long)arr[i] * arr[k]`.
   - Nếu `prod == target`: ghi nhận `(arr[i], arr[j], arr[k])`, rồi dịch `i` lùi và `k` tiến qua các giá trị trùng lặp.
   - Nếu `prod < target`: tăng `k` lên `1`.
   - Nếu `prod > target`: giảm `i` đi `1`.
5. **Bước 5:** Trả về toàn bộ danh sách các bộ ba tìm được.

## 4. Phân tích độ phức tạp
- **Độ phức tạp thời gian:** $O(n^2)$ do cố định `j` ($n - 2$ bước) và chạy hai con trỏ mất $O(n)$ mỗi bước.
- **Độ phức tạp không gian:** $O(1)$ không gian phụ cho hai con trỏ (hoặc $O(n)$ nếu sao chép mảng đầu vào để giữ nguyên mảng gốc).

## 5. Test Cases (Input & Output)
| STT | Mô tả | Input | Output mong đợi |
| --- | --- | --- | --- |
| 1 | Mảng cơ bản với công bội nguyên | `arr = [1, 2, 6, 10, 18, 54]` | `[(2, 6, 18), (6, 18, 54)]` |
| 2 | Mảng lớn hơn có nhiều bộ ba cấp số nhân | `arr = [2, 8, 10, 15, 16, 30, 32, 64]` | `[(2, 8, 32), (8, 16, 32), (16, 32, 64)]` |
| 3 | Công bội hữu tỷ ($3/2$), trùng lặp ($r = 1$), và mảng $< 3$ phần tử | `arr = [9, 4, 6, 4, 4, 12]` | `[(4, 4, 4), (4, 6, 9)]` |

## 6. Hướng dẫn biên dịch và chạy
~~~bash
g++ -std=c++11 -O2 -Wall main.cpp -o main
./main
~~~
