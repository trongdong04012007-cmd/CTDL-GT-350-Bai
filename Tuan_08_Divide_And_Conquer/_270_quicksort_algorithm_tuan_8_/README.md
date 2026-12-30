# Bài 270: Quicksort Algorithm (Thuật toán sắp xếp nhanh Quicksort)

- **Tuần:** Tuần 8 — Divide & Conquer (Divide & Conquer, Sorting)
- **Thư mục:** `_270_quicksort_algorithm_tuan_8_`
- **Ngôn ngữ:** C++ (chuẩn C++11)

## 1. Mô tả bài toán
Cho một mảng số nguyên `arr` gồm `n` phần tử. Hãy cài đặt thuật toán **Quicksort (Sắp xếp nhanh)** để sắp xếp mảng tại chỗ (in-place) theo thứ tự tăng dần theo tư tưởng Chia để trị.

## 2. Ý tưởng & Cấu trúc dữ liệu
- **Quicksort** chọn một phần tử làm chốt (`pivot`), phân hoạch mảng thành hai vùng: bên trái chứa các phần tử $\le \text{pivot}$ và bên phải chứa các phần tử $\ge \text{pivot}$, rồi đệ quy sắp xếp hai vùng đó.
- Cài đặt sử dụng **phân hoạch Hoare (Hoare Partition)** kết hợp chọn `pivot` tại phần tử giữa `arr[low + (high - low) / 2]`:
  - Hai con trỏ `i` (từ trái) và `j` (từ phải) tiến vào giữa để hoán đổi các cặp phần tử nghịch thế với `pivot`.
  - Hoare partition ít phép hoán đổi hơn Lomuto partition, xử lý tốt trường hợp mảng có nhiều phần tử trùng lặp, và việc chọn `pivot` ở giữa giúp tránh suy biến $O(n^2)$ trên mảng đã sắp xếp tăng/giảm sẵn.

## 3. Các bước thực hiện giải thuật
1. **Bước 1:** Trong hàm `quickSort`, nếu kích thước mảng `<= 1` thì trả về ngay; ngược lại gọi `quickSortRec(arr, 0, n - 1)`.
2. **Bước 2:** Khi `low < high`, gọi `hoarePartition(arr, low, high)`:
   - Chọn `pivot = arr[low + (high - low) / 2]`, đặt `i = low - 1`, `j = high + 1`.
   - Tăng `i` cho đến khi `arr[i] >= pivot`, giảm `j` cho đến khi `arr[j] <= pivot`.
   - Nếu `i >= j`, trả về vị trí chia `j`. Ngược lại hoán đổi `arr[i]` và `arr[j]` rồi lặp tiếp.
3. **Bước 3:** Gọi đệ quy `quickSortRec(arr, low, p)` cho nửa trái và `quickSortRec(arr, p + 1, high)` cho nửa phải (với `p = j`).
4. **Bước 4:** Khi các đoạn con đều có độ dài 1 (`low >= high`), mảng đã được sắp xếp hoàn chỉnh tại chỗ.

## 4. Phân tích độ phức tạp
- **Độ phức tạp thời gian:**
  - Trung bình và tốt nhất: $O(n \log n)$.
  - Xấu nhất (hiếm gặp khi gặp dãy đầu vào đối kháng với pivot giữa): $O(n^2)$.
- **Độ phức tạp không gian:** $O(\log n)$ trung bình (tối đa $O(n)$ trong trường hợp xấu nhất) cho ngăn xếp lời gọi đệ quy, không tốn mảng phụ.

## 5. Test Cases (Input & Output)
| STT | Mô tả | Input | Output mong đợi |
| --- | --- | --- | --- |
| 1 | Mảng hỗn hợp cơ bản | `[9, -3, 5, 2, 6, 8, -6, 1, 3]` | `[-6, -3, 1, 2, 3, 5, 6, 8, 9]` |
| 2 | Trường hợp biên (rỗng và 1 phần tử) | `[]` và `[7]` | `[]` và `[7]` |
| 3 | Tất cả phần tử bằng nhau và mảng giảm dần | `[4, 4, 4, 4, 4]` và `[10, 8, 8, 5, 0, -2, -2, -9]` | `[4, 4, 4, 4, 4]` và `[-9, -2, -2, 0, 5, 8, 8, 10]` |
| 4 | Mảng đã sắp xếp tăng dần sẵn | `[-5, -1, 0, 2, 4, 7, 10]` | `[-5, -1, 0, 2, 4, 7, 10]` |

## 6. Hướng dẫn biên dịch và chạy
~~~bash
g++ -std=c++11 -O2 -Wall main.cpp -o main
./main
~~~
