# Bài 228: Find Minimum Product among all Combinations of Triplets in an Array (Tìm tích nhỏ nhất trong mọi bộ ba phần tử của mảng)

- **Tuần:** Tuần 7 — Sorting
- **Thư mục:** `_228_find_minimum_product_among_all_combinations_of_triplets_tuan_7_`
- **Ngôn ngữ:** C++ (chuẩn C++11)

## 1. Mô tả bài toán
Cho một mảng số nguyên `nums` gồm `n` phần tử (có thể âm, dương hoặc bằng `0`). Hãy tìm giá trị **tích nhỏ nhất** trong tất cả các bộ ba phần tử $(nums[i], nums[j], nums[k])$ với $i < j < k$.

- **Đầu vào (Input):** Mảng số nguyên `nums`.
- **Đầu ra (Output):** Giá trị tích nhỏ nhất cùng bộ ba phần tử tạo nên tích đó (trả về `false` nếu `n < 3`).

## 2. Ý tưởng & Cấu trúc dữ liệu
- **Tư duy giải thuật:**
  - Khi sắp xếp mảng tăng dần `a[0] <= a[1] <= ... <= a[n - 1]`, tích nhỏ nhất của 3 phần tử bất kỳ luôn rơi vào một trong hai khả năng:
    1. Tích của **3 số nhỏ nhất**: `a[0] * a[1] * a[2]` (ví dụ khi tất cả các số đều không âm, hoặc khi có ít nhất 3 số âm để tích 3 số âm thành số âm sâu nhất).
    2. Tích của **số nhỏ nhất (âm sâu nhất) và 2 số lớn nhất**: `a[0] * a[n - 2] * a[n - 1]` (tạo thành `(-) * (+) * (+) = (-)` rất nhỏ).
  - Để tối ưu thời gian xuống **$O(n)$** và không làm biến đổi mảng gốc, ta chỉ cần duyệt một lần để theo dõi đồng thời 3 giá trị nhỏ nhất (`min1 <= min2 <= min3`) và 2 giá trị lớn nhất (`max1 >= max2`).
  - Dùng `long long` khi nhân để tránh tràn số.
- **Cấu trúc dữ liệu:** Các biến nguyên `long long` và `std::vector<int>` lưu bộ ba kết quả.

## 3. Các bước thực hiện giải thuật
1. **Bước 1:** Nếu `nums.size() < 3`, trả về `false`.
2. **Bước 2:** Khởi tạo `min1 = min2 = min3 = LLONG_MAX` và `max1 = max2 = LLONG_MIN`.
3. **Bước 3:** Duyệt qua từng phần tử `x` trong `nums`:
   - Cập nhật 3 giá trị nhỏ nhất `(min1, min2, min3)`.
   - Cập nhật 2 giá trị lớn nhất `(max1, max2)`.
4. **Bước 4:** Tính hai ứng viên:
   - `prodBottom3 = min1 * min2 * min3`
   - `prodMinTwoMax = min1 * max1 * max2`
5. **Bước 5:** Chọn giá trị nhỏ hơn giữa hai ứng viên làm `minProduct`, ghi 3 phần tử tương ứng vào `triplet` và trả về `true`.

## 4. Phân tích độ phức tạp
- **Độ phức tạp thời gian:** $O(n)$ — Duyệt mảng một lần duy nhất (nhanh hơn cách sắp xếp $O(n \log n)$).
- **Độ phức tạp không gian:** $O(1)$ — Chỉ sử dụng hằng số biến lưu trữ phụ.

## 5. Test Cases (Input & Output)
| STT | Mô tả | Input | Output mong đợi |
| --- | --- | --- | --- |
| 1 | Một số âm kết hợp hai số dương lớn nhất | `[4, -1, 3, 5, 9]` | `-45` (bộ ba `-1, 5, 9`) |
| 2 | Mảng toàn số âm | `[-4, -2, -1, -5]` | `-40` (bộ ba `-5, -4, -2`) |
| 3 | Mảng toàn số dương và mảng ít hơn 3 phần tử | `[1, 2, 3, 4]` và `[-5, 2]` | `6` và `false` |

## 6. Hướng dẫn biên dịch và chạy
~~~bash
g++ -std=c++11 -O2 -Wall main.cpp -o main
./main
~~~
