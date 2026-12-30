# Bài 111: Construct the longest palindrome by shuffling or deleting characters from a string (Xây dựng chuỗi đối xứng dài nhất bằng cách hoán vị hoặc xóa ký tự)

- **Tuần:** Tuần 2 — String
- **Thư mục:** `_111_construct_the_longest_palindrome_by_shuffling_or_deleti_tuan_2_`
- **Ngôn ngữ:** C++ (chuẩn C++11)

## 1. Mô tả bài toán
Cho một chuỗi ký tự `s`. Ta được phép sắp xếp lại vị trí (hoán vị) và/hoặc xóa bớt một số ký tự tùy ý trong `s`. Hãy dựng một **chuỗi đối xứng (palindrome) có độ dài lớn nhất có thể**.
- **Đầu vào:** Chuỗi `s` (độ dài $n \ge 0$).
- **Đầu ra:** Một chuỗi palindrome dài nhất tạo thành từ các ký tự của `s`.

## 2. Ý tưởng & Cấu trúc dữ liệu
- **Đếm tần suất (Frequency Array):** Mọi chuỗi đối xứng đều được ghép từ hai nửa đối xứng nhau cộng thêm tối đa 1 ký tự nằm chính giữa:
  - Mỗi ký tự xuất hiện $k$ lần có thể đóng góp $\lfloor k / 2 \rfloor$ cặp đối xứng vào hai nửa `left` và `right`.
  - Nếu tồn tại ít nhất một ký tự có tần suất lẻ ($k \bmod 2 = 1$), ta chọn 1 ký tự như vậy làm tâm `mid` để tăng độ dài thêm 1. Các ký tự lẻ dư còn lại bắt buộc bị loại bỏ.
- Dùng mảng đếm tĩnh `freq[256]` (cho bảng mã ASCII) để đếm nhanh trong $O(1)$ truy xuất và duyệt theo thứ tự ASCII tăng dần để kết quả luôn xác định.

## 3. Các bước thực hiện giải thuật
1. **Bước 1:** Khởi tạo mảng `freq[256] = {0}` và đếm số lần xuất hiện của từng ký tự trong `s` (ép kiểu `unsigned char` để an toàn với mọi giá trị byte).
2. **Bước 2:** Duyệt `code` từ `0` đến `255`:
   - Thêm `freq[code] / 2` bản sao của ký tự `(char)code` vào chuỗi nửa trái `left`.
   - Nếu `freq[code] % 2 == 1` và chưa chọn ký tự giữa (`!hasMid`), lưu `mid = (char)code` và đánh dấu `hasMid = true`.
3. **Bước 3:** Sao chép `left` sang `right` rồi đảo ngược `right`.
4. **Bước 4:** Nối `left + mid + right` (nếu `hasMid`) hoặc `left + right` rồi trả về kết quả.

## 4. Phân tích độ phức tạp
- **Độ phức tạp thời gian:** $O(n + \Sigma)$ với $n$ là độ dài chuỗi và $\Sigma = 256$ (hằng số), do đó độ phức tạp tiệm cận là $O(n)$.
- **Độ phức tạp không gian:** $O(n + \Sigma) = O(n)$ để lưu chuỗi kết quả và mảng đếm kích thước cố định 256.

## 5. Test Cases (Input & Output)
| STT | Mô tả | Input | Output mong đợi |
| --- | --- | --- | --- |
| 1 | Có ký tự lẻ dư cần xóa | `"ABBDAB"` | `"ABBBA"` (độ dài 5) |
| 2 | Chuỗi chữ thường có nhiều cặp | `"abccccdd"` | `"ccdadcc"` (độ dài 7) |
| 3 | Tất cả tần suất đều chẵn | `"aabbcc"` | `"abccba"` (độ dài 6) |
| 4 | Mọi ký tự đều phân biệt | `"abcde"` | `"a"` (độ dài 1) |
| 5 | Chuỗi rỗng (trường hợp biên) | `""` | `""` (độ dài 0) |

## 6. Hướng dẫn biên dịch và chạy
~~~bash
g++ -std=c++11 -O2 -Wall main.cpp -o main
./main
~~~
