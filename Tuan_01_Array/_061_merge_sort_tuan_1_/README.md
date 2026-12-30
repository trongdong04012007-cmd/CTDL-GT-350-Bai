# Bài 061: Merge Sort (Sắp xếp trộn)

- **Tuần:** Tuần 1 — Array
- **Thư mục:** `_061_merge_sort_tuan_1_`
- **Ngôn ngữ:** C++ (chuẩn C++11)

## 1. Mô tả bài toán
Cho một mảng số nguyên chưa được sắp xếp. Hãy cài đặt thuật toán **Merge Sort (Sắp xếp trộn)** để sắp xếp toàn bộ mảng theo thứ tự tăng dần (không giảm).

- **Input:** Mảng số nguyên `arr` có kích thước $n$.
- **Output:** Mảng `arr` đã được sắp xếp tăng dần.

## 2. Ý tưởng & Cấu trúc dữ liệu
Merge Sort áp dụng chiến lược **Chia để trị (Divide and Conquer)**:
- **Chia (Divide):** Chia đôi mảng hiện tại thành hai mảng con có kích thước gần bằng nhau tại vị trí `mid = left + (right - left) / 2`.
- **Trị (Conquer):** Sắp xếp đệ quy hai nửa `arr[left..mid]` và `arr[mid+1..right]`.
- **Kết hợp (Merge):** Trộn hai mảng con đã sắp xếp thành một mảng đã sắp xếp thông qua một mảng phụ trợ `aux` được cấp phát trước một lần với kích thước $n$ (tránh cấp phát bộ nhớ lặp lại trong các lời gọi đệ quy).
- Bổ sung tối ưu nhỏ: nếu `arr[mid] <= arr[mid + 1]`, hai nửa đã sẵn sàng theo đúng thứ tự nên bỏ qua bước trộn.

## 3. Các bước thực hiện giải thuật
1. **Bước 1:** Trong hàm `mergeSort`, nếu `n <= 1` thì kết thúc; ngược lại cấp phát mảng phụ `aux(n)` và gọi `mergeSortRecursive(arr, aux, 0, n - 1)`.
2. **Bước 2:** Trong `mergeSortRecursive`, nếu `left >= right` thì dừng đệ quy.
3. **Bước 3:** Tính `mid = left + (right - left) / 2`, gọi đệ quy sắp xếp `[left..mid]` và `[mid + 1..right]`.
4. **Bước 4:** Nếu `arr[mid] <= arr[mid + 1]` thì return sớm; ngược lại gọi `mergeSubarrays`:
   - Sao chép `arr[left..right]` vào `aux[left..right]`.
   - Dùng hai con trỏ `i = left`, `j = mid + 1` so sánh lần lượt và ghi giá trị nhỏ hơn (`aux[i] <= aux[j]` để giữ tính ổn định) vào `arr[k++]`.
   - Ghi tiếp các phần tử còn dư ở nửa trái (nếu `i <= mid`).

## 4. Phân tích độ phức tạp
- **Độ phức tạp thời gian:** $O(n \log n)$ trong mọi trường hợp (tốt nhất khi không kích hoạt bỏ qua, trung bình, xấu nhất), do cây đệ quy có độ cao $\log_2 n$ và mỗi tầng xử lý tối đa $O(n)$ phần tử.
- **Độ phức tạp không gian:** $O(n)$ cho mảng phụ `aux` cộng thêm $O(\log n)$ ngăn xếp đệ quy.

## 5. Test Cases (Input & Output)
| STT | Mô tả | Input | Output mong đợi |
| --- | --- | --- | --- |
| 1 | Mảng cơ bản có số 0 và số âm | `[12, 3, 18, 24, 0, 5, -2]` | `[-2, 0, 3, 5, 12, 18, 24]` |
| 2 | Mảng giảm dần có phần tử trùng lặp | `[10, 7, 7, 5, 2, 2, 0, -5]` | `[-5, 0, 2, 2, 5, 7, 7, 10]` |
| 3 | Trường hợp biên (rỗng, 1 phần tử, đã sắp xếp) | `[]`, `[-7]`, `[1, 2, 3, 4, 5, 6]` | `[]`, `[-7]`, `[1, 2, 3, 4, 5, 6]` |

## 6. Hướng dẫn biên dịch và chạy
~~~bash
g++ -std=c++11 -O2 -Wall main.cpp -o main
./main
~~~
