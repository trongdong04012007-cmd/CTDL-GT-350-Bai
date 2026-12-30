# Bài 236: Custom Sort | Sort elements of the array by order of elements defined by the second array (Sắp xếp mảng theo thứ tự của mảng thứ hai)

- **Tuần:** Tuần 7 — Sorting
- **Thư mục:** `_236_custom_sort_sort_elements_of_the_array_by_order_of_elem_tuan_7_`
- **Ngôn ngữ:** C++ (chuẩn C++11)

## 1. Mô tả bài toán
Cho hai mảng số nguyên `first` và `second`. Hãy sắp xếp các phần tử của mảng `first` sao cho:
- Các phần tử có mặt trong `second` phải xuất hiện theo đúng thứ tự tương đối mà chúng xuất hiện trong `second` (nếu một phần tử xuất hiện nhiều lần trong `first` thì xếp liền nhau).
- Các phần tử thuộc `first` nhưng không có trong `second` được xếp ở phần cuối theo thứ tự tăng dần.

**Input:** Hai mảng số nguyên `first` và `second`.  
**Output:** Mảng kết quả chứa các phần tử của `first` đã được sắp xếp theo quy tắc trên.

## 2. Ý tưởng & Cấu trúc dữ liệu
- **Cấu trúc dữ liệu:** `std::map<int, int>` lưu `(giá trị, tần suất xuất hiện)` trong mảng `first`.
- **Ý tưởng:**
  - `std::map` tự động duy trì các khóa theo thứ tự tăng dần.
  - Sau khi đếm tần suất các phần tử của `first` vào `freq`, ta duyệt từng phần tử của `second`: nếu phần tử đó có trong `freq`, ta ghi nó ra kết quả đúng bằng số lần xuất hiện rồi xóa khỏi `freq` (đảm bảo không bị xử lý lại nếu `second` chứa phần tử trùng).
  - Cuối cùng, toàn bộ các phần tử còn sót lại trong `freq` chính là các phần tử không thuộc `second`, và chúng đã được sắp xếp sẵn tăng dần trong `std::map` nên chỉ cần duyệt ghi ra kết quả.

## 3. Các bước thực hiện giải thuật
1. **Bước 1:** Nếu `first` rỗng, trả về mảng rỗng.
2. **Bước 2:** Duyệt mảng `first`, đếm số lần xuất hiện của từng phần tử vào `std::map<int, int> freq`.
3. **Bước 3:** Duyệt từng phần tử `x` trong `second`: nếu `x` tồn tại trong `freq`, thêm `x` vào `result` đúng `freq[x]` lần, sau đó xóa `x` khỏi `freq`.
4. **Bước 4:** Duyệt các cặp `(key, count)` còn lại trong `freq` (theo thứ tự khóa tăng dần của `std::map`) và thêm `key` vào `result` đúng `count` lần.
5. **Bước 5:** Trả về `result`.

## 4. Phân tích độ phức tạp
- **Độ phức tạp thời gian:** $O(n \log k + m \log k)$, với $n$ là kích thước mảng `first`, $m$ là kích thước mảng `second`, và $k$ là số phần tử phân biệt trong `first` ($k \le n$).
- **Độ phức tạp không gian:** $O(k)$ cho bảng tần suất `std::map` (cộng $O(n)$ cho mảng kết quả).

## 5. Test Cases (Input & Output)
| STT | Mô tả | Input | Output mong đợi |
| --- | --- | --- | --- |
| 1 | Trường hợp chuẩn | `first = [5, 8, 9, 3, 5, 7, 1, 3, 4, 9, 3, 5, 1, 8, 4]`, `second = [3, 5, 7, 2]` | `[3, 3, 3, 5, 5, 5, 7, 1, 1, 4, 4, 8, 8, 9, 9]` |
| 2 | Mảng `first` rỗng | `first = []`, `second = [1, 2]` | `[]` |
| 3 | Mảng `second` rỗng (xếp tăng dần) | `first = [4, -1, 3, -1, 2]`, `second = []` | `[-1, -1, 2, 3, 4]` |
| 4 | Có số âm và phần tử trùng trong `second` | `first = [-3, 10, 0, -3, 5, 10]`, `second = [10, -3, 10]` | `[10, 10, -3, -3, 0, 5]` |

## 6. Hướng dẫn biên dịch và chạy
~~~bash
g++ -std=c++11 -O2 -Wall main.cpp -o main
./main
~~~
