# Bài 223: Find the smallest window in array sorting which will make the entire array sorted (Tìm đoạn con nhỏ nhất cần sắp xếp để cả mảng được sắp xếp)

- **Tuần:** Tuần 7 — Sorting
- **Thư mục:** `_223_find_the_smallest_window_in_array_sorting_which_will_ma_tuan_7_`
- **Ngôn ngữ:** C++ (chuẩn C++11)

## 1. Mô tả bài toán
Cho một mảng số nguyên `nums`. Hãy tìm đoạn con liên tiếp ngắn nhất có chỉ số `[left, right]` (chỉ số từ `0`) sao cho chỉ cần sắp xếp tăng dần các phần tử nằm trong đoạn `[left, right]` thì toàn bộ mảng `nums` sẽ được sắp xếp tăng dần. Nếu mảng đã được sắp xếp sẵn, trả về `[-1, -1]`.

**Đầu vào (Input):** Mảng số nguyên `nums`.  
**Đầu ra (Output):** Cặp chỉ số `[left, right]` của đoạn con nhỏ nhất cần sắp xếp (hoặc `[-1, -1]` nếu không cần sắp xếp).

## 2. Ý tưởng & Cấu trúc dữ liệu
Thay vì sao chép và sắp xếp lại toàn bộ mảng tốn $O(n \log n)$ bộ nhớ $O(n)$, ta tìm trực tiếp hai biên `left` và `right` trong **hai lượt duyệt tuyến tính $O(n)$** với bộ nhớ $O(1)$:
- Trong một mảng tăng dần chuẩn, mọi phần tử phải lớn hơn hoặc bằng giá trị lớn nhất đứng trước nó (`maxSoFar`), và nhỏ hơn hoặc bằng giá trị nhỏ nhất đứng sau nó (`minSoFar`).
- **Biên phải (`rightIndex`):** Duyệt từ trái sang phải, vị trí cuối cùng mà `nums[i] < maxSoFar` chính là biên phải cần mở rộng tới.
- **Biên trái (`leftIndex`):** Duyệt từ phải sang trái, vị trí cuối cùng (tức nhỏ nhất về chỉ số) mà `nums[i] > minSoFar` chính là biên trái cần mở rộng tới.

## 3. Các bước thực hiện giải thuật
1. **Bước 1:** Nếu kích thước mảng `n <= 1`, mảng chắc chắn đã sắp xếp, trả về `[-1, -1]`.
2. **Bước 2 (Tìm `rightIndex`):** Khởi tạo `rightIndex = -1`, `maxSoFar = INT_MIN`. Duyệt `i` từ `0` đến `n - 1`:
   - Nếu `nums[i] < maxSoFar`, cập nhật `rightIndex = i`.
   - Ngược lại, cập nhật `maxSoFar = nums[i]`.
3. **Bước 3:** Nếu sau lượt 1 `rightIndex == -1` thì mảng đã tăng dần sẵn, trả về `[-1, -1]`.
4. **Bước 4 (Tìm `leftIndex`):** Khởi tạo `leftIndex = -1`, `minSoFar = INT_MAX`. Duyệt `i` từ `n - 1` về `0`:
   - Nếu `nums[i] > minSoFar`, cập nhật `leftIndex = i`.
   - Ngược lại, cập nhật `minSoFar = nums[i]`.
5. **Bước 5:** Trả về cặp `[leftIndex, rightIndex]`.

## 4. Phân tích độ phức tạp
- **Độ phức tạp thời gian:** $O(n)$, chỉ thực hiện hai vòng lặp tuyến tính độc lập trên mảng.
- **Độ phức tạp không gian:** $O(1)$, không dùng mảng phụ hay bản sao để sắp xếp.

## 5. Test Cases (Input & Output)
| STT | Mô tả | Input | Output mong đợi |
| --- | --- | --- | --- |
| 1 | Đoạn chưa sắp xếp nằm ở giữa mảng | `[1, 2, 3, 7, 5, 6, 4, 8]` | `[3, 6]` |
| 2 | Mảng đã sắp xếp sẵn có trùng lặp | `[1, 2, 2, 4, 5]` | `[-1, -1]` |
| 3 | Mảng có giá trị trùng lặp ở biên đoạn | `[1, 3, 2, 2, 2]` | `[1, 4]` |
| 4 | Mảng giảm dần hoàn toàn | `[5, 4, 3, 2, 1]` | `[0, 4]` |
| 5 | Trường hợp biên 1 phần tử / rỗng | `[10]` / `[]` | `[-1, -1]` / `[-1, -1]` |

## 6. Hướng dẫn biên dịch và chạy
~~~bash
g++ -std=c++11 -O2 -Wall main.cpp -o main
./main
~~~
