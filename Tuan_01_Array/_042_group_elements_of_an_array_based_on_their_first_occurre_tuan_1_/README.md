# Bài 042: Group elements of an array based on their first occurrence (Nhóm các phần tử của mảng dựa trên lần xuất hiện đầu tiên)

- **Tuần:** Tuần 1 — Array
- **Thư mục:** `_042_group_elements_of_an_array_based_on_their_first_occurre_tuan_1_`
- **Ngôn ngữ:** C++ (chuẩn C++11)

## 1. Mô tả bài toán
Cho một mảng số nguyên chưa được sắp xếp và có chứa nhiều phần tử trùng lặp. Hãy sắp xếp lại mảng sao cho các phần tử có giá trị giống nhau đứng liền kề nhau, đồng thời giữ nguyên thứ tự tương đối dựa trên lần xuất hiện đầu tiên của mỗi giá trị trong mảng ban đầu.

- **Input:** Mảng số nguyên `nums`.
- **Output:** Mảng mới đã được nhóm các phần tử giống nhau theo thứ tự xuất hiện đầu tiên.

## 2. Ý tưởng & Cấu trúc dữ liệu
Để giữ nguyên thứ tự xuất hiện đầu tiên mà không cần sắp xếp làm mất thứ tự gốc, ta sử dụng bảng băm (`std::unordered_map<int, int>`):
- Lần duyệt thứ nhất: đếm tổng số lần xuất hiện (tần suất) của từng giá trị trong mảng.
- Lần duyệt thứ hai: duyệt lại mảng gốc từ trái sang phải. Khi gặp một giá trị lần đầu tiên (tần suất hiện tại $> 0$), ta đẩy giá trị đó vào mảng kết quả đúng bằng số lần xuất hiện của nó, sau đó đặt tần suất về `0` để không xử lý lặp lại ở các lần gặp sau.
- **Cấu trúc dữ liệu:** `std::unordered_map<int, int>` lưu cặp `(giá_trị, tần_suất)` và `std::vector<int>` lưu kết quả.

## 3. Các bước thực hiện giải thuật
1. **Bước 1:** Khởi tạo bảng băm `freq` kiểu `std::unordered_map<int, int>`.
2. **Bước 2:** Duyệt qua từng phần tử `x` trong `nums` và tăng `freq[x]` lên `1`.
3. **Bước 3:** Khởi tạo mảng kết quả `result` rỗng (cấp phát trước kích thước `nums.size()`).
4. **Bước 4:** Duyệt lại mảng `nums` từ đầu đến cuối:
   - Tra cứu `nums[i]` trong `freq`.
   - Nếu tìm thấy và `freq[nums[i]] > 0`: chèn `nums[i]` vào `result` đúng `freq[nums[i]]` lần, rồi gán `freq[nums[i]] = 0`.
5. **Bước 5:** Trả về mảng `result`.

## 4. Phân tích độ phức tạp
- **Độ phức tạp thời gian:** $O(n)$ trung bình, với $n$ là số phần tử của mảng. Mỗi phần tử được duyệt tối đa 2 lần và chèn vào `result` đúng 1 lần; thao tác tra cứu/cập nhật trên `unordered_map` tốn $O(1)$ trung bình.
- **Độ phức tạp không gian:** $O(n)$ để lưu trữ bảng băm `freq` (tối đa $n$ khóa phân biệt) và mảng kết quả `result`.

## 5. Test Cases (Input & Output)
| STT | Mô tả | Input | Output mong đợi |
| --- | --- | --- | --- |
| 1 | Mảng cơ bản có nhiều phần tử lặp | `[5, 4, 5, 5, 3, 1, 2, 2, 4]` | `[5, 5, 5, 4, 4, 3, 1, 2, 2]` |
| 2 | Trường hợp biên mảng rỗng | `[]` | `[]` |
| 3 | Trường hợp biên mảng 1 phần tử | `[7]` | `[7]` |
| 4 | Mảng có số âm và số 0 | `[1, -1, 0, -1, 1, 0, 2]` | `[1, 1, -1, -1, 0, 0, 2]` |

## 6. Hướng dẫn biên dịch và chạy
~~~bash
g++ -std=c++11 -O2 -Wall main.cpp -o main
./main
~~~
