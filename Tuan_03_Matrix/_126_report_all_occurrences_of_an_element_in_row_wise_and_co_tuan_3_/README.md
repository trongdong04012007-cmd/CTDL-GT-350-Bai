# Bài 126: Report all occurrences of an element in row wise and column wise sorted matrix in linear time (Liệt kê mọi vị trí xuất hiện của phần tử trong ma trận đã sắp xếp theo thời gian tuyến tính)

- **Tuần:** Tuần 3 — Matrix
- **Thư mục:** `_126_report_all_occurrences_of_an_element_in_row_wise_and_co_tuan_3_`
- **Ngôn ngữ:** C++ (chuẩn C++11)

## 1. Mô tả bài toán
Cho một ma trận số nguyên kích thước $M \times N$ được sắp xếp không giảm theo từng hàng và từng cột, cùng một giá trị mục tiêu `key`. Hãy tìm và liệt kê tất cả các cặp chỉ số `(row, col)` mà tại đó `mat[row][col] == key` trong thời gian tuyến tính.

- **Đầu vào (Input):** Ma trận `mat` kích thước $M \times N$ và số nguyên `key`.
- **Đầu ra (Output):** Danh sách các cặp tọa độ `(row, col)` thỏa mãn `mat[row][col] == key`.

## 2. Ý tưởng & Cấu trúc dữ liệu
Áp dụng kỹ thuật **tìm kiếm bậc thang (Staircase Search)** từ góc trên bên phải `(0, N - 1)`:
- Tại `(r, c)`, mọi phần tử ở các cột $> c$ (từ hàng `r` trở xuống) đều đã được loại trừ vì lớn hơn `key`.
- Nếu `mat[r][c] < key`, toàn bộ phần tử bên trái ở hàng `r` đều nhỏ hơn `key`, nên ta tăng `r`.
- Nếu `mat[r][c] > key`, toàn bộ phần tử bên dưới ở cột `c` đều lớn hơn `key`, nên ta giảm `c`.
- Nếu `mat[r][c] == key`, ta quét sang trái trên hàng `r` để lấy toàn bộ các vị trí có giá trị bằng `key` (hỗ trợ cả trường hợp ma trận có phần tử trùng lặp liên tiếp), ghi nhận theo thứ tự cột tăng dần rồi tăng `r` (giữ nguyên giới hạn cột `c` để không bỏ sót các phần tử ở hàng dưới).

Cấu trúc dữ liệu sử dụng: `std::vector<std::vector<int>>` cho ma trận và `std::vector<std::pair<int, int>>` để lưu danh sách tọa độ kết quả.

## 3. Các bước thực hiện giải thuật
1. **Bước 1:** Kiểm tra nếu ma trận rỗng, trả về danh sách rỗng.
2. **Bước 2:** Khởi tạo `r = 0`, `c = cols - 1`, và mảng kết quả `result`.
3. **Bước 3:** Lặp khi `r < rows` và `c >= 0`:
   - Nếu `mat[r][c] < key`: tăng `r` lên `1`.
   - Ngược lại nếu `mat[r][c] > key`: giảm `c` đi `1`.
   - Ngược lại (`mat[r][c] == key`):
     - Tìm chỉ số `left` nhỏ nhất sao cho các phần tử từ `left + 1` đến `c` trên hàng `r` đều bằng `key`.
     - Thêm lần lượt các cặp `(r, col)` với `col` từ `left + 1` đến `c` vào `result`.
     - Tăng `r` lên `1`.
4. **Bước 4:** Trả về `result`.

## 4. Phân tích độ phức tạp
- **Độ phức tạp thời gian:** $O(M + N + K)$ với $K$ là tổng số lần xuất hiện của `key` (khi các phần tử trên mỗi hàng phân biệt hoặc $K = O(M + N)$, thời gian là $O(M + N)$).
- **Độ phức tạp không gian:** $O(1)$ không gian phụ (không tính mảng `result` chứa đầu ra kích thước $O(K)$).

## 5. Test Cases (Input & Output)
| STT | Mô tả | Input | Output mong đợi |
| --- | --- | --- | --- |
| 1 | Ma trận 4x5 tìm `key = 3` | `[[-4,-3,-1,3,5],[-3,-2,2,4,6],[-1,1,3,5,8],[-1,2,4,7,9]], key = 3` | `[(0, 3), (2, 2)]` |
| 2 | Biên: ma trận rỗng và 1x1 (trúng & trượt) | `[[7]], key = 7` và `key = 10` | `[(0, 0)]` và `[]` |
| 3 | Ma trận có nhiều giá trị trùng lặp `key = 2` | `[[1,2,2],[2,2,3],[2,3,4]], key = 2` | `[(0, 1), (0, 2), (1, 0), (1, 1), (2, 0)]` |

## 6. Hướng dẫn biên dịch và chạy
~~~bash
g++ -std=c++11 -O2 -Wall main.cpp -o main
./main
~~~
