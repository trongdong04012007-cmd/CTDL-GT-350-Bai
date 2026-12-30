# Bài 052: Check if an Array is Formed by Consecutive Integers (Kiểm tra mảng có được tạo bởi các số nguyên liên tiếp)

- **Tuần:** Tuần 1 — Array
- **Thư mục:** `_052_check_if_an_array_is_formed_by_consecutive_integers_tuan_1_`
- **Ngôn ngữ:** C++ (chuẩn C++11)

## 1. Mô tả bài toán
Cho một mảng số nguyên chưa sắp xếp `nums`. Hãy kiểm tra xem các phần tử trong mảng có tạo thành một tập hợp các số nguyên liên tiếp nhau hay không (không yêu cầu thứ tự ban đầu, không được chứa phần tử trùng lặp).

- **Đầu vào (Input):** Mảng số nguyên `nums`.
- **Đầu ra (Output):** `true` nếu mảng tạo thành dãy số nguyên liên tiếp, ngược lại `false`.

## 2. Ý tưởng & Cấu trúc dữ liệu
Một mảng gồm `n` số nguyên tạo thành dãy liên tiếp khi và chỉ khi thỏa mãn đồng thời 2 điều kiện cần và đủ:
1. Hiệu giữa giá trị lớn nhất và nhỏ nhất đúng bằng `n - 1`, tức là `(long long)maxVal - minVal + 1 == n` (dùng `long long` để tránh tràn số khi `maxVal` dương lớn và `minVal` âm nhỏ).
2. Mọi phần tử trong mảng phải đôi một khác nhau (không có phần tử trùng lặp). Ta dùng **`std::unordered_set<int>`** để kiểm tra trùng lặp trong thời gian trung bình $O(1)$ mỗi phần tử mà không làm thay đổi mảng đầu vào.

## 3. Các bước thực hiện giải thuật
1. **Bước 1:** Nếu `nums` rỗng, trả về `false`.
2. **Bước 2:** Duyệt mảng một lượt để tìm `minVal` và `maxVal`.
3. **Bước 3:** Kiểm tra nếu `(long long)maxVal - minVal + 1 != (long long)nums.size()`, trả về `false`.
4. **Bước 4:** Duyệt qua từng phần tử trong `nums` và chèn vào `std::unordered_set<int> seen`. Nếu có phần tử đã tồn tại (`insert(...).second == false`), trả về `false`.
5. **Bước 5:** Trả về `true`.

## 4. Phân tích độ phức tạp
- **Độ phức tạp thời gian:** $O(n)$ trung bình (duyệt tìm `min`/`max` mất $O(n)$ và chèn `n` phần tử vào `unordered_set` mất $O(n)$ trung bình).
- **Độ phức tạp không gian:** $O(n)$ cho tập hợp `seen` lưu tối đa `n` phần tử.

## 5. Test Cases (Input & Output)
| STT | Mô tả | Input | Output mong đợi |
| --- | --- | --- | --- |
| 1 | Liên tiếp, có số âm, chưa sắp xếp | `[-1, 5, 4, 2, 0, 3, 1]` | `true` |
| 2 | Có phần tử trùng lặp | `[4, 2, 4, 3, 1]` | `false` |
| 3 | Bị thiếu giá trị ở giữa | `[10, 12, 13, 14]` | `false` |
| 4 | Trường hợp biên 1 phần tử / rỗng | `[7]` / `[]` | `true` / `false` |

## 6. Hướng dẫn biên dịch và chạy
~~~bash
g++ -std=c++11 -O2 -Wall main.cpp -o main
./main
~~~
