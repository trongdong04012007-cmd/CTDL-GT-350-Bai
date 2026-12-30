# Bài 006: Find maximum length sub-array having equal number of 0’s and 1’s (Tìm mảng con dài nhất có số lượng phần tử 0 và 1 bằng nhau)

- **Tuần:** Tuần 1 — Array
- **Thư mục:** `_006_find_maximum_length_sub_array_having_equal_number_of_0s_tuan_1_`
- **Ngôn ngữ:** C++ (chuẩn C++11)

## 1. Mô tả bài toán
Cho một mảng nhị phân `nums` chỉ gồm các phần tử `0` và `1`. Hãy tìm mảng con liên tiếp dài nhất sao cho số lượng chữ số `0` và chữ số `1` trong mảng con đó bằng nhau.

- **Input:** Mảng nhị phân `nums` gồm $n$ phần tử thuộc `{0, 1}`.
- **Output:** Cặp chỉ số `[start, end]` và độ dài của mảng con dài nhất thỏa mãn; trả về `[-1, -1]` (độ dài `0`) nếu không có mảng con nào hợp lệ.

## 2. Ý tưởng & Cấu trúc dữ liệu
Ta chuyển đổi bài toán về dạng tìm mảng con dài nhất có tổng bằng `0`:
- Nếu coi mỗi số `0` có giá trị `-1` và mỗi số `1` có giá trị `+1`, thì một mảng con có số lượng `0` và `1` bằng nhau khi và chỉ khi tổng các phần tử quy đổi của nó bằng `0`.
- Dùng biến `running_sum` để tính tổng tiền tố quy đổi và `std::unordered_map<int, int>` (`first_seen`) để lưu **chỉ số xuất hiện đầu tiên** của từng giá trị `running_sum`.
- Khi `running_sum` lặp lại tại chỉ số `i` (đã từng thấy tại `j`), đoạn `[j + 1, i]` có tổng bằng `0`, tức có số `0` và `1` bằng nhau với độ dài `i - j`.

## 3. Các bước thực hiện giải thuật
1. **Bước 1:** Khởi tạo bảng băm `first_seen` với `first_seen[0] = -1`, `running_sum = 0`, `max_len = 0`, `best_start = -1`, `best_end = -1`.
2. **Bước 2:** Duyệt `i` từ `0` đến `n - 1`:
   - Nếu `nums[i] == 0` thì cộng `-1` vào `running_sum`, ngược lại cộng `+1`.
   - Kiểm tra `running_sum` có trong `first_seen` chưa:
     - Nếu có tại vị trí `j`: tính `len = i - j`. Nếu `len > max_len`, cập nhật `max_len = len`, `best_start = j + 1`, `best_end = i`.
     - Nếu chưa có: lưu `first_seen[running_sum] = i`.
3. **Bước 3:** Trả về cặp chỉ số `{best_start, best_end}`.

## 4. Phân tích độ phức tạp
- **Độ phức tạp thời gian:** $O(n)$ trung bình, duyệt mảng đúng một lượt với các thao tác tra cứu bảng băm $O(1)$ trung bình.
- **Độ phức tạp không gian:** $O(n)$ cho bảng băm lưu các giá trị tổng tiền tố khác nhau.

## 5. Test Cases (Input & Output)
| STT | Mô tả | Input | Output mong đợi |
| --- | --- | --- | --- |
| 1 | Mảng nhị phân tổng quát | `[0, 0, 1, 0, 1, 0, 0]` | `range = [1, 4], length = 4` (`[0, 1, 0, 1]`) |
| 2 | Mảng rỗng (trường hợp biên) | `[]` | `range = [-1, -1], length = 0` |
| 3 | Mảng chỉ có toàn số 1 | `[1, 1, 1, 1]` | `range = [-1, -1], length = 0` |
| 4 | Toàn bộ mảng cân bằng | `[0, 1, 0, 1, 1, 0]` | `range = [0, 5], length = 6` |

## 6. Hướng dẫn biên dịch và chạy
~~~bash
g++ -std=c++11 -O2 -Wall main.cpp -o main
./main
~~~
