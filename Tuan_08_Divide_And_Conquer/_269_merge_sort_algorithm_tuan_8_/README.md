# Bài 269: Merge Sort Algorithm (Thuật toán sắp xếp trộn)

- **Tuần:** Tuần 8 — Divide & Conquer (Divide & Conquer, Sorting)
- **Thư mục:** `_269_merge_sort_algorithm_tuan_8_`
- **Ngôn ngữ:** C++ (chuẩn C++11)

## 1. Mô tả bài toán
Cho một mảng số nguyên `arr` gồm `n` phần tử. Hãy cài đặt thuật toán **Merge Sort (Sắp xếp trộn đệ quy)** theo mô hình Chia để trị để sắp xếp mảng tăng dần và giữ tính ổn định (stable sort).

## 2. Ý tưởng & Cấu trúc dữ liệu
- **Chia (Divide):** Chia mảng đoạn `[left..right]` thành hai nửa gần bằng nhau tại chỉ số `mid = left + (right - left) / 2`.
- **Trị (Conquer):** Sắp xếp đệ quy nửa trái `[left..mid]` và nửa phải `[mid + 1..right]`.
- **Kết hợp (Combine):** Trộn hai nửa đã sắp xếp thành một đoạn tăng dần duy nhất thông qua mảng phụ `temp` được cấp phát một lần duy nhất ở hàm bao `mergeSort` để tránh tốn kém cấp phát bộ nhớ ở mỗi lời gọi đệ quy.
- Dùng điều kiện `arr[i] <= arr[j]` khi trộn để bảo toàn thứ tự tương đối của các phần tử bằng nhau (tính ổn định), và bỏ qua bước trộn nếu `arr[mid] <= arr[mid + 1]`.

## 3. Các bước thực hiện giải thuật
1. **Bước 1:** Nếu kích thước mảng `<= 1`, kết thúc ngay. Ngược lại cấp phát mảng tạm `temp` có kích thước bằng `arr` và gọi `mergeSortRec(arr, temp, 0, n - 1)`.
2. **Bước 2:** Kiểm tra điều kiện dừng đệ quy: nếu `left >= right`, quay lui.
3. **Bước 3:** Tính `mid = left + (right - left) / 2` và gọi đệ quy sắp xếp `[left..mid]` rồi `[mid + 1..right]`.
4. **Bước 4:** Nếu `arr[mid] <= arr[mid + 1]`, hai nửa đã nối tiếp đúng thứ tự nên trả về ngay.
5. **Bước 5:** Gọi `mergeArrays` để dùng hai con trỏ `i` (nửa trái) và `j` (nửa phải) chọn phần tử nhỏ hơn đưa vào `temp`, chép phần còn dư rồi cập nhật lại vào `arr[left..right]`.

## 4. Phân tích độ phức tạp
- **Độ phức tạp thời gian:** $O(n \log n)$ trong mọi trường hợp (xấu nhất, trung bình) theo định lý Master $T(n) = 2T(n/2) + O(n)$; tối ưu $O(n)$ khi mảng đã sắp xếp sẵn nhờ nhánh kiểm tra `arr[mid] <= arr[mid + 1]`.
- **Độ phức tạp không gian:** $O(n)$ cho mảng tạm `temp` cộng với $O(\log n)$ ngăn xếp đệ quy, tổng thể là $O(n)$.

## 5. Test Cases (Input & Output)
| STT | Mô tả | Input | Output mong đợi |
| --- | --- | --- | --- |
| 1 | Mảng hỗn hợp có số âm, số 0 và số dương | `[12, 3, 18, 24, 0, 5, -2, 11]` | `[-2, 0, 3, 5, 11, 12, 18, 24]` |
| 2 | Trường hợp biên (mảng rỗng và 1 phần tử) | `[]` và `[99]` | `[]` và `[99]` |
| 3 | Mảng giảm dần có phần tử trùng lặp | `[10, 10, 5, 3, 3, 0, -4, -4, -10]` | `[-10, -4, -4, 0, 3, 3, 5, 10, 10]` |
| 4 | Mảng đã sắp xếp tăng dần sẵn | `[1, 2, 3, 4, 5]` | `[1, 2, 3, 4, 5]` |

## 6. Hướng dẫn biên dịch và chạy
~~~bash
g++ -std=c++11 -O2 -Wall main.cpp -o main
./main
~~~
