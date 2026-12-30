# Bài 127: Find all occurrences of given string in a character matrix (Tìm tất cả lần xuất hiện của chuỗi trong ma trận ký tự)

- **Tuần:** Tuần 3 — Matrix
- **Thư mục:** `_127_find_all_occurrences_of_given_string_in_a_character_mat_tuan_3_`
- **Ngôn ngữ:** C++ (chuẩn C++11)

## 1. Mô tả bài toán
Cho một ma trận ký tự kích thước $M \times N$ và một chuỗi ký tự `word`. Hãy tìm tất cả các lần xuất hiện của chuỗi `word` trong ma trận. Từ mỗi ô `(r, c)`, ta có thể di chuyển sang bất kỳ ô nào trong 8 ô lân cận (ngang, dọc, chéo) để ghép ký tự tiếp theo, với điều kiện mỗi ô chỉ được đi qua tối đa một lần trong cùng một đường đi.

- **Đầu vào (Input):** Ma trận ký tự `mat` kích thước $M \times N$ và chuỗi `word`.
- **Đầu ra (Output):** Danh sách tất cả các đường đi (dãy tọa độ `(r, c)`) khớp hoàn toàn với `word`.

## 2. Ý tưởng & Cấu trúc dữ liệu
Bài toán được giải bằng **Tìm kiếm theo chiều sâu kết hợp quay lui (DFS Backtracking)**:
- Duyệt mọi ô `(r, c)` trong ma trận làm điểm xuất phát nếu `mat[r][c] == word[0]`.
- Tại mỗi bước khớp ký tự `word[idx]`, đánh dấu ô hiện tại đã thăm (`visited[r][c] = true`) và thêm tọa độ vào đường đi `currentPath`.
- Nếu `idx == word.size() - 1`, ghi nhận `currentPath` vào danh sách kết quả `allPaths`.
- Ngược lại, thử đệ quy sang 8 hướng lân cận hợp lệ chưa được thăm.
- Khi quay lui, khôi phục `visited[r][c] = false` và xóa ô khỏi `currentPath`.

Cấu trúc dữ liệu sử dụng:
- Mảng `DR[8]`, `DC[8]` biểu diễn 8 hướng di chuyển.
- `std::vector<std::vector<bool>> visited` để tránh lặp lại ô trên cùng một đường đi.
- `std::vector<std::pair<int, int>>` lưu một đường đi hợp lệ.

## 3. Các bước thực hiện giải thuật
1. **Bước 1:** Kiểm tra điều kiện biên: nếu ma trận rỗng hoặc `word` rỗng thì trả về danh sách rỗng.
2. **Bước 2:** Khởi tạo ma trận đánh dấu `visited` toàn `false` và danh sách kết quả `allPaths`.
3. **Bước 3:** Duyệt từng ô `(r, c)` của ma trận; nếu `mat[r][c] == word[0]`, gọi hàm đệ quy `dfsSearch` tại `(r, c)` với `idx = 0`.
4. **Bước 4:** Trong `dfsSearch`:
   - Nếu `mat[r][c] != word[idx]`, dừng nhánh.
   - Đánh dấu `visited[r][c] = true` và đẩy `(r, c)` vào `currentPath`.
   - Nếu đã khớp ký tự cuối cùng của `word`, lưu `currentPath` vào `allPaths`.
   - Ngược lại, duyệt 8 ô kề `(nr, nc)`; nếu nằm trong ma trận và chưa thăm, gọi đệ quy với `idx + 1`.
   - Quay lui: pop khỏi `currentPath` và đặt `visited[r][c] = false`.
5. **Bước 5:** Trả về `allPaths`.

## 4. Phân tích độ phức tạp
- **Độ phức tạp thời gian:** $O(M \times N \times 8^L)$ trong trường hợp xấu nhất, với $L$ là độ dài chuỗi `word` (thực tế số nhánh giảm mạnh nhờ kiểm tra ký tự khớp và mảng `visited`).
- **Độ phức tạp không gian:** $O(M \times N + L)$ cho mảng `visited` và ngăn xếp đệ quy sâu tối đa $L$ (chưa tính bộ nhớ lưu các đường đi đầu ra).

## 5. Test Cases (Input & Output)
| STT | Mô tả | Input | Output mong đợi |
| --- | --- | --- | --- |
| 1 | Ma trận 5x5 tìm từ `"CODE"` | Ma trận 5x5 chuẩn, `word = "CODE"` | Tìm được `8` đường đi hợp lệ |
| 2 | Chuỗi rỗng, ma trận rỗng, chuỗi 1 ký tự `"A"` | `[['A','B'],['C','A']]`, `word = "A"` | `0` (rỗng) và `2` vị trí `(0,0)`, `(1,1)` |
| 3 | Chuỗi đối xứng `"ABA"` kiểm tra không đi lại ô cũ | `[['A','B'],['A','C']]`, `word = "ABA"` | `2` đường đi: `(0,0)->(0,1)->(1,0)` và `(1,0)->(0,1)->(0,0)` |

## 6. Hướng dẫn biên dịch và chạy
~~~bash
g++ -std=c++11 -O2 -Wall main.cpp -o main
./main
~~~
