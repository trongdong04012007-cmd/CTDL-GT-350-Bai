# Bài 330: Merge M sorted lists each containing N elements (Trộn M danh sách đã sắp xếp, mỗi danh sách có N phần tử)

- **Tuần:** Tuần 11 — Heap (Array, Heap, Sorting)
- **Thư mục:** `_330_merge_m_sorted_lists_each_containing_n_elements_tuan_11_`
- **Ngôn ngữ:** C++ (chuẩn C++11)

## 1. Mô tả bài toán
Cho một ma trận kích thước $M \times N$ đại diện cho $M$ danh sách đã được sắp xếp tăng dần, mỗi danh sách chứa đúng $N$ phần tử. Yêu cầu trộn $M$ danh sách này thành một mảng một chiều có $M \times N$ phần tử được sắp xếp theo thứ tự tăng dần.

- **Input:** Ma trận `matrix` gồm $M$ hàng, mỗi hàng gồm $N$ số nguyên tăng dần.
- **Output:** Mảng một chiều có $M \cdot N$ phần tử đã sắp xếp tăng dần.

## 2. Ý tưởng & Cấu trúc dữ liệu
Đây là dạng đồng nhất của bài toán trộn $K$-đường (*K-way merge*). Ta sử dụng **Min-Heap** kích thước $M$:
- Tại bất kỳ thời điểm nào, Min-Heap lưu giữ tối đa 1 phần tử đại diện (phần tử nhỏ nhất chưa được lấy) từ mỗi hàng trong $M$ hàng.
- Mỗi phần tử trong Min-Heap là một `HeapNode` gồm `(value, row, col)`.
- Khi trích xuất phần tử nhỏ nhất ở đỉnh Heap, ta biết ngay vị trí `(row, col)` của nó để nạp phần tử `(row, col + 1)` kế tiếp vào Heap.

## 3. Các bước thực hiện giải thuật
1. **Bước 1:** Kiểm tra nếu ma trận rỗng thì trả về mảng rỗng. Khởi tạo Min-Heap và cấp phát trước `M * N` vị trí cho mảng kết quả `result`.
2. **Bước 2:** Duyệt $r$ từ $0$ đến $M - 1$, đưa phần tử đầu tiên của mỗi hàng `HeapNode(matrix[r][0], r, 0)` vào Min-Heap.
3. **Bước 3:** Lặp khi Min-Heap còn phần tử:
   - Lấy và xóa phần tử nhỏ nhất `top` ở đỉnh Heap, thêm `top.value` vào `result`.
   - Nếu `top.col + 1 < matrix[top.row].size()`, đẩy `HeapNode(matrix[top.row][top.col + 1], top.row, top.col + 1)` vào Min-Heap.
4. **Bước 4:** Trả về mảng `result`.

## 4. Phân tích độ phức tạp
- **Độ phức tạp thời gian:** $O(M \cdot N \log M)$. Tổng cộng có $M \cdot N$ phần tử, mỗi phần tử qua Min-Heap kích thước tối đa $M$ đúng một lần với thao tác đẩy/rút tốn $O(\log M)$.
- **Độ phức tạp không gian:** $O(M)$ bộ nhớ phụ cho Min-Heap (không kể mảng kết quả có kích thước $M \cdot N$).

## 5. Test Cases (Input & Output)
| STT | Mô tả | Input | Output mong đợi |
| --- | --- | --- | --- |
| 1 | Ma trận $4 \times 4$ chuẩn | `[[10, 20, 30, 40], [15, 25, 35, 45], [27, 29, 37, 48], [32, 33, 39, 50]]` | `[10, 15, 20, 25, 27, 29, 30, 32, 33, 35, 37, 39, 40, 45, 48, 50]` |
| 2 | Ma trận $3 \times 3$ có số âm và trùng lặp | `[[-10, 0, 5], [-4, 0, 8], [-10, 2, 5]]` | `[-10, -10, -4, 0, 0, 2, 5, 5, 8]` |
| 3 | 4 hàng, mỗi hàng 1 phần tử (và kiểm tra rỗng / 1 hàng) | `[[7], [-2], [4], [1]]` | `[-2, 1, 4, 7]` |

## 6. Hướng dẫn biên dịch và chạy
~~~bash
g++ -std=c++11 -O2 -Wall main.cpp -o main
./main
~~~
