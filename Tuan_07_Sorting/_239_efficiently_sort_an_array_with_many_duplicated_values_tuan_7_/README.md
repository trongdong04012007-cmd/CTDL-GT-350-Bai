# Bài 239: Efficiently Sort an Array with many Duplicated Values (Sắp xếp hiệu quả mảng có nhiều giá trị trùng lặp)

- **Tuần:** Tuần 7 — Sorting
- **Thư mục:** `_239_efficiently_sort_an_array_with_many_duplicated_values_tuan_7_`
- **Ngôn ngữ:** C++ (chuẩn C++11)

## 1. Mô tả bài toán
Cho một mảng số nguyên gồm `n` phần tử trong đó có rất nhiều giá trị bị trùng lặp (số giá trị phân biệt `k` nhỏ hơn nhiều so với `n`), đồng thời miền giá trị có thể rất rộng hoặc chứa số âm. Hãy thiết kế giải thuật sắp xếp mảng tăng dần một cách hiệu quả.

**Input:** Mảng số nguyên `arr`.  
**Output:** Mảng `arr` được sắp xếp tăng dần.

## 2. Ý tưởng & Cấu trúc dữ liệu
- **Cấu trúc dữ liệu:** Mảng động `std::vector<int>` thao tác tại chỗ (in-place).
- **Ý tưởng:**
  - Quicksort 2 nhánh chuẩn bị suy giảm hiệu năng khi gặp nhiều phần tử bằng nhau vì các phần tử bằng `pivot` vẫn tiếp tục bị chia nhỏ qua các tầng đệ quy.
  - Ta sử dụng **3-Way Quicksort (Quicksort phân hoạch 3 nhánh — Dutch National Flag)**: chia đoạn `[low .. high]` thành 3 vùng rõ rệt: `< pivot`, `== pivot`, và `> pivot`.
  - Toàn bộ đoạn `== pivot` (`[lt .. gt]`) đã nằm đúng vị trí cuối cùng và **không cần đệ quy lại**, giúp thuật toán đạt thời gian $O(n)$ khi toàn mảng giống nhau và $O(n \log k)$ với $k$ giá trị phân biệt, đồng thời không phụ thuộc vào độ rộng miền giá trị như Counting Sort.

## 3. Các bước thực hiện giải thuật
1. **Bước 1:** Nếu `arr.size() <= 1`, kết thúc ngay.
2. **Bước 2:** Trong `threeWayPartition(arr, low, high, lt, gt)`:
   - Chọn phần tử ở giữa `mid = low + (high - low) / 2` làm chốt `pivot` và đưa về `arr[low]`.
   - Khởi tạo `lt = low`, `gt = high`, `i = low + 1`.
   - Lặp khi `i <= gt`:
     - Nếu `arr[i] < pivot`: hoán đổi `arr[lt]` với `arr[i]`, tăng `lt` và `i`.
     - Nếu `arr[i] > pivot`: hoán đổi `arr[i]` với `arr[gt]`, giảm `gt`.
     - Nếu `arr[i] == pivot`: chỉ tăng `i`.
3. **Bước 3:** Gọi đệ quy cho 2 đoạn còn lại: `quickSort3Way(arr, low, lt - 1)` và `quickSort3Way(arr, gt + 1, high)`, bỏ qua hoàn toàn đoạn `[lt .. gt]`.

## 4. Phân tích độ phức tạp
- **Độ phức tạp thời gian:** $O(n \log k)$ trung bình (với $k$ là số giá trị phân biệt) và $O(n)$ khi toàn bộ phần tử bằng nhau; trường hợp xấu nhất lý thuyết là $O(n^2)$ nếu liên tục chọn phải chốt cực trị.
- **Độ phức tạp không gian:** $O(\log n)$ trung bình cho ngăn xếp đệ quy (sắp xếp tại chỗ, không cần mảng phụ lớn).

## 5. Test Cases (Input & Output)
| STT | Mô tả | Input | Output mong đợi |
| --- | --- | --- | --- |
| 1 | Mảng có nhiều giá trị trùng lặp | `[4, 2, 40, 10, 10, 1, 4, 2, 1, 10, 40]` | `[1, 1, 2, 2, 4, 4, 10, 10, 10, 40, 40]` |
| 2 | Mảng rỗng | `[]` | `[]` |
| 3 | Tất cả phần tử giống nhau | `[7, 7, 7, 7, 7]` | `[7, 7, 7, 7, 7]` |
| 4 | Miền giá trị lớn có số âm và trùng lặp | `[1000000, -500000, 0, 1000000, -500000, 0, 42, -500000]` | `[-500000, -500000, -500000, 0, 0, 42, 1000000, 1000000]` |

## 6. Hướng dẫn biên dịch và chạy
~~~bash
g++ -std=c++11 -O2 -Wall main.cpp -o main
./main
~~~
