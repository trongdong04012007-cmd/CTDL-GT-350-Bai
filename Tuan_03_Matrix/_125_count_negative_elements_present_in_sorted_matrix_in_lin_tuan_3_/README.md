# Bài 125: Count negative elements present in sorted matrix in linear time (Đếm số phần tử âm trong ma trận đã sắp xếp theo thời gian tuyến tính)

- **Tuần:** Tuần 3 — Matrix
- **Thư mục:** `_125_count_negative_elements_present_in_sorted_matrix_in_lin_tuan_3_`
- **Ngôn ngữ:** C++ (chuẩn C++11)

## 1. Mô tả bài toán
Cho một ma trận số nguyên kích thước $M \times N$ đã được sắp xếp theo thứ tự không giảm từ trái sang phải trên mỗi hàng và từ trên xuống dưới trên mỗi cột. Hãy đếm tổng số phần tử âm (giá trị $< 0$) xuất hiện trong ma trận với thời gian tuyến tính $O(M + N)$.

- **Đầu vào (Input):** Ma trận hai chiều `mat` kích thước $M \times N$.
- **Đầu ra (Output):** Một số nguyên là số lượng phần tử âm trong ma trận.

## 2. Ý tưởng & Cấu trúc dữ liệu
Thay vì duyệt toàn bộ ma trận mất $O(M \times N)$, ta tận dụng tính chất sắp xếp tăng dần theo cả hàng và cột bằng kỹ thuật **tìm kiếm bậc thang (Staircase Search)** xuất phát từ góc trên bên phải `(0, N - 1)`:
- Nếu `mat[r][c] < 0`: Vì hàng `r` tăng dần từ trái sang phải, toàn bộ các phần tử từ cột `0` đến cột `c` trên hàng `r` đều nhỏ hơn `0`. Ta cộng thêm `c + 1` vào kết quả và chuyển xuống hàng tiếp theo (`r + 1`).
- Nếu `mat[r][c] >= 0`: Vì cột `c` tăng dần từ trên xuống dưới, mọi phần tử phía dưới trong cột `c` đều $\ge 0$. Ta loại bỏ cột `c` bằng cách dịch sang trái (`c - 1`).

Cấu trúc dữ liệu sử dụng: `std::vector<std::vector<int>>` để lưu ma trận đầu vào và các biến chỉ số nguyên (`r`, `c`, `count`).

## 3. Các bước thực hiện giải thuật
1. **Bước 1:** Kiểm tra nếu ma trận rỗng (`mat.empty()` hoặc `mat[0].empty()`), trả về `0`.
2. **Bước 2:** Khởi tạo vị trí xuất phát ở góc trên bên phải: `r = 0`, `c = cols - 1`, và biến đếm `count = 0`.
3. **Bước 3:** Lặp khi `r < rows` và `c >= 0`:
   - Nếu `mat[r][c] < 0`, cập nhật `count += (c + 1)` và tăng `r` lên `1`.
   - Ngược lại (`mat[r][c] >= 0`), giảm `c` đi `1`.
4. **Bước 4:** Khi vòng lặp kết thúc, trả về `count`.

## 4. Phân tích độ phức tạp
- **Độ phức tạp thời gian:** $O(M + N)$ vì mỗi bước lặp, chỉ số hàng `r` tăng thêm `1` hoặc chỉ số cột `c` giảm đi `1`, nên tổng số bước tối đa là $M + N$.
- **Độ phức tạp không gian:** $O(1)$ không gian phụ (chỉ dùng một vài biến đếm và chỉ số).

## 5. Test Cases (Input & Output)
| STT | Mô tả | Input | Output mong đợi |
| --- | --- | --- | --- |
| 1 | Ma trận 4x4 có số âm, số 0 và số dương | `[[-7,-3,-1,5],[-5,-2,0,6],[-3,0,3,7],[1,2,4,8]]` | `6` |
| 2 | Trường hợp biên: ma trận rỗng và ma trận 1x1 âm | `[]` và `[[-10]]` | `0` và `1` |
| 3 | Ma trận 2x3 toàn số âm và 2x3 không âm | `[[-9,-8,-7],[-6,-5,-4]]` và `[[0,1,2],[3,4,5]]` | `6` và `0` |

## 6. Hướng dẫn biên dịch và chạy
~~~bash
g++ -std=c++11 -O2 -Wall main.cpp -o main
./main
~~~
