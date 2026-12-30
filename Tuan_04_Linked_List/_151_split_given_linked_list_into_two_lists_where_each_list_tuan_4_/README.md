# Bài 151: Split given linked list into two lists where each list containing alternating elements from it (Tách danh sách liên kết thành hai danh sách chứa các phần tử xen kẽ)

- **Tuần:** Tuần 4 — Linked List
- **Thư mục:** `_151_split_given_linked_list_into_two_lists_where_each_list_tuan_4_`
- **Ngôn ngữ:** C++ (chuẩn C++11)

## 1. Mô tả bài toán
Cho một danh sách liên kết đơn. Hãy tách danh sách đó thành hai danh sách con `first` và `second`, trong đó `first` chứa các phần tử ở vị trí 1, 3, 5, ... còn `second` chứa các phần tử ở vị trí 2, 4, 6, ... (giữ nguyên thứ tự xuất hiện ban đầu).
- **Input:** Con trỏ đầu `source` của danh sách liên kết đơn.
- **Output:** Hai con trỏ tham chiếu `firstRef` và `secondRef` trỏ tới hai danh sách kết quả.

## 2. Ý tưởng & Cấu trúc dữ liệu
- Sử dụng hai **node giả (dummy nodes)** `dummyA` và `dummyB` cùng hai con trỏ đuôi `tailA`, `tailB` để nối trực tiếp các node vào cuối mỗi danh sách con, giúp giữ nguyên thứ tự ban đầu mà không cần đảo ngược hay xử lý trường hợp đầu danh sách rỗng riêng biệt.
- Dùng một biến cờ boolean `takeFirst` luân phiên đổi trạng thái `true` / `false` sau mỗi node để phân phối đều các node từ `source` sang hai danh sách.

## 3. Các bước thực hiện giải thuật
1. **Bước 1:** Khởi tạo `dummyA`, `dummyB` và hai con trỏ đuôi `tailA = &dummyA`, `tailB = &dummyB`.
2. **Bước 2:** Đặt `curr = source` và `takeFirst = true`.
3. **Bước 3:** Duyệt khi `curr != nullptr`:
   - Lưu `nextNode = curr->next` và ngắt liên kết cũ `curr->next = nullptr`.
   - Nếu `takeFirst == true`, nối `curr` vào `tailA->next` và dịch `tailA`.
   - Ngược lại, nối `curr` vào `tailB->next` và dịch `tailB`.
   - Đảo cờ `takeFirst = !takeFirst` và tiến `curr = nextNode`.
4. **Bước 4:** Cập nhật `firstRef = dummyA.next` và `secondRef = dummyB.next`.

## 4. Phân tích độ phức tạp
- **Độ phức tạp thời gian:** $O(N)$ với $N$ là số node trong danh sách ban đầu (duyệt qua mỗi node đúng 1 lần).
- **Độ phức tạp không gian:** $O(1)$ vì tái sử dụng các node có sẵn của danh sách nguồn, chỉ dùng thêm 2 dummy node trên stack.

## 5. Test Cases (Input & Output)
| STT | Mô tả | Input | Output mong đợi |
| --- | --- | --- | --- |
| 1 | Danh sách số lượng lẻ (5 node) | `[1 -> 2 -> 3 -> 4 -> 5]` | `listA=[1 -> 3 -> 5], listB=[2 -> 4]` |
| 2 | Danh sách số lượng chẵn, giá trị lặp | `[10 -> 20 -> 10 -> 20 -> 10 -> 20]` | `listA=[10 -> 10 -> 10], listB=[20 -> 20 -> 20]` |
| 3 | Trường hợp biên (rỗng và 1 phần tử) | `[]` và `[-7]` | `([], [])` và `([-7], [])` |

## 6. Hướng dẫn biên dịch và chạy
~~~bash
g++ -std=c++11 -O2 -Wall main.cpp -o main
./main
~~~
