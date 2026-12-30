# Bài 130: Fill Binary Matrix with Alternating Rectangles of 0 and 1 (Điền ma trận nhị phân với các hình chữ nhật xen kẽ 0 và 1)

- **Tuần:** Tuần 3 — Matrix
- **Thư mục:** `_130_fill_binary_matrix_with_alternating_rectangles_of_0_and_tuan_3_`
- **Ngôn ngữ:** C++ (chuẩn C++11)

## 1. Mô tả bài toán
Cho hai số nguyên dương `rows` ($M$) và `cols` ($N$). Hãy tạo một ma trận nhị phân kích thước $M \times N$ được lấp đầy bởi các hình chữ nhật đồng tâm xen kẽ giá trị `1` và `0` (viền ngoài cùng là `1`, lớp kế tiếp là `0`, rồi lại `1`, ...).

- **Đầu vào (Input):** Hai số nguyên `rows` và `cols`.
- **Đầu ra (Output):** Ma trận nhị phân `std::vector<std::vector<int>>` kích thước $M \times N$ thỏa mãn yêu cầu.

## 2. Ý tưởng & Cấu trúc dữ liệu
Ta sử dụng phương pháp **thu hẹp 4 biên (Boundary Shrinking / Spiral Layering)** tương tự bài toán duyệt ma trận xoắn ốc:
- Duy trì 4 biến biên: `top = 0`, `bottom = rows - 1`, `left = 0`, `right = cols - 1` cùng giá trị hiện tại `val = 1`.
- Ở mỗi vòng lặp, điền giá trị `val` cho toàn bộ 4 cạnh của hình chữ nhật ngoài cùng hiện tại (cạnh trên, cạnh phải, cạnh dưới nếu còn hàng, cạnh trái nếu còn cột), sau đó thu hẹp các biên vào trong và đảo giá trị `val = 1 - val`.

Cấu trúc dữ liệu sử dụng: `std::vector<std::vector<int>>` để lưu ma trận kết quả.

## 3. Các bước thực hiện giải thuật
1. **Bước 1:** Nếu `rows <= 0` hoặc `cols <= 0`, trả về ma trận rỗng.
2. **Bước 2:** Khởi tạo ma trận `mat` kích thước `rows x cols`, các biên `top = 0`, `bottom = rows - 1`, `left = 0`, `right = cols - 1`, và `val = 1`.
3. **Bước 3:** Lặp khi `top <= bottom` và `left <= right`:
   - Điền cạnh trên `mat[top][left..right] = val`, tăng `top`.
   - Điền cạnh phải `mat[top..bottom][right] = val`, giảm `right`.
   - Nếu `top <= bottom`: điền cạnh dưới `mat[bottom][right..left] = val`, giảm `bottom`.
   - Nếu `left <= right`: điền cạnh trái `mat[bottom..top][left] = val`, tăng `left`.
   - Đảo giá trị `val = 1 - val`.
4. **Bước 4:** Trả về ma trận `mat`.

## 4. Phân tích độ phức tạp
- **Độ phức tạp thời gian:** $O(M \times N)$ vì mỗi ô của ma trận được gán giá trị đúng một lần.
- **Độ phức tạp không gian:** $O(M \times N)$ để lưu ma trận kết quả đầu ra ($O(1)$ không gian phụ ngoài đầu ra).

## 5. Test Cases (Input & Output)
| STT | Mô tả | Input | Output mong đợi |
| --- | --- | --- | --- |
| 1 | Ma trận chữ nhật 5x6 gồm 3 lớp | `rows = 5, cols = 6` | `[[1,1,1,1,1,1],[1,0,0,0,0,1],[1,0,1,1,0,1],[1,0,0,0,0,1],[1,1,1,1,1,1]]` |
| 2 | Biên: 0x5, 1x1, 1x5 | `(0,5)`, `(1,1)`, `(1,5)` | `[]`, `[[1]]`, `[[1,1,1,1,1]]` |
| 3 | Ma trận vuông chẵn 4x4 | `rows = 4, cols = 4` | `[[1,1,1,1],[1,0,0,1],[1,0,0,1],[1,1,1,1]]` |

## 6. Hướng dẫn biên dịch và chạy
~~~bash
g++ -std=c++11 -O2 -Wall main.cpp -o main
./main
~~~
