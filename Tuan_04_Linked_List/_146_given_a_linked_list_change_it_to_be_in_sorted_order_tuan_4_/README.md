# Bài 146: Given a linked list, change it to be in sorted order (Sắp xếp danh sách liên kết theo thứ tự tăng dần)

- **Tuần:** Tuần 4 — Linked List
- **Thư mục:** `_146_given_a_linked_list_change_it_to_be_in_sorted_order_tuan_4_`
- **Ngôn ngữ:** C++ (chuẩn C++11)

## 1. Mô tả bài toán
Cho một danh sách liên kết đơn chưa được sắp xếp. Hãy sắp xếp lại các node trong danh sách sao cho các giá trị tăng dần.
- **Input:** Con trỏ đầu `head` của danh sách liên kết đơn bất kỳ.
- **Output:** Danh sách liên kết đơn đã được sắp xếp theo thứ tự không giảm.

## 2. Ý tưởng & Cấu trúc dữ liệu
- Đối với danh sách liên kết đơn, **Merge Sort (Sắp xếp trộn)** là thuật toán tối ưu nhất vì không yêu cầu truy cập ngẫu nhiên ($O(1)$ theo chỉ số) như Quick Sort hay Heap Sort, đồng thời đạt độ phức tạp $O(N \log N)$ ổn định trong mọi trường hợp và không cần cấp phát thêm node mới (chỉ nối lại con trỏ `next`).
- Thuật toán chia đôi danh sách bằng kỹ thuật hai con trỏ nhanh/chậm (`fast` / `slow`), đệ quy sắp xếp từng nửa, rồi trộn hai danh sách đã sắp xếp lại bằng một `dummy node`.

## 3. Các bước thực hiện giải thuật
1. **Bước 1 (Điều kiện dừng):** Nếu danh sách rỗng hoặc chỉ có 1 phần tử (`head == nullptr || head->next == nullptr`), danh sách đã ở trạng thái sắp xếp nên trả về ngay.
2. **Bước 2 (Chia đôi danh sách - `splitList`):** Dùng hai con trỏ `slow` (đi 1 bước) và `fast` (đi 2 bước) để tìm điểm giữa, ngắt liên kết thành hai danh sách con `a` và `b`.
3. **Bước 3 (Đệ quy sắp xếp):** Gọi đệ quy `mergeSort(a)` và `mergeSort(b)` để sắp xếp từng nửa.
4. **Bước 4 (Trộn - `sortedMerge`):** Dùng `dummy node` và con trỏ `tail` để so sánh từng node đầu của `a` và `b`, lần lượt nối node nhỏ hơn vào `tail->next`, cuối cùng nối phần còn dư của `a` hoặc `b`.
5. **Bước 5:** Cập nhật `headRef` trỏ vào đầu danh sách vừa trộn.

## 4. Phân tích độ phức tạp
- **Độ phức tạp thời gian:** $O(N \log N)$ trong mọi trường hợp (tốt nhất, trung bình, xấu nhất), với $N$ là số lượng node.
- **Độ phức tạp không gian:** $O(\log N)$ cho ngăn xếp lời gọi đệ quy (không cấp phát thêm node mới).

## 5. Test Cases (Input & Output)
| STT | Mô tả | Input | Output mong đợi |
| --- | --- | --- | --- |
| 1 | Danh sách chưa sắp xếp | `[5 -> 3 -> 4 -> 1 -> 2]` | `[1 -> 2 -> 3 -> 4 -> 5]` |
| 2 | Danh sách rỗng và 1 phần tử | `[]` và `[42]` | `[]` và `[42]` |
| 3 | Danh sách có số âm và phần tử trùng | `[6 -> 3 -> 4 -> 8 -> 2 -> 9 -> 3 -> -4 -> 0 -> -4]` | `[-4 -> -4 -> 0 -> 2 -> 3 -> 3 -> 4 -> 6 -> 8 -> 9]` |

## 6. Hướng dẫn biên dịch và chạy
~~~bash
g++ -std=c++11 -O2 -Wall main.cpp -o main
./main
~~~
