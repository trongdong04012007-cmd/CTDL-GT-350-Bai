# Bài 251: Find number of rotations in a circularly sorted array (Tìm số lần xoay trong mảng đã sắp xếp xoay vòng)

- **Tuần:** Tuần 8 — Divide & Conquer
- **Thư mục:** `_251_find_number_of_rotations_in_a_circularly_sorted_array_tuan_8_`
- **Ngôn ngữ:** C++ (chuẩn C++11)

## 1. Mô tả bài toán
Cho một mảng số nguyên `arr` gồm $n$ phần tử phân biệt ban đầu được sắp xếp tăng dần, sau đó bị xoay vòng sang phải (circularly sorted) một số lần $k$ ($0 \le k < n$). Hãy tìm số lần xoay $k$ của mảng.

- **Đầu vào (Input):** Mảng đã sắp xếp xoay vòng `arr` (các phần tử đôi một khác nhau).
- **Đầu ra (Output):** Số nguyên $k$ là số lần xoay (tương đương chỉ số của phần tử nhỏ nhất trong mảng).

## 2. Ý tưởng & Cấu trúc dữ liệu
- **Cấu trúc dữ liệu:** `std::vector<int>` lưu trữ mảng đầu vào.
- **Ý tưởng:** Khi một mảng tăng dần bị xoay sang phải $k$ lần, phần tử nhỏ nhất ban đầu ở vị trí `0` sẽ dịch sang vị trí `k`. Vì vậy, **số lần xoay chính là chỉ số của phần tử nhỏ nhất (pivot)**.
  - Phần tử nhỏ nhất (khi $n > 1$) là phần tử duy nhất nhỏ hơn cả hai phần tử liền kề vòng tròn (`prev` và `next`) của nó.
  - Dùng tìm kiếm nhị phân: nếu đoạn `[low, high]` đã thỏa `arr[low] <= arr[high]`, thì đoạn này không bị gãy khúc và `low` chính là đáp án. Ngược lại, kiểm tra `mid` xem có phải pivot không; nếu không, nửa nào không được sắp xếp (nửa chứa điểm gãy) sẽ chứa phần tử nhỏ nhất.

## 3. Các bước thực hiện giải thuật
1. **Bước 1:** Nếu mảng rỗng ($n = 0$), trả về `0`. Khởi tạo `low = 0, high = n - 1`.
2. **Bước 2:** Trong khi `low <= high`:
   - Nếu `arr[low] <= arr[high]`, trả về `low`.
   - Tính `mid = low + (high - low) / 2`, cùng `next = (mid + 1) % n` và `prev = (mid - 1 + n) % n`.
   - Nếu `arr[mid] <= arr[next]` và `arr[mid] <= arr[prev]`, trả về `mid`.
   - Nếu `arr[mid] <= arr[high]`, nửa phải đã sắp xếp $\rightarrow$ pivot nằm ở nửa trái, cập nhật `high = mid - 1`.
   - Ngược lại (`arr[mid] >= arr[low]`), nửa trái đã sắp xếp $\rightarrow$ pivot nằm ở nửa phải, cập nhật `low = mid + 1`.
3. **Bước 3:** Trả về kết quả tìm được.

## 4. Phân tích độ phức tạp
- **Độ phức tạp thời gian:** $O(\log n)$ — Ở mỗi bước tìm kiếm nhị phân, không gian tìm kiếm bị loại bỏ đi một nửa.
- **Độ phức tạp không gian:** $O(1)$ — Chỉ sử dụng một số biến nguyên cố định.

## 5. Test Cases (Input & Output)
| STT | Mô tả | Input | Output mong đợi |
| --- | --- | --- | --- |
| 1 | Mảng xoay 3 lần | `arr = [8, 9, 10, 2, 5, 6]` | `3` |
| 2 | Mảng chưa xoay (0 lần) | `arr = [2, 5, 6, 8, 9, 10]` | `0` |
| 3 | Mảng có số âm, xoay $n - 1$ lần | `arr = [-1, 0, 4, 7, -10]` | `4` |
| 4 | Mảng rỗng | `arr = []` | `0` |
| 5 | Mảng 1 phần tử | `arr = [12]` | `0` |
| 6 | Mảng 2 phần tử đã xoay | `arr = [10, 3]` | `1` |

## 6. Hướng dẫn biên dịch và chạy
~~~bash
g++ -std=c++11 -O2 -Wall main.cpp -o main
./main
~~~
