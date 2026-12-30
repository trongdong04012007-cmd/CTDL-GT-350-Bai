# Bài 044: Find maximum absolute difference between sum of two non-overlapping sub-arrays (Tìm hiệu tuyệt đối lớn nhất giữa tổng của hai mảng con không giao nhau)

- **Tuần:** Tuần 1 — Array
- **Thư mục:** `_044_find_maximum_absolute_difference_between_sum_of_two_non_tuan_1_`
- **Ngôn ngữ:** C++ (chuẩn C++11)

## 1. Mô tả bài toán
Cho một mảng số nguyên `nums` gồm $n$ phần tử. Hãy tìm hai mảng con liên tiếp (khác rỗng) không giao nhau $A$ và $B$ trong `nums` sao cho giá trị tuyệt đối hiệu tổng của chúng $|\text{sum}(A) - \text{sum}(B)|$ đạt giá trị lớn nhất.

- **Input:** Mảng số nguyên `nums`.
- **Output:** Giá trị nguyên lớn nhất của $|\text{sum}(A) - \text{sum}(B)|$ (trả về `0` nếu $n < 2$).

## 2. Ý tưởng & Cấu trúc dữ liệu
Hai mảng con liên tiếp không giao nhau bất kỳ luôn có thể tách rời bởi một chỉ số chia `i` ($0 \le i < n - 1$): một mảng con nằm hoàn toàn trong đoạn `[0..i]` và mảng con còn lại nằm hoàn toàn trong đoạn `[i+1..n-1]`.
Tại mỗi điểm chia `i`, hiệu $|\text{sum}(A) - \text{sum}(B)|$ đạt cực đại khi một bên chọn tổng lớn nhất và bên kia chọn tổng nhỏ nhất. Vì vậy, ta áp dụng **Thuật toán Kadane** theo cả hai chiều (trái sang phải và phải sang trái) để tính trước 4 mảng tiền xử lý:
- `leftMax[i]`: tổng mảng con lớn nhất nằm trong `[0..i]`.
- `leftMin[i]`: tổng mảng con nhỏ nhất nằm trong `[0..i]`.
- `rightMax[i]`: tổng mảng con lớn nhất nằm trong `[i..n-1]`.
- `rightMin[i]`: tổng mảng con nhỏ nhất nằm trong `[i..n-1]`.

**Cấu trúc dữ liệu:** 4 mảng `std::vector<long long>` lưu các cực trị tiền tố và hậu tố theo Kadane.

## 3. Các bước thực hiện giải thuật
1. **Bước 1:** Nếu $n < 2$, trả về `0`.
2. **Bước 2:** Duyệt từ trái sang phải (`i = 0` đến `n - 1`) bằng thuật toán Kadane để tính `leftMax[i]` và `leftMin[i]`.
3. **Bước 3:** Duyệt từ phải sang trái (`i = n - 1` về `0`) bằng thuật toán Kadane để tính `rightMax[i]` và `rightMin[i]`.
4. **Bước 4:** Duyệt mọi điểm chia `i` từ `0` đến `n - 2`:
   - Tính `diff1 = abs(leftMax[i] - rightMin[i + 1])`.
   - Tính `diff2 = abs(rightMax[i + 1] - leftMin[i])`.
   - Cập nhật `maxAbsDiff = max(maxAbsDiff, max(diff1, diff2))`.
5. **Bước 5:** Trả về `maxAbsDiff`.

## 4. Phân tích độ phức tạp
- **Độ phức tạp thời gian:** $O(n)$ với $n$ là số phần tử của mảng (3 lượt duyệt tuyến tính độc lập).
- **Độ phức tạp không gian:** $O(n)$ để lưu trữ 4 mảng `leftMax`, `leftMin`, `rightMax`, `rightMin`.

## 5. Test Cases (Input & Output)
| STT | Mô tả | Input | Output mong đợi |
| --- | --- | --- | --- |
| 1 | Mảng hỗn hợp số âm và dương | `[-3, -2, 6, -3, 5, -9, 3, 4, -1, -8, 2]` | `19` |
| 2 | Mảng 2 phần tử dương | `[10, 2]` | `8` |
| 3 | Mảng toàn số âm | `[-1, -2, -3, -4]` | `8` |
| 4 | Trường hợp biên mảng 1 phần tử | `[5]` | `0` |

## 6. Hướng dẫn biên dịch và chạy
~~~bash
g++ -std=c++11 -O2 -Wall main.cpp -o main
./main
~~~
