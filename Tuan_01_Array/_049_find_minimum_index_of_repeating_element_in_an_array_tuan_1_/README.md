# Bài 049: Find Minimum Index of Repeating Element in an Array (Tìm chỉ số nhỏ nhất của phần tử lặp lại trong mảng)

- **Tuần:** Tuần 1 — Array
- **Thư mục:** `_049_find_minimum_index_of_repeating_element_in_an_array_tuan_1_`
- **Ngôn ngữ:** C++ (chuẩn C++11)

## 1. Mô tả bài toán
Cho một mảng số nguyên `nums`. Hãy tìm chỉ số (0-based) nhỏ nhất của một phần tử xuất hiện nhiều hơn một lần trong mảng. Nếu mọi phần tử đều phân biệt, trả về `-1`.

- **Đầu vào (Input):** Mảng số nguyên `nums`.
- **Đầu ra (Output):** Chỉ số nhỏ nhất của phần tử lặp lại, hoặc `-1` nếu không có phần tử nào lặp lại.

## 2. Ý tưởng & Cấu trúc dữ liệu
Thay vì duyệt từ trái sang phải (dễ phải lưu chỉ số đầu tiên rồi tìm cực tiểu ở bước sau), ta duyệt **từ phải sang trái** kết hợp với tập hợp băm **`std::unordered_set<int>`**:
- Tập `seen` lưu các phần tử đã gặp ở phía bên phải vị trí đang xét.
- Khi đi từ `n - 1` về `0`, bất cứ khi nào `nums[i]` đã có trong `seen`, ta biết chắc `nums[i]` lặp lại và `i` nhỏ hơn tất cả các chỉ số đã xét trước đó. Do đó, giá trị cuối cùng được gán cho `minIndex` chính là chỉ số nhỏ nhất cần tìm.

## 3. Các bước thực hiện giải thuật
1. **Bước 1:** Khởi tạo `minIndex = -1` và tập hợp rỗng `seen`.
2. **Bước 2:** Duyệt chỉ số `i` từ `n - 1` lùi về `0`:
   - Nếu `nums[i]` đã tồn tại trong `seen`, cập nhật `minIndex = i`.
   - Ngược lại, thêm `nums[i]` vào `seen`.
3. **Bước 3:** Trả về `minIndex`.

## 4. Phân tích độ phức tạp
- **Độ phức tạp thời gian:** $O(n)$ trung bình vì chỉ duyệt mảng đúng 1 lượt và mỗi thao tác tra cứu/chèn trên `unordered_set` mất $O(1)$ trung bình.
- **Độ phức tạp không gian:** $O(n)$ trong trường hợp xấu nhất khi không có phần tử nào trùng lặp và mọi phần tử đều được lưu vào `seen`.

## 5. Test Cases (Input & Output)
| STT | Mô tả | Input | Output mong đợi |
| --- | --- | --- | --- |
| 1 | Nhiều phần tử lặp lại | `[5, 6, 3, 4, 3, 6, 4]` | `1` |
| 2 | Không có phần tử lặp lại | `[1, 2, 3, 4, 5, 6]` | `-1` |
| 3 | Số âm lặp lại tại chỉ số 0 | `[-2, 0, -2, 0]` | `0` |
| 4 | Mảng rỗng / 1 phần tử | `[]` / `[42]` | `-1` |

## 6. Hướng dẫn biên dịch và chạy
~~~bash
g++ -std=c++11 -O2 -Wall main.cpp -o main
./main
~~~
