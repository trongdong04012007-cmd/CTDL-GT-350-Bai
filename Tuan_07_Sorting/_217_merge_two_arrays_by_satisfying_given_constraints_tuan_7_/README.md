# Bài 217: Merge two arrays by satisfying given constraints (Trộn hai mảng theo ràng buộc cho trước)

- **Tuần:** Tuần 7 — Sorting
- **Thư mục:** `_217_merge_two_arrays_by_satisfying_given_constraints_tuan_7_`
- **Ngôn ngữ:** C++ (chuẩn C++11)

## 1. Mô tả bài toán
Cho hai mảng số nguyên đã được sắp xếp tăng dần `X` (kích thước `m`) và `Y` (kích thước `n`), trong đó `m >= n` và mảng `X` có đúng `n` ô trống được biểu diễn bằng giá trị `0` (các phần tử khác `0` trong `X` đều đã tăng dần). Hãy trộn toàn bộ các phần tử của `Y` vào các ô trống của `X` ngay tại chỗ sao cho mảng `X` kết quả được sắp xếp tăng dần.

**Đầu vào (Input):** Mảng `X` kích thước `m` chứa `n` số `0` và mảng `Y` kích thước `n` đã sắp xếp.  
**Đầu ra (Output):** Mảng `X` sau khi trộn xong, gồm đủ `m` phần tử đã sắp xếp tăng dần.

## 2. Ý tưởng & Cấu trúc dữ liệu
Nếu chèn từng phần tử của `Y` vào `X` từ trái sang phải, ta sẽ phải dịch chuyển nhiều phần tử gây tốn thời gian $O(m \cdot n)$ hoặc đè mất dữ liệu chưa xét. Để giải quyết trong thời gian tuyến tính $O(m + n)$ và bộ nhớ $O(1)$ trên `std::vector<int>`:
- Dồn tất cả các phần tử khác `0` của `X` về đầu mảng `X[0..k-1]`, giữ nguyên thứ tự tăng dần.
- Khi đó phần cuối `X[k..m-1]` hoàn toàn là vùng trống có độ dài đúng bằng `n`.
- Áp dụng kỹ thuật **hai con trỏ ngược (reverse two-pointer merge)** từ cuối mảng về đầu: luôn chọn phần tử lớn hơn giữa `X[i]` và `Y[j]` đặt vào vị trí ghi `write` giảm dần từ `m - 1` về `0`.

## 3. Các bước thực hiện giải thuật
1. **Bước 1:** Kiểm tra nếu `Y` rỗng (`n == 0`) thì không cần làm gì, kết thúc hàm.
2. **Bước 2:** Duyệt mảng `X` từ đầu đến cuối với biến ghi `k = 0`; mỗi khi gặp `X[i] != 0`, gán `X[k++] = X[i]`. Sau bước này có `k` phần tử hợp lệ ở đầu `X`.
3. **Bước 3:** Khởi tạo ba chỉ số: `i = k - 1` (cuối phần hợp lệ của `X`), `j = n - 1` (cuối mảng `Y`), và `write = k + n - 1` (cuối mảng `X`).
4. **Bước 4:** Chừng nào `i >= 0` và `j >= 0`, so sánh `X[i]` với `Y[j]`, đưa giá trị lớn hơn vào `X[write--]` và giảm con trỏ tương ứng.
5. **Bước 5:** Nếu `Y` vẫn còn phần tử (`j >= 0`), chép nốt vào `X[write--]`. (Nếu `X` còn phần tử thì chúng đã nằm sẵn đúng vị trí ở đầu mảng).

## 4. Phân tích độ phức tạp
- **Độ phức tạp thời gian:** $O(m + n)$, gồm một lượt dồn phần tử của `X` ($O(m)$) và một lượt trộn ngược ($O(m + n)$).
- **Độ phức tạp không gian:** $O(1)$ vì thao tác trực tiếp trên mảng `X` với số lượng biến đếm cố định.

## 5. Test Cases (Input & Output)
| STT | Mô tả | Input | Output mong đợi |
| --- | --- | --- | --- |
| 1 | Trường hợp cơ bản có các ô trống xen kẽ | `X = [0, 2, 0, 3, 0, 5, 6, 0, 0]`, `Y = [1, 8, 9, 10, 15]` | `[1, 2, 3, 5, 6, 8, 9, 10, 15]` |
| 2 | Mảng có số âm và giá trị trùng lặp | `X = [-5, 0, -1, 0, 4, 0]`, `Y = [-10, -1, 7]` | `[-10, -5, -1, -1, 4, 7]` |
| 3 | Toàn bộ mảng `X` đều là ô trống | `X = [0, 0, 0]`, `Y = [2, 4, 6]` | `[2, 4, 6]` |
| 4 | Mảng `Y` rỗng | `X = [1, 3, 5]`, `Y = []` | `[1, 3, 5]` |

## 6. Hướng dẫn biên dịch và chạy
~~~bash
g++ -std=c++11 -O2 -Wall main.cpp -o main
./main
~~~
