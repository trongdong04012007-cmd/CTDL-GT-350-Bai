# Bài 227: Find a Triplet having Maximum Product in an Array (Tìm bộ ba có tích lớn nhất trong mảng)

- **Tuần:** Tuần 7 — Sorting
- **Thư mục:** `_227_find_a_triplet_having_maximum_product_in_an_array_tuan_7_`
- **Ngôn ngữ:** C++ (chuẩn C++11)

## 1. Mô tả bài toán
Cho một mảng số nguyên `nums` gồm `n` phần tử (có thể chứa số âm, số dương và số `0`). Hãy tìm một bộ ba phần tử tại 3 vị trí phân biệt sao cho tích của chúng là lớn nhất có thể.

- **Đầu vào (Input):** Mảng số nguyên `nums`.
- **Đầu ra (Output):** Giá trị tích lớn nhất cùng bộ ba phần tử tạo nên tích đó (trả về `false` nếu `n < 3`).

## 2. Ý tưởng & Cấu trúc dữ liệu
- **Tư duy giải thuật:**
  - Nếu sắp xếp mảng tăng dần `a[0] <= a[1] <= ... <= a[n - 1]`, tích lớn nhất của 3 phần tử chỉ có thể rơi vào một trong hai trường hợp:
    1. Tích của **3 số lớn nhất**: `a[n - 1] * a[n - 2] * a[n - 3]` (ví dụ khi các số lớn đều dương hoặc toàn bộ mảng là số âm).
    2. Tích của **2 số nhỏ nhất (âm sâu nhất) và số lớn nhất**: `a[0] * a[1] * a[n - 1]` (vì tích 2 số âm cho ra số dương lớn).
  - Thay vì tốn $O(n \log n)$ để sắp xếp toàn mảng, ta tối ưu xuống **$O(n)$ bằng một lần duyệt** duy nhất để cập nhật đồng thời 3 giá trị lớn nhất (`max1 >= max2 >= max3`) và 2 giá trị nhỏ nhất (`min1 <= min2`).
  - Dùng `long long` khi nhân để tránh tràn số nguyên 32-bit.
- **Cấu trúc dữ liệu:** Chỉ sử dụng các biến đơn (`long long`) và `std::vector<int>` lưu kết quả.

## 3. Các bước thực hiện giải thuật
1. **Bước 1:** Kiểm tra nếu `nums.size() < 3` thì trả về `false`.
2. **Bước 2:** Khởi tạo `max1 = max2 = max3 = LLONG_MIN` và `min1 = min2 = LLONG_MAX`.
3. **Bước 3:** Duyệt từng phần tử `x` trong `nums`:
   - Cập nhật bộ ba lớn nhất `(max1, max2, max3)` nếu `x` lớn hơn từng ngưỡng tương ứng.
   - Cập nhật cặp nhỏ nhất `(min1, min2)` nếu `x` nhỏ hơn từng ngưỡng tương ứng.
4. **Bước 4:** Tính `prodTop3 = max1 * max2 * max3` và `prodTwoNegMax = min1 * min2 * max1`.
5. **Bước 5:** So sánh hai tích, chọn giá trị lớn hơn làm `maxProduct` và lưu 3 phần tử tương ứng vào `triplet`, trả về `true`.

## 4. Phân tích độ phức tạp
- **Độ phức tạp thời gian:** $O(n)$ — Chỉ duyệt mảng đúng một lần (tối ưu hơn cách sắp xếp $O(n \log n)$).
- **Độ phức tạp không gian:** $O(1)$ — Chỉ dùng một số lượng biến cố định.

## 5. Test Cases (Input & Output)
| STT | Mô tả | Input | Output mong đợi |
| --- | --- | --- | --- |
| 1 | Có hai số âm nhỏ tạo tích dương lớn nhất | `[-4, 1, -8, 9, 6]` | `288` (bộ ba `-8, -4, 9`) |
| 2 | Mảng toàn số âm | `[-10, -3, -5, -6, -20]` | `-90` (bộ ba `-3, -5, -6`) |
| 3 | Trường hợp biên (đúng 3 phần tử và nhỏ hơn 3 phần tử) | `[1, 7, 2]` và `[10, 20]` | `14` và `false` |

## 6. Hướng dẫn biên dịch và chạy
~~~bash
g++ -std=c++11 -O2 -Wall main.cpp -o main
./main
~~~
