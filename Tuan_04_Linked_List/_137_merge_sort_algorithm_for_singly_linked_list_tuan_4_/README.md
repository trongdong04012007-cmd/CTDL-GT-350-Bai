# Bài 137: Merge Sort Algorithm for Singly Linked List (Thuật toán sắp xếp trộn cho danh sách liên kết đơn)

- **Tuần:** Tuần 4 — Linked List (Chủ đề liên quan: Divide & Conquer, Linked List, Sorting)
- **Thư mục:** `_137_merge_sort_algorithm_for_singly_linked_list_tuan_4_`
- **Ngôn ngữ:** C++ (chuẩn C++11)

## 1. Mô tả bài toán
Cho một danh sách liên kết đơn (Singly Linked List) gồm $n$ phần tử số nguyên chưa được sắp xếp. Hãy sắp xếp các nút trong danh sách theo thứ tự tăng dần bằng thuật toán **Merge Sort (Sắp xếp trộn)** bằng cách thay đổi liên kết con trỏ `next` giữa các nút (không tạo mảng phụ chứa dữ liệu).

- **Đầu vào (Input):** Con trỏ `head` của danh sách liên kết đơn.
- **Đầu ra (Output):** Danh sách liên kết đơn đã được sắp xếp theo thứ tự tăng dần.

## 2. Ý tưởng & Cấu trúc dữ liệu
- **Tại sao chọn Merge Sort cho Linked List?** Khác với mảng, danh sách liên kết không hỗ trợ truy cập ngẫu nhiên $O(1)$ nên Quick Sort kém hiệu quả hơn, trong khi Merge Sort rất phù hợp vì việc tách đôi danh sách và trộn hai danh sách đã sắp xếp có thể thực hiện hoàn toàn bằng điều chỉnh con trỏ mà không cần cấp phát mảng tạm $O(n)$.
- **Kỹ thuật chia đôi (Divide):** Sử dụng cặp con trỏ `slow` (tiến 1 bước) và `fast` (tiến 2 bước) để tìm chính xác nút giữa, rồi ngắt liên kết (`slow->next = nullptr`) chia danh sách thành 2 nửa độc lập.
- **Kỹ thuật trộn (Conquer / Merge):** Dùng nút giả `dummy` trên stack để nối lần lượt các nút nhỏ hơn vào đuôi danh sách kết quả theo vòng lặp (iterative merge), giúp tránh tràn ngăn xếp đệ quy khi danh sách dài và giữ ổn định thứ tự phần tử bằng nhau (stable sort).

## 3. Các bước thực hiện giải thuật
1. **Bước 1 (Điều kiện dừng):** Nếu danh sách rỗng (`head == nullptr`) hoặc chỉ có 1 nút (`head->next == nullptr`), không cần làm gì và kết thúc.
2. **Bước 2 (Chia đôi danh sách):** Gọi `splitList(head, a, b)` dùng kỹ thuật con trỏ nhanh/chậm để tách danh sách thành hai nửa `a` và `b`.
3. **Bước 3 (Đệ quy sắp xếp):** Gọi đệ quy `mergeSort(a)` và `mergeSort(b)` để sắp xếp từng nửa.
4. **Bước 4 (Trộn hai danh sách đã sắp xếp):** Gọi `sortedMerge(a, b)` duyệt đồng thời `a` và `b`, luôn chọn nút có `data <=` (giữ tính ổn định) nối vào `tail->next`, sau đó nối phần còn dư của `a` hoặc `b` vào cuối.
5. **Bước 5 (Cập nhật đầu danh sách):** Gán `headRef` bằng đầu danh sách sau khi trộn.

## 4. Phân tích độ phức tạp
- **Độ phức tạp thời gian:** $O(n \log n)$ trong mọi trường hợp (tốt nhất, trung bình, xấu nhất), với mỗi tầng đệ quy tốn $O(n)$ cho bước chia và trộn, có $\lceil \log_2 n \rceil$ tầng.
- **Độ phức tạp không gian:** $O(\log n)$ cho ngăn xếp lời gọi đệ quy của `mergeSort` (không cấp phát thêm nút mới trên heap).

## 5. Test Cases (Input & Output)
| STT | Mô tả | Input | Output mong đợi |
| --- | --- | --- | --- |
| 1 | Danh sách lộn xộn | `[4, 2, 1, 3, 5]` | `[1, 2, 3, 4, 5]` |
| 2 | Danh sách rỗng | `[]` | `[]` |
| 3 | Danh sách có 1 phần tử | `[42]` | `[42]` |
| 4 | Danh sách có số âm và phần tử trùng lặp | `[3, -1, 0, -1, 5, 3, -10]` | `[-10, -1, -1, 0, 3, 3, 5]` |
| 5 | Danh sách giảm dần hoàn toàn | `[5, 4, 3, 2, 1]` | `[1, 2, 3, 4, 5]` |

## 6. Hướng dẫn biên dịch và chạy
~~~bash
g++ -std=c++11 -O2 -Wall main.cpp -o main
./main
~~~
