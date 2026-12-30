# Bài 171: Iterative Implementation of Quicksort (Cài đặt thuật toán Quicksort khử đệ quy bằng Stack)

- **Tuần:** Tuần 5 — Stack
- **Thư mục:** `_171_iterative_implementation_of_quicksort_tuan_5_`
- **Ngôn ngữ:** C++ (chuẩn C++11)

## 1. Mô tả bài toán
Cài đặt thuật toán sắp xếp nhanh (**Quicksort**) theo hướng khử đệ quy (iterative) cho một mảng số nguyên theo thứ tự tăng dần.

- **Đầu vào (Input):** Mảng số nguyên `arr` có kích thước $N$.
- **Đầu ra (Output):** Mảng `arr` được sắp xếp tăng dần tại chỗ.

## 2. Ý tưởng & Cấu trúc dữ liệu
- Thông thường Quicksort sử dụng ngăn xếp lời gọi hàm (call stack) thông qua đệ quy. Để khử đệ quy, ta dùng cấu trúc dữ liệu **`std::stack<std::pair<int, int>>`** nhằm lưu các cặp chỉ số `(low, high)` đại diện cho các đoạn con cần phân hoạch và sắp xếp.
- Sử dụng phép phân hoạch **Lomuto** kết hợp chọn phần tử giữa làm chốt (`pivot`) để hạn chế trường hợp xấu nhất khi mảng đã sắp xếp sẵn hoặc sắp xếp ngược.
- Để đảm bảo dung lượng stack luôn được giữ ở mức tối ưu $O(\log N)$ ngay cả trong trường hợp xấu, ta luôn đẩy đoạn con có kích thước lớn hơn vào stack trước và đoạn nhỏ hơn vào sau (nhờ vậy đoạn nhỏ hơn được lấy ra xử lý ngay).

## 3. Các bước thực hiện giải thuật
1. **Bước 1:** Nếu kích thước mảng $N \le 1$, kết thúc ngay.
2. **Bước 2:** Khởi tạo `std::stack<std::pair<int, int>> st` và đẩy cặp biên ban đầu `(0, N - 1)` vào stack.
3. **Bước 3:** Lặp khi `!st.empty()`:
   - Lấy cặp `(low, high)` ở đỉnh stack và loại bỏ khỏi stack.
   - Nếu `low >= high`, bỏ qua và chuyển sang vòng lặp tiếp theo.
   - Thực hiện hàm `partitionLomuto(arr, low, high)` để đưa phần tử chốt về đúng vị trí `pivotIdx`.
   - Xác định hai đoạn con `(low, pivotIdx - 1)` và `(pivotIdx + 1, high)`. Đẩy đoạn lớn hơn vào stack trước, đoạn nhỏ hơn vào sau (nếu đoạn có ít nhất 2 phần tử).
4. **Bước 4:** Khi stack rỗng, toàn bộ mảng đã được sắp xếp tăng dần.

## 4. Phân tích độ phức tạp
- **Độ phức tạp thời gian:** $O(N \log N)$ ở trường hợp trung bình và tốt nhất; $O(N^2)$ trong trường hợp xấu nhất (hiếm gặp nhờ chọn chốt giữa).
- **Độ phức tạp không gian:** $O(\log N)$ trung bình cho kích thước stack khi luôn xử lý đoạn nhỏ hơn trước (tối đa $O(\log N)$ trong mọi trường hợp nhờ kỹ thuật đẩy đoạn lớn trước).

## 5. Test Cases (Input & Output)
| STT | Mô tả | Input | Output mong đợi |
| --- | --- | --- | --- |
| 1 | Mảng hỗn hợp gồm số âm, dương và trùng lặp | `[6, -3, 5, 1, 9, -8, 2, 5, 0]` | `[-8, -3, 0, 1, 2, 5, 5, 6, 9]` |
| 2 | Mảng có thứ tự giảm dần | `[10, 9, 8, 7, 6, 5, 4, 3, 2, 1]` | `[1, 2, 3, 4, 5, 6, 7, 8, 9, 10]` |
| 3 | Mảng rỗng | `[]` | `[]` |
| 4 | Mảng có đúng 1 phần tử | `[42]` | `[42]` |
| 5 | Mảng gồm toàn các phần tử bằng nhau | `[3, 3, 3, 3, 3]` | `[3, 3, 3, 3, 3]` |

## 6. Hướng dẫn biên dịch và chạy
~~~bash
g++ -std=c++11 -O2 -Wall main.cpp -o main
./main
~~~
