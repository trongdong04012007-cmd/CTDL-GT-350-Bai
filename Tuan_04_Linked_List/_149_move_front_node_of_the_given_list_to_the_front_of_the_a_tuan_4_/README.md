# Bài 149: Move front node of the given list to the front of the another list (Chuyển node đầu của danh sách này sang đầu danh sách kia)

- **Tuần:** Tuần 4 — Linked List
- **Thư mục:** `_149_move_front_node_of_the_given_list_to_the_front_of_the_a_tuan_4_`
- **Ngôn ngữ:** C++ (chuẩn C++11)

## 1. Mô tả bài toán
Cho hai danh sách liên kết đơn `dest` và `source`. Hãy gỡ node đầu tiên của danh sách `source` và gắn nó vào vị trí đầu tiên của danh sách `dest` mà không cấp phát hoặc giải phóng bộ nhớ mới.
- **Input:** Hai con trỏ tham chiếu `destRef` và `sourceRef`.
- **Output:** Trả về `true` nếu di chuyển thành công (`source` không rỗng) và cập nhật lại hai danh sách; trả về `false` nếu `source` rỗng.

## 2. Ý tưởng & Cấu trúc dữ liệu
- Thao tác này thực chất là kết hợp giữa `pop` trên `source` (nhưng không `delete` node) và `push` node đó vào đầu `dest`.
- Bằng cách truyền tham chiếu con trỏ (`Node*&`), ta có thể đổi trực tiếp liên kết của node đầu `source` sang `dest` chỉ trong vài phép gán con trỏ.

## 3. Các bước thực hiện giải thuật
1. **Bước 1:** Kiểm tra nếu `sourceRef == nullptr` (danh sách nguồn rỗng) thì trả về `false`.
2. **Bước 2:** Lưu con trỏ tới node cần chuyển: `Node* nodeToMove = sourceRef`.
3. **Bước 3:** Tách node khỏi đầu danh sách nguồn bằng cách tiến `sourceRef = sourceRef->next`.
4. **Bước 4:** Gắn node vào đầu danh sách đích: `nodeToMove->next = destRef` và `destRef = nodeToMove`.
5. **Bước 5:** Trả về `true`.

## 4. Phân tích độ phức tạp
- **Độ phức tạp thời gian:** $O(1)$ vì chỉ thực hiện các phép gán con trỏ cố định ở đầu hai danh sách.
- **Độ phức tạp không gian:** $O(1)$ vì tái sử dụng trực tiếp node sẵn có, không dùng thêm bộ nhớ động.

## 5. Test Cases (Input & Output)
| STT | Mô tả | Input | Output mong đợi |
| --- | --- | --- | --- |
| 1 | Cả hai danh sách đều khác rỗng | `dest=[1 -> 2 -> 3], source=[6 -> 4 -> 2]` | `dest=[6 -> 1 -> 2 -> 3], source=[4 -> 2]` |
| 2 | Đích rỗng, nguồn có 1 phần tử | `dest=[], source=[99]` | `dest=[99], source=[]` |
| 3 | Danh sách nguồn rỗng | `dest=[10 -> 20], source=[]` | `moved=false, dest=[10 -> 20], source=[]` |

## 6. Hướng dẫn biên dịch và chạy
~~~bash
g++ -std=c++11 -O2 -Wall main.cpp -o main
./main
~~~
