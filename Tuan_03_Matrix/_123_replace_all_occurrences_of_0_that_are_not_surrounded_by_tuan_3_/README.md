# Bài 123: Replace all occurrences of 0 that are not surrounded by 1 in a binary matrix (Thay thế các số 0 không bị bao quanh bởi số 1 trong ma trận nhị phân)

- **Tuần:** Tuần 3 — Matrix
- **Thư mục:** `_123_replace_all_occurrences_of_0_that_are_not_surrounded_by_tuan_3_`
- **Ngôn ngữ:** C++ (chuẩn C++11)

## 1. Mô tả bài toán
Cho một ma trận nhị phân kích thước $M \times N$ chỉ gồm các giá trị `0` và `1`. Hãy thay thế toàn bộ các số `0` **không bị bao quanh hoàn toàn bởi các số `1`** thành `1`. Một số `0` được xem là không bị bao quanh bởi `1` nếu nó nằm trên 4 cạnh biên của ma trận hoặc có thể đi tới một ô `0` trên biên thông qua các ô `0` lân cận theo **8 hướng** (ngang, dọc và 4 hướng chéo).

- **Input:** Ma trận nhị phân `mat` kích thước $M \times N$.
- **Output:** Ma trận `mat` sau khi các số `0` thông với biên đã được đổi thành `1`, còn các số `0` bị bao bọc kín bởi `1` giữ nguyên giá trị `0`.

## 2. Ý tưởng & Cấu trúc dữ liệu
Thay vì kiểm tra từng ô `0` xem có thoát ra biên được không (dễ lặp công việc), ta làm ngược lại: **loang từ ngoài biên vào trong** bằng thuật toán **Tìm kiếm theo chiều rộng (BFS)**:
- Mọi ô `0` nằm trên 4 cạnh biên chắc chắn không bị bao quanh bởi `1`, nên được đổi thành `1` và đưa vào hàng đợi `std::queue`.
- Khi loang theo 8 hướng sang các ô `0` lân cận, mỗi ô `0` tìm thấy đều liên thông tới biên, do đó ta đổi ngay giá trị ô đó thành `1` và đẩy vào hàng đợi. Việc đổi `0 -> 1` ngay lúc đẩy vào hàng đợi vừa thực hiện biến đổi trực tiếp tại chỗ, vừa đóng vai trò đánh dấu đã thăm nên không cần mảng `visited`.

Cấu trúc dữ liệu: `std::queue<std::pair<int, int>>` cho hàng đợi BFS.

## 3. Các bước thực hiện giải thuật
- **Bước 1:** Kiểm tra ma trận rỗng; nếu rỗng thì kết thúc.
- **Bước 2:** Duyệt tất cả các ô trên 4 cạnh biên (`i == 0`, `i == rows - 1`, `j == 0`, `j == cols - 1`). Nếu `mat[i][j] == 0`, đặt `mat[i][j] = 1` và đẩy `(i, j)` vào hàng đợi `q`.
- **Bước 3:** Lặp khi hàng đợi `q` chưa rỗng:
  - Lấy phần tử đầu `cur` ra khỏi hàng đợi.
  - Duyệt cả 8 ô lân cận `(nr, nc)` xung quanh `cur`.
  - Nếu `(nr, nc)` nằm trong ma trận và `mat[nr][nc] == 0`, đặt `mat[nr][nc] = 1` và đẩy `(nr, nc)` vào `q`.
- **Bước 4:** Kết thúc BFS, mọi ô `0` còn lại đều là các ô bị bao quanh hoàn toàn bởi `1`.

## 4. Phân tích độ phức tạp
- **Độ phức tạp thời gian:** $O(M \times N)$ vì mỗi ô trong ma trận được đưa vào hàng đợi và xét 8 lân cận tối đa 1 lần.
- **Độ phức tạp không gian:** $O(M \times N)$ trong trường hợp xấu nhất cho hàng đợi BFS khi phần lớn ma trận là `0` nối với biên.

## 5. Test Cases (Input & Output)
| STT | Mô tả | Input | Output mong đợi |
| --- | --- | --- | --- |
| 1 | Ma trận 10x10 có cả vùng 0 kín và vùng 0 chạm biên | Ma trận 10x10 có `0` ở biên trên, trái, phải và các cụm `0` kín bên trong | Các `0` chạm biên đổi thành `1`; các cụm `0` kín ở `(1,1)..(2,2)`, `(3,4)..(4,6)`, `(5,7)..(6,7)`, `(7,4)..(7,5)`, `(8,3)`, `(8,6)`, `(3,8)` giữ nguyên `0` |
| 2 | Chuỗi `0` nối với biên theo đường chéo | `[[0,1,1,1], [1,0,1,1], [1,1,0,1], [1,1,1,1]]` | Toàn bộ thành `1` |
| 3 | Trường hợp biên 1x1 chứa `0` | `[[0]]` | `[[1]]` |
| 4 | Ma trận 3x3 có `0` bị bao quanh kín | `[[1,1,1], [1,0,1], [1,1,1]]` | `[[1,1,1], [1,0,1], [1,1,1]]` |

## 6. Hướng dẫn biên dịch và chạy
~~~bash
g++ -std=c++11 -O2 -Wall main.cpp -o main
./main
~~~
