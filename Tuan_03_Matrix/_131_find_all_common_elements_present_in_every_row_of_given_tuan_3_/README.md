# Bài 131: Find all common elements present in every row of given matrix (Tìm tất cả phần tử chung có mặt trong mọi hàng của ma trận)

- **Tuần:** Tuần 3 — Matrix
- **Thư mục:** `_131_find_all_common_elements_present_in_every_row_of_given_tuan_3_`
- **Ngôn ngữ:** C++ (chuẩn C++11)

## 1. Mô tả bài toán
Cho một ma trận số nguyên kích thước $M \times N$ (các hàng không nhất thiết phải được sắp xếp). Hãy tìm tất cả các phần tử phân biệt xuất hiện trong **mọi hàng** của ma trận.

- **Đầu vào (Input):** Ma trận 2 chiều `mat` gồm $M$ hàng, $N$ cột các số nguyên.
- **Đầu ra (Output):** Danh sách các phần tử phân biệt xuất hiện ở tất cả $M$ hàng (được sắp xếp tăng dần để kết quả mang tính xác định).

## 2. Ý tưởng & Cấu trúc dữ liệu
Để giải bài toán trong thời gian tuyến tính theo số phần tử của ma trận mà không cần sắp xếp từng hàng, ta sử dụng **Bảng băm (`std::unordered_map<int, int>`)**:
- Bảng băm `mp` ánh xạ mỗi giá trị `x` tới chỉ số hàng (đánh số từ `1`) xa nhất mà `x` đã xuất hiện liên tục từ hàng `0`.
- Cách đánh dấu theo chỉ số hàng `i + 1` giúp xử lý tự động trường hợp một phần tử bị **trùng lặp nhiều lần trong cùng một hàng** (vì ở hàng `i`, ta chỉ cập nhật `mp[val] = i + 1` nếu `mp[val]` đang bằng đúng `i`).

## 3. Các bước thực hiện giải thuật
1. **Bước 1:** Kiểm tra điều kiện biên: nếu ma trận rỗng hoặc có bất kỳ hàng nào rỗng, trả về danh sách rỗng.
2. **Bước 2:** Duyệt hàng đầu tiên (`i = 0`), gán `mp[mat[0][j]] = 1` cho mọi phần tử ở hàng `0`.
3. **Bước 3:** Duyệt các hàng tiếp theo `i` từ `1` đến `M - 1`:
   - Với mỗi phần tử `val = mat[i][j]`, kiểm tra xem `val` đã có trong `mp` và `mp[val] == i` hay chưa.
   - Nếu đúng, cập nhật `mp[val] = i + 1`.
4. **Bước 4:** Duyệt qua bảng băm `mp`, tất cả các khóa có giá trị bằng `M` đều là phần tử chung của mọi hàng; đưa vào mảng `result`.
5. **Bước 5:** Sắp xếp `result` tăng dần và trả về.

## 4. Phân tích độ phức tạp
- **Độ phức tạp thời gian:** $O(M \cdot N + K \log K)$ trung bình, trong đó $M \cdot N$ là tổng số phần tử của ma trận (mỗi thao tác tra cứu/cập nhật bảng băm mất $O(1)$ trung bình) và $K \le N$ là số lượng phần tử chung (cho bước sắp xếp đầu ra).
- **Độ phức tạp không gian:** $O(N)$ (hoặc tối đa số phần tử phân biệt ở hàng đầu tiên `mat[0]`) để lưu trữ bảng băm `mp`.

## 5. Test Cases (Input & Output)
| STT | Mô tả | Input | Output mong đợi |
| --- | --- | --- | --- |
| 1 | Ma trận cơ bản có phần tử trùng lặp trong cùng hàng | `[[1, 2, 1, 4, 8], [3, 7, 8, 5, 1], [8, 7, 7, 3, 1], [8, 1, 2, 7, 9]]` | `[1, 8]` |
| 2 | Ma trận 1 hàng chứa số âm và trùng lặp | `[[-5, 0, -5, 3, 0]]` | `[-5, 0, 3]` |
| 3 | Ma trận không có phần tử chung nào | `[[1, 2, 3], [4, 5, 6], [7, 8, 9]]` | `[]` |
| 4 | Ma trận rỗng (trường hợp biên) | `[]` | `[]` |

## 6. Hướng dẫn biên dịch và chạy
~~~bash
g++ -std=c++11 -O2 -Wall main.cpp -o main
./main
~~~
