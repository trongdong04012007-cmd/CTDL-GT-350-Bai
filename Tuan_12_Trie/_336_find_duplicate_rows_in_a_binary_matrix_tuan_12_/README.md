# Bài 336: Find Duplicate rows in a binary matrix (Tìm các hàng trùng lặp trong ma trận nhị phân)

- **Tuần:** Tuần 12 — Trie
- **Thư mục:** `_336_find_duplicate_rows_in_a_binary_matrix_tuan_12_`
- **Ngôn ngữ:** C++ (chuẩn C++11)

## 1. Mô tả bài toán
Cho một ma trận nhị phân kích thước $M \times N$ chỉ gồm các phần tử `0` và `1`. Hãy tìm chỉ số của tất cả các hàng trùng lặp (tức những hàng đã xuất hiện giống hệt ở một hàng phía trước).

- **Đầu vào:** Ma trận nhị phân `matrix` gồm $M$ hàng, $N$ cột.
- **Đầu ra:** Danh sách chỉ số hàng (0-based) của các hàng bị lặp lại.

## 2. Ý tưởng & Cấu trúc dữ liệu
Sử dụng **Trie nhị phân (Binary Trie)**:
- Mỗi nút trên Binary Trie chỉ có đúng **2 con** ứng với bit `0` và bit `1`, kèm cờ `isEnd` đánh dấu đã có hàng kết thúc tại nút đó.
- Do mỗi hàng chỉ gồm dãy `0/1` độ dài $N$, ta chèn từng hàng vào Binary Trie từ trái sang phải. Nếu đi hết $N$ cột của hàng mà nút đích đã có `isEnd == true`, chứng tỏ hàng này trùng hoàn toàn với một hàng trước đó.

## 3. Các bước thực hiện giải thuật
1. **Bước 1:** Kiểm tra nếu ma trận rỗng thì trả về danh sách rỗng.
2. **Bước 2:** Khởi tạo một `BinaryTrie` với nút gốc `root`.
3. **Bước 3:** Duyệt từng hàng `r` từ `0` đến `M - 1`:
   - Bắt đầu từ `root`, duyệt từng phần tử `bit` của hàng `matrix[r]`.
   - Nếu nhánh con `children[bit]` chưa tồn tại thì cấp phát nút mới; di chuyển tới `children[bit]`.
   - Sau khi đi hết hàng `r`, kiểm tra `curr->isEnd`:
     - Nếu `true`: hàng `r` bị trùng lặp, thêm `r` vào danh sách kết quả.
     - Nếu `false`: đánh dấu `curr->isEnd = true`.
4. **Bước 4:** Trả về danh sách các chỉ số hàng trùng lặp.

## 4. Phân tích độ phức tạp
- **Độ phức tạp thời gian:** $O(M \cdot N)$, vì mỗi ô của ma trận được xử lý đúng một lần trong $O(1)$.
- **Độ phức tạp không gian:** $O(M \cdot N)$ trong trường hợp xấu nhất khi các hàng phân biệt hoàn toàn.

## 5. Test Cases (Input & Output)
| STT | Mô tả | Input | Output mong đợi |
| --- | --- | --- | --- |
| 1 | Ma trận 5x5 có hàng lặp lại | `[[1,0,0,1,0], [0,1,1,0,0], [1,0,0,1,0], [0,0,1,1,0], [0,1,1,0,0]]` | `[2, 4]` |
| 2 | Ma trận không có hàng trùng | `[[0,0,0], [0,0,1], [0,1,0], [1,0,0]]` | `[]` |
| 3 | Ma trận rỗng, 1 hàng, tất cả hàng giống nhau | `empty`, `[[1,0,1]]`, `4 hàng [1,1]` | `[]` / `[]` / `[1, 2, 3]` |

## 6. Hướng dẫn biên dịch và chạy
~~~bash
g++ -std=c++11 -O2 -Wall main.cpp -o main
./main
~~~
