# Bài 135: Find shortest route in a device to construct the given string (Tìm lộ trình ngắn nhất trên thiết bị ma trận để gõ chuỗi cho trước)

- **Tuần:** Tuần 3 — Matrix
- **Thư mục:** `_135_find_shortest_route_in_a_device_to_construct_the_given_tuan_3_`
- **Ngôn ngữ:** C++ (chuẩn C++11)

## 1. Mô tả bài toán
Cho một thiết bị có bàn phím dạng ma trận $M \times N$ (ví dụ ma trận $6 \times 5$ chứa các chữ cái từ `A` đến `Z`, trong đó `'Z'` nằm ở `(5, 0)` và các ô `' '` còn lại ở hàng cuối là ô trống không thể đi vào). Con trỏ ban đầu đứng tại ô `(0, 0)` (`'A'`). Với mỗi bước, người dùng có thể di chuyển con trỏ theo 4 hướng (`U`: Lên, `D`: Xuống, `L`: Trái, `R`: Phải) hoặc bấm phím chọn (`!`: OK). Hãy tìm lộ trình ngắn nhất để tạo thành chuỗi `target`.

- **Đầu vào (Input):** Ma trận ký tự `grid` và chuỗi `target`.
- **Đầu ra (Output):** Chuỗi lệnh điều hướng ngắn nhất gồm các ký tự `'U'`, `'D'`, `'L'`, `'R'`, `'!'`.

## 2. Ý tưởng & Cấu trúc dữ liệu
Để giải tổng quát cho mọi ma trận (kể cả khi hàng cuối chỉ có `'Z'` và các ô trống `' '` không hợp lệ, tránh lỗi đi ra ngoài ô hợp lệ như khi đi từ `'Z'` sang các phím khác hoặc ngược lại), ta sử dụng **Tìm kiếm theo chiều rộng (BFS - `std::queue`)** trên lưới ma trận:
- Mỗi lần cần gõ ký tự `target[idx]` từ vị trí hiện tại `(curR, curC)`, BFS sẽ tìm đường đi ngắn nhất trên các ô hợp lệ (`grid[r][c] != ' '`) tới ô chứa `target[idx]`.
- Dùng mảng `parentDir` để truy vết hướng đi và ghép thêm ký tự `'!'` khi tới đích.

## 3. Các bước thực hiện giải thuật
1. **Bước 1:** Kiểm tra điều kiện biên: nếu ma trận rỗng hoặc `target` rỗng, trả về chuỗi rỗng `""`.
2. **Bước 2:** Đặt vị trí xuất phát `(curR, curC) = (0, 0)`.
3. **Bước 3:** Duyệt từng ký tự `ch` trong `target`:
   - Nếu `grid[curR][curC] == ch`, thêm `'!'` vào `route` và chuyển sang ký tự tiếp theo.
   - Ngược lại, chạy **BFS** từ `(curR, curC)` qua 4 hướng kề hợp lệ (`grid[nr][nc] != ' '`) cho tới khi gặp ô có `grid[r][c] == ch`.
   - Truy vết ngược từ đích về `(curR, curC)` qua `parentDir`, đảo ngược đoạn đường để thu được chuỗi bước đi, nối vào `route` và thêm `'!'`.
   - Cập nhật `(curR, curC)` thành tọa độ đích vừa tìm được.
4. **Bước 4:** Trả về chuỗi `route`.

## 4. Phân tích độ phức tạp
- **Độ phức tạp thời gian:** $O(K \cdot M \cdot N)$, trong đó $K$ là độ dài chuỗi `target` và $M \cdot N$ là kích thước lưới bàn phím (với bàn phím $6 \times 5$ thì mỗi lượt BFS tốn tối đa 30 ô, thực chất là $O(K)$).
- **Độ phức tạp không gian:** $O(M \cdot N)$ cho mảng `visited`, `parentDir` và hàng đợi BFS.

## 5. Test Cases (Input & Output)
| STT | Mô tả | Input | Output mong đợi |
| --- | --- | --- | --- |
| 1 | Chuỗi cơ bản trên lưới $6 \times 5$ | `"TECHIE"` | Tổng `16` bước di chuyển, gõ đúng `"TECHIE"` |
| 2 | Chuỗi đi qua ô `'Z'` cạnh ô trống | `"ZEBRA"` | Tổng `26` bước di chuyển, gõ đúng `"ZEBRA"` |
| 3 | Lặp ký tự tại gốc `(0, 0)` | `"AA"` | `"!!"` (`0` bước di chuyển) |
| 4 | Chuỗi rỗng (trường hợp biên) | `""` | `""` |

## 6. Hướng dẫn biên dịch và chạy
~~~bash
g++ -std=c++11 -O2 -Wall main.cpp -o main
./main
~~~
