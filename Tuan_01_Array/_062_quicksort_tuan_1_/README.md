# Bài 062: Quicksort (Sắp xếp nhanh)

- **Tuần:** Tuần 1 — Array
- **Thư mục:** `_062_quicksort_tuan_1_`
- **Ngôn ngữ:** C++ (chuẩn C++11)

## 1. Mô tả bài toán
Cho một mảng số nguyên chưa được sắp xếp. Hãy cài đặt thuật toán **Quicksort (Sắp xếp nhanh)** để sắp xếp mảng theo thứ tự tăng dần ngay tại chỗ (in-place).

- **Input:** Mảng số nguyên `arr` có kích thước $n$.
- **Output:** Mảng `arr` đã được sắp xếp theo thứ tự không giảm.

## 2. Ý tưởng & Cấu trúc dữ liệu
Quicksort sử dụng chiến lược **Chia để trị (Divide and Conquer)**:
- Chọn một phần tử làm **chốt (pivot)**. Trong cài đặt này ta sử dụng kỹ thuật **Median-of-Three** (lấy trung vị của 3 phần tử đầu, giữa, cuối) để chọn chốt hợp lý, giảm thiểu nguy cơ suy biến $O(n^2)$ khi mảng đã sắp xếp hoặc sắp xếp ngược.
- Dùng phân hoạch **Lomuto** để đưa mọi phần tử $\le \text{pivot}$ sang bên trái, các phần tử $> \text{pivot}$ sang bên phải, và đặt chốt vào đúng vị trí cuối cùng của nó.
- Áp dụng **khử đệ quy đuôi (tail-call elimination)** bằng cách luôn gọi đệ quy cho đoạn con ngắn hơn và lặp lại trên đoạn dài hơn để giới hạn chiều sâu ngăn xếp ở mức $O(\log n)$.

## 3. Các bước thực hiện giải thuật
1. **Bước 1:** Trong `quickSort`, nếu kích thước mảng `<= 1` thì kết thúc; ngược lại gọi `quickSortRecursive(arr, 0, n - 1)`.
2. **Bước 2:** Trong `lomutoPartition(arr, low, high)`:
   - Dùng `medianOfThreeIndex` sắp xếp tương đối 3 phần tử tại `low`, `mid`, `high` và đưa giá trị trung vị về `arr[high]` làm `pivot`.
   - Duyệt `i` từ `low` đến `high - 1`: nếu `arr[i] <= pivot`, hoán đổi `arr[i]` với `arr[pIndex]` và tăng `pIndex`.
   - Hoán đổi `arr[pIndex]` với `arr[high]` rồi trả về `pIndex`.
3. **Bước 3:** Trong `quickSortRecursive`, dùng vòng lặp `while (low < high)`:
   - Gọi `pivotIndex = lomutoPartition(arr, low, high)`.
   - Nếu nửa trái `[low, pivotIndex - 1]` ngắn hơn nửa phải `[pivotIndex + 1, high]`, gọi đệ quy cho nửa trái và cập nhật `low = pivotIndex + 1`; ngược lại gọi đệ quy cho nửa phải và cập nhật `high = pivotIndex - 1`.

## 4. Phân tích độ phức tạp
- **Độ phức tạp thời gian:**
  - Trung bình và tốt nhất: $O(n \log n)$.
  - Xấu nhất: $O(n^2)$ (rất hiếm khi xảy ra nhờ Median-of-Three, chủ yếu khi hầu hết phần tử trùng nhau hoặc dữ liệu đặc thù).
- **Độ phức tạp không gian:** $O(\log n)$ cho ngăn xếp lời gọi đệ quy nhờ khử đệ quy đuôi trên nửa ngắn hơn (thuật toán phân hoạch hoàn toàn tại chỗ $O(1)$).

## 5. Test Cases (Input & Output)
| STT | Mô tả | Input | Output mong đợi |
| --- | --- | --- | --- |
| 1 | Mảng cơ bản có số dương và âm | `[9, -3, 5, 2, 6, 8, -6, 1, 3]` | `[-6, -3, 1, 2, 3, 5, 6, 8, 9]` |
| 2 | Mảng giảm dần có nhiều phần tử trùng lặp | `[5, 5, 4, 3, 3, 3, 1, 0, -1, -1]` | `[-1, -1, 0, 1, 3, 3, 3, 4, 5, 5]` |
| 3 | Trường hợp biên (rỗng, 1 phần tử, bằng nhau, đã sắp xếp) | `[]`, `[99]`, `[7, 7, 7, 7, 7]`, `[1, 2, 3, 4, 5]` | `[]`, `[99]`, `[7, 7, 7, 7, 7]`, `[1, 2, 3, 4, 5]` |

## 6. Hướng dẫn biên dịch và chạy
~~~bash
g++ -std=c++11 -O2 -Wall main.cpp -o main
./main
~~~
