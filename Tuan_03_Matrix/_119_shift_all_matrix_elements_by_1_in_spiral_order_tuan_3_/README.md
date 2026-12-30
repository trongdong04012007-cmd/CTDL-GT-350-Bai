# Bài 119: Shift all matrix elements by 1 in Spiral Order (Dịch toàn bộ phần tử ma trận 1 vị trí theo thứ tự xoắn ốc)

- **Tuần:** Tuần 3 — Matrix
- **Thư mục:** `_119_shift_all_matrix_elements_by_1_in_spiral_order_tuan_3_`
- **Ngôn ngữ:** C++ (chuẩn C++11)

## 1. Mô tả bài toán
Cho một ma trận kích thước $M \times N$. Hãy dịch chuyển tất cả các phần tử của ma trận tiến lên đúng **1 vị trí** theo thứ tự duyệt xoắn ốc cùng chiều kim đồng hồ (từ ngoài vào trong: cạnh trên từ trái sang phải, cạnh phải từ trên xuống dưới, cạnh dưới từ phải sang trái, cạnh trái từ dưới lên trên). Phần tử cuối cùng trong đường xoắn ốc sẽ được đưa về ô đầu tiên `(0, 0)`.

- **Input:** Ma trận 2 chiều `mat` gồm $M$ hàng và $N$ cột các số nguyên.
- **Output:** Ma trận `mat` sau khi đã dịch các phần tử 1 bước theo thứ tự xoắn ốc (thực hiện trực tiếp trên ma trận ban đầu).

## 2. Ý tưởng & Cấu trúc dữ liệu
Để dịch toàn bộ phần tử ngay tại chỗ (**in-place**, không cần mảng phụ lưu toàn bộ chuỗi xoắn ốc), ta dùng kỹ thuật **4 biên thu hẹp** (`top`, `bottom`, `left`, `right`) kết hợp một biến tạm `prev`:
- Khi đi qua từng ô trong thứ tự xoắn ốc, giá trị của ô trước đó (đang giữ trong `prev`) cần được gán vào ô hiện tại, đồng thời giữ lại giá trị cũ của ô hiện tại cho bước tiếp theo — chính là thao tác `std::swap(prev, mat[r][c])`.
- Sau khi duyệt hết toàn bộ ma trận theo đường xoắn ốc, `prev` sẽ nắm giữ giá trị của phần tử cuối cùng trong xoắn ốc; ta chỉ cần gán `mat[0][0] = prev` để hoàn tất vòng xoay.

Cấu trúc dữ liệu sử dụng: `std::vector<std::vector<int>>` lưu ma trận và 5 biến nguyên (`top`, `bottom`, `left`, `right`, `prev`).

## 3. Các bước thực hiện giải thuật
- **Bước 1:** Kiểm tra nếu ma trận rỗng (`mat.empty()` hoặc `mat[0].empty()`) thì kết thúc ngay.
- **Bước 2:** Khởi tạo 4 biên `top = 0`, `bottom = rows - 1`, `left = 0`, `right = cols - 1` và biến `prev = mat[0][0]`.
- **Bước 3:** Lặp trong khi `top <= bottom && left <= right`:
  - Duyệt hàng `top` từ `left` đến `right`, thực hiện `std::swap(prev, mat[top][j])`, sau đó tăng `top`.
  - Duyệt cột `right` từ `top` đến `bottom`, thực hiện `std::swap(prev, mat[i][right])`, sau đó giảm `right`.
  - Nếu `top <= bottom`, duyệt hàng `bottom` từ `right` về `left`, thực hiện `std::swap(prev, mat[bottom][j])`, sau đó giảm `bottom`.
  - Nếu `left <= right`, duyệt cột `left` từ `bottom` về `top`, thực hiện `std::swap(prev, mat[i][left])`, sau đó tăng `left`.
- **Bước 4:** Sau vòng lặp, gán `mat[0][0] = prev`.

## 4. Phân tích độ phức tạp
- **Độ phức tạp thời gian:** $O(M \times N)$ vì mỗi phần tử trong ma trận được thăm và hoán đổi đúng 1 lần.
- **Độ phức tạp không gian:** $O(1)$ không gian phụ vì mọi thao tác được thực hiện trực tiếp tại chỗ chỉ dùng các biến chỉ số và `prev`.

## 5. Test Cases (Input & Output)
| STT | Mô tả | Input | Output mong đợi |
| --- | --- | --- | --- |
| 1 | Ma trận chữ nhật 3x4 cơ bản | `[[1,2,3,4], [10,11,12,5], [9,8,7,6]]` | `[[12,1,2,3], [9,10,11,4], [8,7,6,5]]` |
| 2 | Trường hợp biên 1x1 | `[[42]]` | `[[42]]` |
| 3 | Trường hợp biên 1 hàng (1x4) | `[[1,2,3,4]]` | `[[4,1,2,3]]` |
| 4 | Ma trận 4x4 có số âm và số 0 | `[[-1,0,1,2], [3,4,5,6], [7,8,9,10], [11,12,13,14]]` | `[[8,-1,0,1], [7,3,4,2], [11,9,5,6], [12,13,14,10]]` |

## 6. Hướng dẫn biên dịch và chạy
~~~bash
g++ -std=c++11 -O2 -Wall main.cpp -o main
./main
~~~
