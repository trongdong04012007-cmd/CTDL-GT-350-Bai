# Bài 057: Find subarrays with given sum in an array (Tìm các mảng con có tổng bằng giá trị cho trước)

- **Tuần:** Tuần 1 — Array
- **Thư mục:** `_057_find_subarrays_with_given_sum_in_an_array_tuan_1_`
- **Ngôn ngữ:** C++ (chuẩn C++11)

## 1. Mô tả bài toán
Cho một mảng số nguyên `arr` (có thể chứa số dương, số âm và số `0`) cùng một giá trị mục tiêu `target`. Hãy tìm tất cả các mảng con liên tiếp `[start, end]` trong `arr` sao cho tổng các phần tử từ chỉ số `start` đến `end` bằng `target`.

- **Input:** Mảng số nguyên `arr` và số nguyên `target`.
- **Output:** Danh sách các cặp chỉ số `[start, end]` của mọi mảng con có tổng bằng `target`.

## 2. Ý tưởng & Cấu trúc dữ liệu
- Vì mảng có thể chứa số âm và số `0`, kỹ thuật cửa sổ trượt thông thường không áp dụng trực tiếp được.
- Ta dùng **Tổng tiền tố (Prefix Sum)** kết hợp **Bảng băm (`std::unordered_map<long long, std::vector<int>>`)** để lưu danh sách tất cả các chỉ số mà tại đó tổng tiền tố đạt một giá trị cụ thể.
- Gọi `currentSum` là tổng tiền tố từ đầu mảng đến chỉ số `i`. Một mảng con `[start, i]` có tổng bằng `target` khi và chỉ khi tổng tiền tố trước `start` (tức tại `start - 1`) bằng `currentSum - target`.
- Khởi tạo trước `prefixIndices[0] = {-1}` để xử lý các mảng con bắt đầu ngay từ chỉ số `0`.

## 3. Các bước thực hiện giải thuật
1. **Bước 1:** Khởi tạo bảng băm `prefixIndices` và thêm chỉ số `-1` vào `prefixIndices[0]`. Khởi tạo `currentSum = 0` và mảng kết quả `result`.
2. **Bước 2:** Duyệt chỉ số `i` từ `0` đến `n - 1`:
   - Cộng dồn `currentSum += arr[i]`.
   - Tính giá trị cần tìm `needed = currentSum - target`.
   - Nếu `needed` có trong `prefixIndices`, duyệt qua mọi chỉ số `p` trong `prefixIndices[needed]` và ghi nhận mảng con `(p + 1, i)` vào `result`.
   - Thêm chỉ số `i` vào danh sách `prefixIndices[currentSum]`.
3. **Bước 3:** Trả về danh sách các cặp chỉ số `result`.

## 4. Phân tích độ phức tạp
- **Độ phức tạp thời gian:** $O(n + k)$ trong trường hợp trung bình, với $n$ là độ dài mảng và $k$ là tổng số mảng con thỏa mãn được xuất ra (trong trường hợp xấu nhất khi toàn mảng là số `0` và `target = 0`, $k = \frac{n(n+1)}{2} = O(n^2)$).
- **Độ phức tạp không gian:** $O(n)$ cho bảng băm lưu các chỉ số tổng tiền tố (không tính không gian $O(k)$ để trả về toàn bộ danh sách mảng con đầu ra).

## 5. Test Cases (Input & Output)
| STT | Mô tả | Input | Output mong đợi |
| --- | --- | --- | --- |
| 1 | Mảng có số dương và âm | `arr = [3, 4, -7, 1, 3, 3, 1, -4]`, `target = 7` | `[[0..1], [0..5], [3..5], [4..6]]` |
| 2 | Mảng rỗng và không có đáp án | `[]` (`target=0`) và `[1, 2, 3]` (`target=10`) | `[]` và `[]` |
| 3 | Mảng toàn số `0` | `arr = [0, 0, 0]`, `target = 0` | `[[0..0], [0..1], [1..1], [0..2], [1..2], [2..2]]` |
| 4 | Tổng mục tiêu âm | `arr = [-2, 5, -3, -2, 2]`, `target = -5` | `[[2..3]]` |

## 6. Hướng dẫn biên dịch và chạy
~~~bash
g++ -std=c++11 -O2 -Wall main.cpp -o main
./main
~~~
