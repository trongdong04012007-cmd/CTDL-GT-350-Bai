# Bài #013: Find Longest Bitonic Subarray in an array (Tìm mảng con liên tiếp Bitonic dài nhất)

- **Tuần:** Tuần 1 — Array
- **Thư mục:** `_013_find_longest_bitonic_subarray_in_an_array_tuan_1_`
- **Ngôn ngữ:** C++ (chuẩn C++11)

## 1. Mô tả bài toán
Cho một mảng số nguyên `nums` gồm `n` phần tử. Một mảng con liên tiếp được gọi là **Bitonic** nếu nó **tăng chặt rồi sau đó giảm chặt** (các mảng con chỉ tăng chặt hoặc chỉ giảm chặt hoặc chỉ có 1 phần tử cũng là trường hợp đặc biệt của Bitonic). Hãy tìm mảng con liên tiếp Bitonic có độ dài lớn nhất.
- **Đầu vào (Input):** Mảng số nguyên `nums` kích thước `n`.
- **Đầu ra (Output):** Mảng con liên tiếp Bitonic dài nhất (nếu có nhiều mảng cùng độ dài lớn nhất, trả về mảng xuất hiện đầu tiên).

## 2. Ý tưởng & Cấu trúc dữ liệu
Một đoạn Bitonic tối đại luôn có dạng đi lên đỉnh (`nums[i] < nums[i+1]`) rồi đi xuống thung lũng (`nums[i] > nums[i+1]`).
- Đáng chú ý là điểm đáy kết thúc của đoạn giảm trước đó chính là điểm bắt đầu tự nhiên cho đoạn tăng tiếp theo (không cần quay lui lại các phần tử đã xét).
- Nếu gặp các phần tử bằng nhau (`nums[i] == nums[i+1]`), tính tăng/giảm chặt bị phá vỡ nên ta bỏ qua phần tử trùng lặp để bắt đầu đoạn mới.
- Do mỗi phần tử chỉ được con trỏ `i` đi qua tối đa 1 lần, không cần dùng thêm mảng phụ `I[]` và `D[]`.

## 3. Các bước thực hiện giải thuật
- **Bước 1:** Nếu `n == 0`, trả về mảng rỗng.
- **Bước 2:** Khởi tạo `maxLen = 1`, `bestStart = 0`, con trỏ duyệt `i = 0`.
- **Bước 3:** Lặp khi `i + 1 < n`:
  - Lưu `curStart = i`.
  - Tăng `i` liên tiếp chừng nào `nums[i] < nums[i + 1]` (pha tăng).
  - Tăng `i` liên tiếp chừng nào `nums[i] > nums[i + 1]` (pha giảm).
  - Tính `curLen = i - curStart + 1`. Nếu `curLen > maxLen`, cập nhật `maxLen = curLen` và `bestStart = curStart`.
  - Nếu gặp đoạn bằng nhau (`nums[i] == nums[i + 1]`), tăng `i` qua hết các phần tử bằng nhau đó.
- **Bước 4:** Trả về lát cắt `nums[bestStart ... bestStart + maxLen - 1]`.

## 4. Phân tích độ phức tạp
- **Độ phức tạp thời gian:** `O(n)` — Con trỏ `i` chỉ tiến về phía trước và đi qua mỗi phần tử đúng một lần.
- **Độ phức tạp không gian:** `O(1)` bộ nhớ phụ (không tính mảng con kết quả trả về).

## 5. Test Cases (Input & Output)
| STT | Mô tả | Input | Output mong đợi |
| --- | --- | --- | --- |
| 1 | Trường hợp kinh điển có nhiều đỉnh | `[3, 5, 8, 4, 5, 9, 10, 8, 5, 3, 4]` | `[4, 5, 9, 10, 8, 5, 3]` |
| 2 | Mảng tăng chặt toàn phần | `[1, 2, 3, 4, 5]` | `[1, 2, 3, 4, 5]` |
| 3 | Mảng giảm chặt toàn phần | `[9, 7, 5, 3, 1]` | `[9, 7, 5, 3, 1]` |
| 4 | Mảng có phần tử bằng nhau liên tiếp | `[1, 2, 2, 3, 1]` | `[2, 3, 1]` |
| 5 | Mảng 1 phần tử | `[10]` | `[10]` |
| 6 | Mảng rỗng | `[]` | `[]` |

## 6. Hướng dẫn biên dịch và chạy
~~~bash
g++ -std=c++11 -O2 -Wall main.cpp -o main
./main
~~~
