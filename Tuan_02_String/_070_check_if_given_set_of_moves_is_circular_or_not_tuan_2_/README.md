# Bài 070: Check if given set of moves is circular or not (Kiểm tra tập hợp bước di chuyển có tạo thành vòng tròn khép kín hay không)

- **Tuần:** Tuần 2 — String
- **Thư mục:** `_070_check_if_given_set_of_moves_is_circular_or_not_tuan_2_`
- **Ngôn ngữ:** C++ (chuẩn C++11)

## 1. Mô tả bài toán
Một robot ban đầu đứng tại gốc tọa độ `(0, 0)` trên mặt phẳng 2D và hướng mặt về phía Bắc. Cho một chuỗi các lệnh di chuyển gồm các ký tự:
- `'M'` hoặc `'G'`: tiến thẳng 1 đơn vị theo hướng hiện tại.
- `'L'`: quay trái $90^\circ$ tại chỗ.
- `'R'`: quay phải $90^\circ$ tại chỗ.

Hãy kiểm tra xem chuỗi lệnh đó có tạo thành một hành trình khép kín (circular) hay không — tức là sau khi thực hiện hết chuỗi lệnh, robot có quay trở lại đúng điểm xuất phát `(0, 0)` hay không.

**Đầu vào (Input):** Chuỗi lệnh `moves`.  
**Đầu ra (Output):** `true` nếu tọa độ cuối cùng là `(0, 0)`, ngược lại `false`.

## 2. Ý tưởng & Cấu trúc dữ liệu
- Mô phỏng trạng thái robot bằng tọa độ nguyên `(x, y)` và biến hướng `dir` $\in \{0, 1, 2, 3\}$ tương ứng theo chiều kim đồng hồ: `0 = Bắc`, `1 = Đông`, `2 = Nam`, `3 = Tây`.
- Dùng hai mảng hằng số `dx[4] = {0, 1, 0, -1}` và `dy[4] = {1, 0, -1, 0}` để ánh xạ phép dịch chuyển theo từng hướng một cách gọn gàng, không cần nhiều nhánh `if/else`.
- Phép quay dùng toán học modulo 4:
  - Quay phải (`'R'`): `dir = (dir + 1) % 4`.
  - Quay trái (`'L'`): `dir = (dir + 3) % 4` (tránh số âm khi trừ 1).

## 3. Các bước thực hiện giải thuật
1. **Bước 1 (Khởi tạo trạng thái):** Đặt `x = 0`, `y = 0`, `dir = 0` (hướng Bắc).
2. **Bước 2 (Mô phỏng từng lệnh):** Duyệt lần lượt từng ký tự `cmd` trong `moves`:
   - Nếu `cmd == 'R'`: cập nhật `dir = (dir + 1) % 4`.
   - Nếu `cmd == 'L'`: cập nhật `dir = (dir + 3) % 4`.
   - Nếu `cmd == 'M'` hoặc `cmd == 'G'`: cập nhật `x += dx[dir]` và `y += dy[dir]`.
3. **Bước 3 (Kiểm tra kết thúc):** Sau khi duyệt hết chuỗi, trả về `true` nếu `x == 0 && y == 0`, ngược lại trả về `false`.

## 4. Phân tích độ phức tạp
- **Độ phức tạp thời gian:** $O(n)$, với $n$ là độ dài chuỗi `moves`, do mỗi lệnh chỉ được xử lý trong thời gian $O(1)$.
- **Độ phức tạp không gian:** $O(1)$, chỉ sử dụng một số lượng cố định các biến nguyên (`x`, `y`, `dir`) và mảng hướng kích thước 4.

## 5. Test Cases (Input & Output)
| STT | Mô tả | Input | Output mong đợi |
| --- | --- | --- | --- |
| 1 | Đi theo hình vuông khép kín về gốc | `"MMRMMRMMRMM"` | `true` |
| 2 | Hành trình không quay về `(0, 0)` | `"MRMLMRM"` | `false` |
| 3 | Chuỗi rỗng và chỉ xoay tại chỗ | `""`, `"LLRR"` | `true`, `true` |
| 4 | Ký tự `'G'`: tiến 1 bước rồi quay $180^\circ$ đi về | `"GLLG"` | `true` |

## 6. Hướng dẫn biên dịch và chạy
~~~bash
g++ -std=c++11 -O2 -Wall main.cpp -o main
./main
~~~
