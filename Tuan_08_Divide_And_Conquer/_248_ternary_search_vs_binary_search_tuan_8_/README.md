# Bài 248: Ternary Search vs Binary search (So sánh Tìm kiếm tam phân và Tìm kiếm nhị phân)

- **Tuần:** Tuần 8 — Divide & Conquer
- **Thư mục:** `_248_ternary_search_vs_binary_search_tuan_8_`
- **Ngôn ngữ:** C++ (chuẩn C++11)

## 1. Mô tả bài toán
Cho một mảng số nguyên `arr` đã được sắp xếp tăng dần và một giá trị `target`. Hãy cài đặt cả hai thuật toán **Tìm kiếm nhị phân (Binary Search)** và **Tìm kiếm tam phân (Ternary Search)** để tìm vị trí của `target` trong mảng (trả về `-1` nếu không có), đồng thời đếm số phép so sánh của từng thuật toán để đối chiếu hiệu quả.

- **Đầu vào (Input):** Mảng đã sắp xếp `arr` và số nguyên `target`.
- **Đầu ra (Output):** Chỉ số của `target` (hoặc `-1`) cùng số lượng phép so sánh của cả hai thuật toán.

## 2. Ý tưởng & Cấu trúc dữ liệu
- **Cấu trúc dữ liệu:** `std::vector<int>` lưu dãy số đã sắp xếp.
- **Ý tưởng so sánh:**
  - **Binary Search** chia đoạn `[left, right]` thành 2 phần bằng 1 điểm chia `mid`. Mỗi lần lặp tốn tối đa $2$ phép so sánh (kiểm tra `==` và `<`) và thu hẹp không gian còn $1/2$. Tổng số phép so sánh xấu nhất: $2 \log_2 n$.
  - **Ternary Search** chia đoạn `[left, right]` thành 3 phần bằng 2 điểm chia `mid1`, `mid2`. Mỗi lần lặp cần tối đa $4$ phép so sánh (kiểm tra `arr[mid1] == target`, `arr[mid2] == target`, `target < arr[mid1]`, `target > arr[mid2]`) và thu hẹp không gian còn $1/3$. Tổng số phép so sánh xấu nhất: $4 \log_3 n = \frac{4}{\log_2 3} \log_2 n \approx 2.52 \log_2 n$.
  - Do đó, trên mảng sắp xếp, **Binary Search hiệu quả hơn Ternary Search** về số phép so sánh (dù cùng độ phức tạp $O(\log n)$). Ternary Search thường phù hợp hơn khi tìm cực trị trên hàm đơn đỉnh (unimodal function).

## 3. Các bước thực hiện giải thuật
1. **Bước 1 (Binary Search):** Đặt `left = 0, right = n - 1`. Lặp khi `left <= right`: tính `mid`, so sánh `arr[mid]` với `target` để trả về ngay hoặc thu hẹp về một nửa.
2. **Bước 2 (Ternary Search):** Đặt `left = 0, right = n - 1`. Lặp khi `left <= right`:
   - Tính `mid1 = left + (right - left) / 3` và `mid2 = right - (right - left) / 3`.
   - Kiểm tra nếu `arr[mid1] == target` trả về `mid1`, nếu `arr[mid2] == target` trả về `mid2`.
   - Nếu `target < arr[mid1]`, gán `right = mid1 - 1`.
   - Nếu `target > arr[mid2]`, gán `left = mid2 + 1`.
   - Ngược lại (`arr[mid1] < target < arr[mid2]`), gán `left = mid1 + 1, right = mid2 - 1`.
3. **Bước 3:** Trong `main()`, chạy cả hai hàm trên cùng bộ test, khẳng định kết quả trùng khớp bằng `assert` và in ra số phép so sánh.

## 4. Phân tích độ phức tạp
- **Độ phức tạp thời gian:**
  - Binary Search: $O(\log_2 n)$, tối đa $\approx 2\log_2 n$ phép so sánh.
  - Ternary Search: $O(\log_3 n) = O(\log n)$, nhưng hằng số nhân lớn hơn ($\approx 4\log_3 n \approx 2.52\log_2 n$ phép so sánh).
- **Độ phức tạp không gian:** $O(1)$ cho cả hai phiên bản lặp.

## 5. Test Cases (Input & Output)
| STT | Mô tả | Input | Output mong đợi |
| --- | --- | --- | --- |
| 1 | Mảng tăng dần, tìm phần tử ở nửa phải | `arr = [1, 2, 3, 4, 5, 6, 7, 8, 9, 10], target = 8` | `7` |
| 2 | Mảng có số âm, không tồn tại phần tử | `arr = [-20, -10, -5, 0, 5, 10, 20], target = 7` | `-1` |
| 3 | Mảng rỗng | `arr = [], target = 3` | `-1` |
| 4 | Mảng 1 phần tử (tìm thấy) | `arr = [99], target = 99` | `0` |
| 5 | Mảng 1 phần tử (không tìm thấy) | `arr = [99], target = 100` | `-1` |
| 6 | Mảng 27 phần tử chẵn (`0, 2, ..., 52`) | `arr = [0, 2, ..., 52], target = 52` | `26` |

## 6. Hướng dẫn biên dịch và chạy
~~~bash
g++ -std=c++11 -O2 -Wall main.cpp -o main
./main
~~~
