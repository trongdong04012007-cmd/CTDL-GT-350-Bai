# Bài 046: Partition an array into two sub-arrays with the same sum (Chia mảng thành hai mảng con liên tiếp có tổng bằng nhau)

- **Tuần:** Tuần 1 — Array
- **Thư mục:** `_046_partition_an_array_into_two_sub_arrays_with_the_same_su_tuan_1_`
- **Ngôn ngữ:** C++ (chuẩn C++11)

## 1. Mô tả bài toán
Cho một mảng số nguyên `nums` gồm $n$ phần tử. Hãy kiểm tra xem có thể chia mảng thành hai mảng con liên tiếp khác rỗng `[0 .. splitIdx - 1]` và `[splitIdx .. n - 1]` sao cho tổng các phần tử trong hai mảng con bằng nhau hay không. Nếu có, trả về chỉ số chia `splitIdx` đầu tiên tìm được; ngược lại trả về `-1`.

- **Input:** Mảng số nguyên `nums`.
- **Output:** Chỉ số chia `splitIdx` ($1 \le \text{splitIdx} \le n - 1$) hoặc `-1` nếu không tồn tại.

## 2. Ý tưởng & Cấu trúc dữ liệu
Thay vì tính lại tổng của hai nửa tại mỗi điểm chia, ta chỉ cần tính tổng toàn bộ mảng `totalSum` một lần trước:
- Khi duyệt chỉ số `i` từ `0` đến `n - 2`, ta duy trì tổng tiền tố `leftSum` của đoạn `[0 .. i]`.
- Khi đó, tổng của đoạn còn lại `[i + 1 .. n - 1]` chính là `rightSum = totalSum - leftSum`.
- Nếu `leftSum == rightSum`, vị trí `i + 1` là điểm chia hợp lệ.
- Dùng kiểu `long long` cho tổng để tránh tràn số nguyên khi các phần tử có giá trị lớn.
- **Cấu trúc dữ liệu:** Không cần mảng phụ; chỉ dùng các biến `long long` lưu `totalSum` và `leftSum`.

## 3. Các bước thực hiện giải thuật
1. **Bước 1:** Kiểm tra điều kiện biên; nếu kích thước mảng $n < 2$, không thể tách thành hai mảng con khác rỗng nên trả về `-1`.
2. **Bước 2:** Duyệt qua toàn bộ mảng để tính `totalSum`.
3. **Bước 3:** Khởi tạo `leftSum = 0`.
4. **Bước 4:** Duyệt `i` từ `0` đến `n - 2` (dừng ở `n - 2` để phần bên phải còn ít nhất 1 phần tử):
   - Cộng `nums[i]` vào `leftSum`.
   - Tính `rightSum = totalSum - leftSum`.
   - Nếu `leftSum == rightSum`, trả về `i + 1`.
5. **Bước 5:** Nếu vòng lặp kết thúc mà không tìm thấy điểm chia, trả về `-1`.

## 4. Phân tích độ phức tạp
- **Độ phức tạp thời gian:** $O(n)$, với $n$ là số phần tử của mảng (tối đa 2 lượt duyệt tuyến tính).
- **Độ phức tạp không gian:** $O(1)$ vì chỉ sử dụng các biến tổng và biến đếm cố định.

## 5. Test Cases (Input & Output)
| STT | Mô tả | Input | Output mong đợi |
| --- | --- | --- | --- |
| 1 | Trường hợp cơ bản chia được (`[6, -4]` và `[-3, 2, 3]`) | `[6, -4, -3, 2, 3]` | `2` |
| 2 | Không tồn tại cách chia hợp lệ | `[1, 2, 3, 4]` | `-1` |
| 3 | Có số âm và hai nửa đều có tổng bằng `0` | `[3, -3, 1, -1]` | `2` |
| 4 | Trường hợp biên mảng có 1 phần tử | `[5]` | `-1` |

## 6. Hướng dẫn biên dịch và chạy
~~~bash
g++ -std=c++11 -O2 -Wall main.cpp -o main
./main
~~~
