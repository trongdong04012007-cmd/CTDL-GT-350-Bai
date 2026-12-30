# Bài 264: Iterative Merge Sort Algorithm (Bottom-up Merge Sort) (Thuật toán sắp xếp trộn lặp - Bottom-up Merge Sort)

- **Tuần:** Tuần 8 — Divide & Conquer (Array, Divide & Conquer, Sorting)
- **Thư mục:** `_264_iterative_merge_sort_algorithm_bottom_up_merge_sort_tuan_8_`
- **Ngôn ngữ:** C++ (chuẩn C++11)

## 1. Mô tả bài toán
Cho một mảng số nguyên `arr` gồm `n` phần tử. Hãy cài đặt thuật toán **Merge Sort theo hướng lặp từ dưới lên (Bottom-up / Iterative Merge Sort)** để sắp xếp mảng theo thứ tự tăng dần mà không sử dụng đệ quy.

## 2. Ý tưởng & Cấu trúc dữ liệu
- Thay vì chia mảng từ trên xuống bằng đệ quy (Top-down), Bottom-up Merge Sort coi mỗi phần tử ban đầu là một mảng con đã sắp xếp có độ dài `m = 1`.
- Ở mỗi vòng lặp ngoài, ta tăng gấp đôi kích thước `m` (`1, 2, 4, 8, ...`) và trộn từng cặp mảng con liên tiếp `[left..mid]` và `[mid+1..right]`.
- Cấp phát một mảng tạm `temp` kích thước `n` duy nhất trước vòng lặp để tái sử dụng trong mọi bước trộn, tránh chi phí cấp phát bộ nhớ lặp lại.
- Trước khi trộn, kiểm tra nhanh `arr[mid] > arr[mid + 1]`: nếu không thỏa thì hai nửa đã nối tiếp có thứ tự sẵn, có thể bỏ qua thao tác trộn.

## 3. Các bước thực hiện giải thuật
1. **Bước 1:** Nếu mảng có kích thước `n <= 1`, trả về ngay vì mảng đã được sắp xếp.
2. **Bước 2:** Khởi tạo mảng phụ `temp` kích thước `n`.
3. **Bước 3:** Chạy vòng lặp ngoài với kích thước đoạn con `m` bắt đầu từ `1` và nhân đôi sau mỗi lượt (`m *= 2`) khi `m < n`.
4. **Bước 4:** Với mỗi giá trị `m`, duyệt chỉ số `left` từ `0` đến `n - m - 1` với bước nhảy `2 * m`:
   - Xác định `mid = left + m - 1` và `right = min(left + 2 * m - 1, n - 1)`.
   - Nếu `arr[mid] > arr[mid + 1]`, gọi `mergeRange(arr, temp, left, mid, right)` để trộn hai đoạn `[left..mid]` và `[mid+1..right]` vào `temp` rồi chép lại vào `arr`.
5. **Bước 5:** Kết thúc vòng lặp ngoài, toàn bộ mảng `arr` đã được sắp xếp tăng dần.

## 4. Phân tích độ phức tạp
- **Độ phức tạp thời gian:** $O(n \log n)$ trong mọi trường hợp (tốt nhất nếu bỏ qua trộn khi đã sắp xếp là $O(n)$). Có $\lceil \log_2 n \rceil$ lượt tăng `m`, mỗi lượt xử lý tối đa $n$ phần tử.
- **Độ phức tạp không gian:** $O(n)$ cho mảng tạm `temp` (tiết kiệm được $O(\log n)$ không gian call stack so với bản đệ quy).

## 5. Test Cases (Input & Output)
| STT | Mô tả | Input | Output mong đợi |
| --- | --- | --- | --- |
| 1 | Mảng kích thước lẻ/không phải lũy thừa của 2 | `[12, 11, 13, 5, 6, 7]` | `[5, 6, 7, 11, 12, 13]` |
| 2 | Trường hợp biên (mảng rỗng và 1 phần tử) | `[]` và `[42]` | `[]` và `[42]` |
| 3 | Mảng có số âm và phần tử trùng lặp | `[9, -3, 5, 9, -10, 0, 5, -3]` | `[-10, -3, -3, 0, 5, 5, 9, 9]` |
| 4 | Mảng đã sắp xếp sẵn (lũy thừa của 2) | `[1, 2, 3, 4, 5, 6, 7, 8]` | `[1, 2, 3, 4, 5, 6, 7, 8]` |

## 6. Hướng dẫn biên dịch và chạy
~~~bash
g++ -std=c++11 -O2 -Wall main.cpp -o main
./main
~~~
