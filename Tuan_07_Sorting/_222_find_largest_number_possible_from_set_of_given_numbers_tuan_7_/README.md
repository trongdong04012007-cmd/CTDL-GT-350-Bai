# Bài 222: Find largest number possible from set of given numbers (Tìm số lớn nhất có thể ghép từ tập các số cho trước)

- **Tuần:** Tuần 7 — Sorting
- **Thư mục:** `_222_find_largest_number_possible_from_set_of_given_numbers_tuan_7_`
- **Ngôn ngữ:** C++ (chuẩn C++11)

## 1. Mô tả bài toán
Cho một mảng các số nguyên không âm `nums`. Hãy sắp xếp thứ tự các số này và ghép chúng lại thành một số tự nhiên lớn nhất có thể. Do kết quả ghép có thể vượt quá giới hạn kiểu số nguyên 64-bit, kết quả được trả về dưới dạng chuỗi (`std::string`).

**Đầu vào (Input):** Mảng số nguyên không âm `nums`.  
**Đầu ra (Output):** Chuỗi biểu diễn số lớn nhất ghép được (không chứa các chữ số `0` dư thừa ở đầu).

## 2. Ý tưởng & Cấu trúc dữ liệu
Việc so sánh trực tiếp theo giá trị số hoặc thứ tự từ điển thông thường đều không chính xác (ví dụ: `3` và `30` thì `"330" > "303"`, nên `3` phải đứng trước `30` dù `3 < 30` và `"3" < "30"`).
- Chuyển toàn bộ các số sang `std::string`.
- Sử dụng **bộ so sánh tùy chỉnh (Custom Comparator)** trong `std::sort`: chuỗi `a` đứng trước `b` khi và chỉ khi `a + b > b + a` (phép nối chuỗi). Quan hệ này thỏa mãn tính chất thứ tự yếu nghiêm ngặt (strict weak ordering), đảm bảo phép sắp xếp luôn cho cấu hình ghép tối ưu toàn cục.
- Lưu ý xử lý trường hợp đặc biệt khi tất cả các phần tử đều là `0`: thay vì trả về `"000"`, ta trả về `"0"`.

## 3. Các bước thực hiện giải thuật
1. **Bước 1:** Kiểm tra nếu mảng `nums` rỗng thì trả về chuỗi rỗng `""`.
2. **Bước 2:** Chuyển từng số nguyên trong `nums` thành `std::string` và lưu vào vector `strs`.
3. **Bước 3:** Sắp xếp `strs` bằng `std::sort` với hàm so sánh `compareLargest(a, b)` trả về `(a + b) > (b + a)`.
4. **Bước 4:** Nếu `strs[0] == "0"`, nghĩa là mọi phần tử đều bằng `0`, trả về `"0"`.
5. **Bước 5:** Nối lần lượt các chuỗi trong `strs` lại và trả về kết quả.

## 4. Phân tích độ phức tạp
- **Độ phức tạp thời gian:** $O(n \log n \cdot d)$ với $n$ là số lượng phần tử và $d$ là độ dài chữ số trung bình của mỗi số (do mỗi phép so sánh nối và đối chiếu hai chuỗi độ dài $O(d)$).
- **Độ phức tạp không gian:** $O(n \cdot d)$ để lưu mảng chuỗi và chuỗi kết quả.

## 5. Test Cases (Input & Output)
| STT | Mô tả | Input | Output mong đợi |
| --- | --- | --- | --- |
| 1 | Trường hợp cơ bản nhiều số | `[10, 68, 75, 7, 21, 12]` | `"77568211210"` |
| 2 | Các số có cùng tiền tố (`3`, `30`, `34`) | `[3, 30, 34, 5, 9]` | `"9534330"` |
| 3 | Tất cả phần tử bằng 0 | `[0, 0, 0]` | `"0"` |
| 4 | Mảng có đúng 1 phần tử | `[42]` | `"42"` |
| 5 | Mảng rỗng | `[]` | `""` |

## 6. Hướng dẫn biên dịch và chạy
~~~bash
g++ -std=c++11 -O2 -Wall main.cpp -o main
./main
~~~
