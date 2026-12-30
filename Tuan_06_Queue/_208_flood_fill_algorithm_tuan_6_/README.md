# Bài 208: Flood fill Algorithm (Thuật toán tô loang Flood Fill)

- **Tuần:** Tuần 6 — Queue
- **Thư mục:** `_208_flood_fill_algorithm_tuan_6_`
- **Ngôn ngữ:** C++ (chuẩn C++11)

## 1. Mô tả bài toán
Cho một ma trận ký tự kích thước $M \times N$ biểu diễn một bức ảnh gồm nhiều vùng màu khác nhau, tọa độ ô bắt đầu `(sr, sc)` và ký tự màu mới `replacement`. Hãy thay thế màu của ô `(sr, sc)` cùng toàn bộ các ô cùng màu ban đầu có liên thông 8 hướng (ngang, dọc, chéo) với ô bắt đầu bằng màu mới `replacement`.

- **Đầu vào (Input):** Ma trận `mat` kích thước $M \times N$, tọa độ `(sr, sc)`, màu thay thế `replacement`.
- **Đầu ra (Output):** Ma trận `mat` sau khi đã tô màu vùng liên thông chứa `(sr, sc)`.

## 2. Ý tưởng & Cấu trúc dữ liệu
- **Ý tưởng:** Đây là bài toán tìm thành phần liên thông trên lưới 2D. Ta sử dụng thuật toán **Tìm kiếm theo chiều rộng (BFS)** xuất phát từ ô `(sr, sc)` để loang dần sang các ô lân cận cùng màu ban đầu `target`.
- **Cấu trúc dữ liệu:** Sử dụng hàng đợi `std::queue<std::pair<int, int>>` để lưu tọa độ các ô cần xét tiếp theo. Thay đổi trực tiếp màu của ô trên ma trận sang `replacement` ngay khi đưa vào hàng đợi để đánh dấu đã thăm, tránh đưa một ô vào hàng đợi nhiều lần.
- **Lưu ý trường hợp biên:** Nếu `target == replacement` hoặc tọa độ ngoài biên thì dừng ngay để tránh lặp vô hạn hoặc truy cập ngoài mảng.

## 3. Các bước thực hiện giải thuật
1. **Bước 1:** Kiểm tra ma trận rỗng hoặc tọa độ `(sr, sc)` nằm ngoài biên; nếu có thì kết thúc.
2. **Bước 2:** Lưu màu gốc `target = mat[sr][sc]`. Nếu `target == replacement`, kết thúc ngay.
3. **Bước 3:** Khởi tạo hàng đợi `q`, gán `mat[sr][sc] = replacement` và đẩy `(sr, sc)` vào `q`.
4. **Bước 4:** Trong khi `q` chưa rỗng, lấy ô `(r, c)` ở đầu hàng đợi ra.
5. **Bước 5:** Duyệt qua 8 ô lân cận `(nr, nc)` xung quanh `(r, c)`. Nếu `(nr, nc)` hợp lệ và `mat[nr][nc] == target`, gán `mat[nr][nc] = replacement` và đẩy `(nr, nc)` vào `q`.
6. **Bước 6:** Lặp lại Bước 4–5 cho đến khi `q` rỗng.

## 4. Phân tích độ phức tạp
- **Độ phức tạp thời gian:** $O(M \times N)$ trong trường hợp xấu nhất khi toàn bộ ma trận có cùng một màu, vì mỗi ô được thăm và đưa vào hàng đợi tối đa 1 lần.
- **Độ phức tạp không gian:** $O(M \times N)$ cho hàng đợi `std::queue` ở trường hợp xấu nhất (toàn bộ đường biên loang cùng lúc).

## 5. Test Cases (Input & Output)
| STT | Mô tả | Input | Output mong đợi |
| --- | --- | --- | --- |
| 1 | Ma trận 10×10 tô vùng `'X'` thành `'C'` | `mat` 10×10, `(3, 9)`, `'C'` | Toàn bộ cụm `'X'` liên thông 8 hướng đổi thành `'C'` |
| 2 | Ma trận 1×1 với màu trùng rồi màu mới | `{{'A'}}`, `(0, 0)`, `'A'` rồi `'Z'` | Giữ nguyên `'A'` khi trùng màu; đổi thành `{{'Z'}}` với `'Z'` |
| 3 | Tọa độ ngoài biên và tô vùng `'0'` ở tâm 3×3 | `mat` 3×3, `(-1, 0)` rồi `(1, 1)`, `'9'` | Lệnh ngoài biên bị bỏ qua; các ô `'0'` đổi thành `'9'`, các ô `'1'` giữ nguyên |

## 6. Hướng dẫn biên dịch và chạy
~~~bash
g++ -std=c++11 -O2 -Wall main.cpp -o main
./main
~~~
