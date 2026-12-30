# Bài 008: Shuffle a given array of elements (Fisher–Yates shuffle) (Xáo trộn mảng bằng thuật toán Fisher–Yates)

- **Tuần:** Tuần 1 — Array
- **Thư mục:** `_008_shuffle_a_given_array_of_elements_fisher_yates_shuffle_tuan_1_`
- **Ngôn ngữ:** C++ (chuẩn C++11)

## 1. Mô tả bài toán
Cho một mảng số nguyên `nums` gồm $n$ phần tử. Hãy xáo trộn (tạo hoán vị ngẫu nhiên) các phần tử của mảng tại chỗ (in-place) sao cho mọi hoán vị trong tổng số $n!$ hoán vị đều có xác suất xuất hiện như nhau ($\frac{1}{n!}$).

- **Input:** Mảng số nguyên `nums` có $n$ phần tử và bộ sinh số giả ngẫu nhiên `rng` (`std::mt19937`).
- **Output:** Mảng `nums` sau khi được xáo trộn đều tại chỗ, bảo toàn kích thước và tập phần tử ban đầu.

## 2. Ý tưởng & Cấu trúc dữ liệu
Sử dụng thuật toán **Fisher–Yates Shuffle** (còn gọi là Knuth Shuffle):
- Duyệt ngược từ cuối mảng về đầu mảng (`i` từ `n - 1` về `1`).
- Tại mỗi bước `i`, chọn ngẫu nhiên một chỉ số `j` trong đoạn `[0, i]` với xác suất đều $\frac{1}{i + 1}$ bằng `std::uniform_int_distribution<int>(0, i)`, rồi hoán đổi `nums[i]` và `nums[j]`.
- Vì phần tử nằm ở vị trí `i` được chọn từ $i + 1$ phần tử còn lại chưa cố định, xác suất để một phần tử bất kỳ rơi vào bất kỳ vị trí nào đều bằng $\frac{1}{n}$, đảm bảo mọi hoán vị đều đồng xác suất.

## 3. Các bước thực hiện giải thuật
1. **Bước 1:** Lấy kích thước mảng `n = nums.size()`. Nếu `n <= 1`, mảng không cần thay đổi.
2. **Bước 2:** Lặp `i` giảm dần từ `n - 1` xuống `1`:
   - Sinh số nguyên ngẫu nhiên `j` phân bố đều trong đoạn `[0, i]`.
   - Hoán đổi giá trị giữa `nums[i]` và `nums[j]`.
3. **Bước 3:** Kết thúc vòng lặp, mảng `nums` đã được xáo trộn tại chỗ.

## 4. Phân tích độ phức tạp
- **Độ phức tạp thời gian:** $O(n)$ vì mỗi phần tử được xử lý đúng một lần và phép sinh số ngẫu nhiên + hoán đổi mất $O(1)$.
- **Độ phức tạp không gian:** $O(1)$ do thuật toán thực hiện xáo trộn trực tiếp trên mảng đầu vào (in-place).

## 5. Test Cases (Input & Output)
| STT | Mô tả | Input | Output mong đợi |
| --- | --- | --- | --- |
| 1 | Mảng tăng dần cơ bản | `[1, 2, 3, 4, 5, 6]` (seed `42`) | Một hoán vị hợp lệ cùng kích thước & phần tử |
| 2 | Mảng rỗng (trường hợp biên) | `[]` | `[]` (không thay đổi) |
| 3 | Mảng có 1 phần tử | `[99]` | `[99]` (không thay đổi) |
| 4 | Mảng có số âm và phần tử trùng | `[-5, 2, -5, 7, 2, 0]` | Hoán vị hợp lệ bảo toàn số lần xuất hiện từng giá trị |
| 5 | Kiểm tra phân phối đều (6000 lần) | `[1, 2, 3]` lặp `6000` lần | Đủ `6` hoán vị, mỗi hoán vị khoảng `~1000` lần (`(800, 1200)`) |

## 6. Hướng dẫn biên dịch và chạy
~~~bash
g++ -std=c++11 -O2 -Wall main.cpp -o main
./main
~~~
