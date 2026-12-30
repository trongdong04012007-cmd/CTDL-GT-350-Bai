# Bài 235: Custom Sort | Sort elements by their frequency and Index (Sắp xếp phần tử theo tần suất và chỉ số)

- **Tuần:** Tuần 7 — Sorting
- **Thư mục:** `_235_custom_sort_sort_elements_by_their_frequency_and_index_tuan_7_`
- **Ngôn ngữ:** C++ (chuẩn C++11)

## 1. Mô tả bài toán
Cho một mảng số nguyên `arr`. Hãy sắp xếp các phần tử của mảng theo **tần suất xuất hiện giảm dần**. Nếu hai phần tử có cùng tần suất xuất hiện, phần tử nào **xuất hiện trước trong mảng ban đầu** (chỉ số đầu tiên nhỏ hơn) phải đứng trước.

**Input:** Mảng số nguyên `arr`.  
**Output:** Mảng mới sau khi đã sắp xếp theo tần suất giảm dần và giữ thứ tự xuất hiện khi đồng tần suất.

## 2. Ý tưởng & Cấu trúc dữ liệu
- **Cấu trúc dữ liệu:**
  - `std::unordered_map<int, std::pair<int, int>>` để thống kê với mỗi giá trị: `(tần suất, chỉ số xuất hiện đầu tiên)`.
  - `std::vector<ElementInfo>` để gom các phần tử phân biệt kèm thông tin `(value, freq, firstIndex)` phục vụ sắp xếp.
- **Ý tưởng:**
  - Một lần duyệt mảng để ghi nhận tần suất và chỉ số xuất hiện đầu tiên của từng giá trị phân biệt.
  - Sắp xếp danh sách các giá trị phân biệt theo bộ tiêu chí: `a.freq > b.freq`, nếu bằng nhau thì `a.firstIndex < b.firstIndex`.
  - Lặp qua danh sách đã sắp xếp, ghi `value` vào mảng kết quả đúng `freq` lần.

## 3. Các bước thực hiện giải thuật
1. **Bước 1:** Nếu mảng `arr` rỗng, trả về mảng rỗng.
2. **Bước 2:** Duyệt `arr` từ `i = 0` đến `n - 1`. Nếu `arr[i]` chưa có trong bảng băm `stats`, lưu `{1, i}`; ngược lại tăng tần suất lên `1`.
3. **Bước 3:** Chuyển toàn bộ các mục từ `stats` vào mảng `items` gồm `{value, freq, firstIndex}`.
4. **Bước 4:** Gọi `std::sort` trên `items` với hàm so sánh ưu tiên `freq` lớn hơn, hòa thì `firstIndex` nhỏ hơn.
5. **Bước 5:** Khởi tạo mảng `result`, duyệt từng phần tử trong `items` và thêm `value` vào `result` lặp lại `freq` lần rồi trả về `result`.

## 4. Phân tích độ phức tạp
- **Độ phức tạp thời gian:** $O(n + k \log k)$ trung bình, trong đó $n$ là số phần tử của mảng và $k$ là số giá trị phân biệt ($k \le n$). Việc thống kê mất $O(n)$ trung bình, sắp xếp $k$ phần tử phân biệt mất $O(k \log k)$, tái tạo mảng mất $O(n)$.
- **Độ phức tạp không gian:** $O(k)$ cho bảng băm và mảng `items` (cộng $O(n)$ cho mảng kết quả).

## 5. Test Cases (Input & Output)
| STT | Mô tả | Input | Output mong đợi |
| --- | --- | --- | --- |
| 1 | Nhiều phần tử đồng tần suất | `[3, 3, 1, 1, 1, 8, 3, 6, 8, 7, 8]` | `[3, 3, 3, 1, 1, 1, 8, 8, 8, 6, 7]` |
| 2 | Mảng rỗng | `[]` | `[]` |
| 3 | Mảng 1 phần tử | `[5]` | `[5]` |
| 4 | Mảng có số âm và giá trị duy nhất | `[-2, 4, -2, 0, 4, 4, -5]` | `[4, 4, 4, -2, -2, 0, -5]` |

## 6. Hướng dẫn biên dịch và chạy
~~~bash
g++ -std=c++11 -O2 -Wall main.cpp -o main
./main
~~~
