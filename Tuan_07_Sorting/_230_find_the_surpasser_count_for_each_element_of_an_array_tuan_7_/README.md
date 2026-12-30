# Bài 230: Find the surpasser count for each element of an array (Đếm số phần tử vượt trội bên phải cho mỗi phần tử trong mảng)

- **Tuần:** Tuần 7 — Sorting
- **Thư mục:** `_230_find_the_surpasser_count_for_each_element_of_an_array_tuan_7_`
- **Ngôn ngữ:** C++ (chuẩn C++11)

## 1. Mô tả bài toán
Cho một mảng số nguyên `nums` gồm `n` phần tử. Một **surpasser** (phần tử vượt trội) của `nums[i]` là phần tử `nums[j]` nằm bên phải nó (`j > i`) sao cho `nums[j] > nums[i]`. Hãy tìm số lượng surpasser cho **từng phần tử** trong mảng.

- **Đầu vào (Input):** Mảng số nguyên `nums`.
- **Đầu ra (Output):** Mảng số nguyên cùng kích thước, trong đó phần tử tại chỉ số `i` là số lượng surpasser của `nums[i]`.

## 2. Ý tưởng & Cấu trúc dữ liệu
- **Tư duy giải thuật (Biến thể Merge Sort):**
  - Cách vét cạn dùng hai vòng lặp lồng nhau mất $O(n^2)$.
  - Ta sử dụng thuật toán **Merge Sort** tương tự bài toán đếm nghịch thế (Inversion Count), nhưng ngược chiều:
    - Lưu mỗi phần tử dưới dạng cặp `(giá_trị, chỉ_số_gốc)` để không mất vị trí ban đầu khi hoán đổi trong quá trình trộn.
    - Khi trộn hai nửa đã sắp xếp tăng dần `items[left..mid]` và `items[mid+1..right]`:
      - Nếu `items[i].first < items[j].first`: vì nửa phải đã được sắp xếp tăng dần, **tất cả** các phần tử từ `j` đến `right` đều lớn hơn hẳn `items[i].first` và nằm bên phải `items[i]` trong mảng gốc. Do đó ta cộng thêm `(right - j + 1)` vào `surpasserCount[items[i].second]`.
      - Nếu `items[j].first <= items[i].first`: đưa `items[j]` vào mảng tạm trước (trường hợp bằng nhau cũng đưa bên phải vào trước để bảo đảm phép đếm chỉ tính các phần tử **lớn hơn nghiêm ngặt** `>`).
- **Cấu trúc dữ liệu:** `std::vector<std::pair<int, int>>` lưu `(value, index)` và `std::vector<int>` lưu kết quả đếm.

## 3. Các bước thực hiện giải thuật
1. **Bước 1:** Nếu mảng có kích thước `n <= 1`, trả về mảng toàn `0` (hoặc rỗng nếu `n == 0`).
2. **Bước 2:** Tạo mảng `items` gồm các cặp `(nums[i], i)` và mảng `surpasserCount` gồm `n` phần tử khởi tạo bằng `0`.
3. **Bước 3:** Gọi đệ quy `mergeSortCount(items, 0, n - 1, surpasserCount)` chia đôi mảng đến khi đoạn chỉ còn 1 phần tử.
4. **Bước 4:** Ở bước trộn `mergeAndCount(items, left, mid, right, surpasserCount)`:
   - Duyệt `i` từ `left` và `j` từ `mid + 1`.
   - Nếu `items[i].first < items[j].first`: cộng `(right - j + 1)` vào `surpasserCount[items[i].second]`, chép `items[i]` vào mảng tạm `temp` và tăng `i`.
   - Ngược lại: chép `items[j]` vào `temp` và tăng `j`.
   - Chép phần còn dư của mỗi nửa vào `temp`, rồi ghi đè `temp` ngược lại vào `items[left..right]`.
5. **Bước 5:** Trả về `surpasserCount`.

## 4. Phân tích độ phức tạp
- **Độ phức tạp thời gian:** $O(n \log n)$ — Độ sâu cây chia để trị là $\log n$, mỗi tầng trộn tốn tổng thời gian tuyến tính $O(n)$.
- **Độ phức tạp không gian:** $O(n)$ — Cho mảng cặp `items`, mảng tạm `temp` khi trộn và mảng kết quả `surpasserCount`.

## 5. Test Cases (Input & Output)
| STT | Mô tả | Input | Output mong đợi |
| --- | --- | --- | --- |
| 1 | Mảng các số phân biệt | `[4, 6, 3, 9, 7, 10]` | `[4, 3, 3, 1, 1, 0]` |
| 2 | Mảng có phần tử trùng lặp | `[2, 2, 3, 2, 4]` | `[2, 2, 1, 1, 0]` |
| 3 | Mảng giảm dần và mảng rỗng | `[5, 4, 3, 2, 1]` và `[]` | `[0, 0, 0, 0, 0]` và `[]` |

## 6. Hướng dẫn biên dịch và chạy
~~~bash
g++ -std=c++11 -O2 -Wall main.cpp -o main
./main
~~~
