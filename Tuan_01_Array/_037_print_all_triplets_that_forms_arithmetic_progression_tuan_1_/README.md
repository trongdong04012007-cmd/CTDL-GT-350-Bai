# Bài 037: Print all Triplets that forms Arithmetic Progression (In tất cả các bộ ba tạo thành cấp số cộng)

- **Tuần:** Tuần 1 — Array
- **Thư mục:** `_037_print_all_triplets_that_forms_arithmetic_progression_tuan_1_`
- **Ngôn ngữ:** C++ (chuẩn C++11)

## 1. Mô tả bài toán
Cho một mảng số nguyên `arr` gồm $n$ phần tử. Hãy tìm và in ra tất cả các bộ ba phần tử $(a, b, c)$ ($a \le b \le c$) có thể chọn từ mảng sao cho chúng tạo thành một **cấp số cộng (Arithmetic Progression — AP)**, tức là hiệu giữa hai số liên tiếp bằng nhau: $b - a = c - b \iff a + c = 2b$.

- **Input:** Mảng số nguyên `arr` có $n$ phần tử.
- **Output:** Tất cả các bộ ba $(a, b, c)$ duy nhất thỏa mãn $a + c = 2b$.

## 2. Ý tưởng & Cấu trúc dữ liệu
Để tìm các bộ ba trong thời gian $O(n^2)$ thay vì duyệt $O(n^3)$:
- Ta sắp xếp mảng tăng dần (nếu mảng chưa có thứ tự).
- Cố định phần tử đứng giữa `arr[j]` (với $1 \le j \le n - 2$), khi đó bài toán quy về tìm hai phần tử `arr[i]` (bên trái $j$) và `arr[k]` (bên phải $j$) sao cho `arr[i] + arr[k] == 2 * arr[j]`.
- Vì mảng đã tăng dần, ta dùng **hai con trỏ** `i = j - 1` (chạy lùi về đầu) và `k = j + 1` (chạy tiến về cuối) để tìm mọi cặp `(i, k)` khớp tổng `2 * arr[j]` trong thời gian $O(n)$ cho mỗi `j`.
- Đồng thời xử lý riêng trường hợp công sai $d = 0$ (bộ ba `(v, v, v)`) và bỏ qua phần tử trùng lặp để kết quả không bị lặp bộ ba.

## 3. Các bước thực hiện giải thuật
1. **Bước 1:** Nếu $n < 3$, trả về danh sách rỗng.
2. **Bước 2:** Sắp xếp mảng `arr` theo thứ tự tăng dần bằng `std::sort`.
3. **Bước 3:** Duyệt chỉ số phần tử giữa `j` từ `1` đến `n - 2`:
   - Kiểm tra trường hợp công sai $d = 0$: nếu `arr[j - 1] == arr[j] == arr[j + 1]` và đây là cụm 3 phần tử bằng nhau đầu tiên của giá trị `arr[j]`, thêm bộ ba `(arr[j], arr[j], arr[j])`.
   - Nếu `arr[j] == arr[j - 1]`, bỏ qua bước tìm công sai $d > 0$ (vì các bộ ba $(a, arr[j], c)$ với $a < arr[j] < c$ đã được xét hết ở lần xuất hiện đầu tiên của `arr[j]`).
4. **Bước 4:** Đặt `i = j - 1` và đẩy `k = j + 1` qua hết các phần tử bằng `arr[j]`. Trong khi `i >= 0` và `k < n`:
   - Tính `sum = (long long)arr[i] + arr[k]` và `target = 2LL * arr[j]`.
   - Nếu `sum == target`: ghi nhận bộ ba `(arr[i], arr[j], arr[k])`, rồi dịch `i` lùi và `k` tiến qua các giá trị trùng lặp.
   - Nếu `sum < target`: tăng `k` lên `1` để tăng tổng.
   - Nếu `sum > target`: giảm `i` đi `1` để giảm tổng.
5. **Bước 5:** Trả về toàn bộ danh sách bộ ba tìm được.

## 4. Phân tích độ phức tạp
- **Độ phức tạp thời gian:** $O(n^2)$ do vòng lặp chọn phần tử giữa `j` có $n - 2$ bước, mỗi bước chạy hai con trỏ mất tối đa $O(n)$ (chiếm ưu thế hơn $O(n \log n)$ của bước sắp xếp).
- **Độ phức tạp không gian:** $O(1)$ không gian phụ cho thuật toán hai con trỏ (hoặc $O(n)$ nếu sao chép mảng đầu vào để giữ nguyên mảng gốc).

## 5. Test Cases (Input & Output)
| STT | Mô tả | Input | Output mong đợi |
| --- | --- | --- | --- |
| 1 | Mảng tăng dần các số phân biệt | `arr = [1, 3, 5, 6, 8, 9, 15]` | `[(1, 3, 5), (1, 5, 9), (3, 6, 9), (1, 8, 15), (3, 9, 15)]` |
| 2 | Trường hợp biên ít hơn 3 phần tử | `arr = [5, 10]` | `[]` |
| 3 | Mảng chưa sắp xếp, có số âm và phần tử trùng | `arr = [4, -2, 1, 1, 1, 7, 1]` | `[(-2, 1, 4), (1, 1, 1), (1, 4, 7)]` |

## 6. Hướng dẫn biên dịch và chạy
~~~bash
g++ -std=c++11 -O2 -Wall main.cpp -o main
./main
~~~
