# Bài 327: Merge M sorted lists of variable length (Trộn M danh sách đã sắp xếp có độ dài khác nhau)

- **Tuần:** Tuần 11 — Heap (Array, Heap, Sorting)
- **Thư mục:** `_327_merge_m_sorted_lists_of_variable_length_tuan_11_`
- **Ngôn ngữ:** C++ (chuẩn C++11)

## 1. Mô tả bài toán
Cho $M$ danh sách (mảng) số nguyên đã được sắp xếp theo thứ tự tăng dần, mỗi danh sách có độ dài tùy ý (có thể khác nhau hoặc rỗng). Yêu cầu trộn tất cả $M$ danh sách này thành một danh sách duy nhất cũng được sắp xếp tăng dần.

- **Input:** Một mảng hai chiều `lists` gồm $M$ danh sách tăng dần với độ dài bất kỳ.
- **Output:** Một danh sách một chiều chứa toàn bộ phần tử của $M$ danh sách đã sắp xếp tăng dần.

## 2. Ý tưởng & Cấu trúc dữ liệu
Nếu gộp toàn bộ rồi sắp xếp lại từ đầu sẽ mất $O(N \log N)$ (với $N$ là tổng số phần tử) và bỏ phí tính chất đã sắp xếp của từng danh sách.

Ta sử dụng **Min-Heap** (`std::priority_queue` với bộ so sánh nhỏ nhất lên đỉnh) để luôn giữ phần tử nhỏ nhất hiện tại ở đầu mỗi danh sách:
- Mỗi phần tử trong Heap (`HeapNode`) lưu 3 thông tin: giá trị `value`, chỉ số danh sách `listIdx`, và chỉ số phần tử `elemIdx` trong danh sách đó.
- Ở mỗi bước, phần tử ở đỉnh Min-Heap chắc chắn là phần tử nhỏ nhất chưa được lấy trong toàn bộ $M$ danh sách. Khi lấy nó ra, ta chỉ việc đẩy phần tử kế tiếp của chính danh sách đó vào Heap.

## 3. Các bước thực hiện giải thuật
1. **Bước 1:** Khởi tạo một Min-Heap rỗng và tính tổng kích thước `totalSize` để cấp phát trước cho mảng kết quả `result`.
2. **Bước 2:** Duyệt qua từng danh sách $i$ từ $0$ đến $M - 1$; nếu danh sách thứ $i$ không rỗng, đẩy phần tử đầu tiên `HeapNode(lists[i][0], i, 0)` vào Min-Heap.
3. **Bước 3:** Lặp khi Min-Heap chưa rỗng:
   - Lấy và xóa nút ở đỉnh Min-Heap (`top`), thêm `top.value` vào `result`.
   - Kiểm tra nếu `top.elemIdx + 1 < lists[top.listIdx].size()`, đẩy phần tử kế tiếp `HeapNode(lists[top.listIdx][top.elemIdx + 1], top.listIdx, top.elemIdx + 1)` vào Min-Heap.
4. **Bước 4:** Trả về mảng `result`.

## 4. Phân tích độ phức tạp
- **Độ phức tạp thời gian:** $O(N \log M)$, trong đó $N$ là tổng số phần tử của cả $M$ danh sách. Kích thước tối đa của Min-Heap luôn là $M$, mỗi phần tử được đẩy vào và lấy ra khỏi Heap đúng một lần với chi phí $O(\log M)$.
- **Độ phức tạp không gian:** $O(M)$ bộ nhớ phụ cho Min-Heap (không tính $O(N)$ cho mảng kết quả đầu ra).

## 5. Test Cases (Input & Output)
| STT | Mô tả | Input | Output mong đợi |
| --- | --- | --- | --- |
| 1 | 4 danh sách độ dài khác nhau, có số âm và trùng lặp | `[[10, 20, 30, 40], [-5, 15, 25], [20, 27, 29, 37, 48, 50], [-10, 0]]` | `[-10, -5, 0, 10, 15, 20, 20, 25, 27, 29, 30, 37, 40, 48, 50]` |
| 2 | Có danh sách rỗng xen kẽ (và kiểm tra toàn bộ rỗng) | `[[], [2, 4, 6], [], [1, 3]]` | `[1, 2, 3, 4, 6]` |
| 3 | Nhiều danh sách 1 phần tử (và trường hợp 1 danh sách) | `[[9], [1], [5], [3]]` | `[1, 3, 5, 9]` |

## 6. Hướng dẫn biên dịch và chạy
~~~bash
g++ -std=c++11 -O2 -Wall main.cpp -o main
./main
~~~
