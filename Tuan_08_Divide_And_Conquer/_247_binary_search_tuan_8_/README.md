# Bài 247: Binary Search (Tìm kiếm nhị phân)

- **Tuần:** Tuần 8 — Divide & Conquer
- **Thư mục:** `_247_binary_search_tuan_8_`
- **Ngôn ngữ:** C++ (chuẩn C++11)

## 1. Mô tả bài toán
Cho một mảng số nguyên `arr` gồm $n$ phần tử đã được sắp xếp theo thứ tự tăng dần và một giá trị mục tiêu `target`. Hãy tìm và trả về chỉ số (index, bắt đầu từ `0`) của `target` trong mảng `arr`. Nếu `target` không tồn tại trong mảng, trả về `-1`.

- **Đầu vào (Input):** Mảng đã sắp xếp `arr` và số nguyên `target`.
- **Đầu ra (Output):** Chỉ số của `target` trong `arr`, hoặc `-1` nếu không tìm thấy.

## 2. Ý tưởng & Cấu trúc dữ liệu
- **Cấu trúc dữ liệu:** Mảng động `std::vector<int>` lưu trữ dãy số đã sắp xếp.
- **Ý tưởng (Chia để trị - Divide & Conquer):** Vì mảng đã được sắp xếp tăng dần, tại mỗi bước ta xét phần tử ở chính giữa `mid` của đoạn tìm kiếm `[left, right]`.
  - Nếu `arr[mid] == target`, ta tìm thấy kết quả ngay tại `mid`.
  - Nếu `arr[mid] < target`, `target` chắc chắn chỉ có thể nằm ở nửa bên phải `[mid + 1, right]`.
  - Ngược lại (`arr[mid] > target`), `target` chỉ có thể nằm ở nửa bên trái `[left, mid - 1]`.
  - Sau mỗi lần so sánh, không gian tìm kiếm giảm đi một nửa. Chương trình cài đặt cả hai cách: lặp (Iterative) và đệ quy (Recursive).

## 3. Các bước thực hiện giải thuật
1. **Bước 1:** Khởi tạo hai biên tìm kiếm `left = 0` và `right = n - 1` (nếu mảng rỗng thì trả về `-1`).
2. **Bước 2:** Trong khi `left <= right`:
   - Tính chỉ số giữa an toàn (tránh tràn số nguyên): `mid = left + (right - left) / 2`.
   - Nếu `arr[mid] == target`, trả về `mid`.
   - Nếu `arr[mid] < target`, cập nhật `left = mid + 1`.
   - Nếu `arr[mid] > target`, cập nhật `right = mid - 1`.
3. **Bước 3:** Khi vòng lặp kết thúc (`left > right`) mà chưa tìm thấy, trả về `-1`.

## 4. Phân tích độ phức tạp
- **Độ phức tạp thời gian:** $O(\log n)$ — Sau mỗi bước lặp/đệ quy, kích thước vùng tìm kiếm giảm đi một nửa (từ $n \rightarrow n/2 \rightarrow n/4 \rightarrow \dots \rightarrow 1$). Trường hợp tốt nhất là $O(1)$ khi phần tử nằm ngay giữa.
- **Độ phức tạp không gian:**
  - Phiên bản lặp (Iterative): $O(1)$ do chỉ dùng các biến cục bộ `left`, `right`, `mid`.
  - Phiên bản đệ quy (Recursive): $O(\log n)$ cho ngăn xếp lời gọi hàm (call stack).

## 5. Test Cases (Input & Output)
| STT | Mô tả | Input | Output mong đợi |
| --- | --- | --- | --- |
| 1 | Trường hợp cơ bản, phần tử nằm giữa | `arr = [2, 3, 5, 7, 9], target = 7` | `3` |
| 2 | Mảng có số âm, không tìm thấy | `arr = [-10, -3, 0, 4, 8, 15], target = 5` | `-1` |
| 3 | Mảng rỗng | `arr = [], target = 1` | `-1` |
| 4 | Mảng 1 phần tử (tìm thấy) | `arr = [42], target = 42` | `0` |
| 5 | Mảng 1 phần tử (không tìm thấy) | `arr = [42], target = 10` | `-1` |
| 6 | Phần tử ở biên đầu mảng | `arr = [1, 4, 6, 8, 12, 20], target = 1` | `0` |
| 7 | Phần tử ở biên cuối mảng | `arr = [1, 4, 6, 8, 12, 20], target = 20` | `5` |

## 6. Hướng dẫn biên dịch và chạy
~~~bash
g++ -std=c++11 -O2 -Wall main.cpp -o main
./main
~~~
