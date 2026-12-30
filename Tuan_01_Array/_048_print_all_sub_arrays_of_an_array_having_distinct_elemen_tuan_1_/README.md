# Bài 048: Print all sub-arrays of an array having distinct elements (In tất cả các mảng con có các phần tử phân biệt)

- **Tuần:** Tuần 1 — Array
- **Thư mục:** `_048_print_all_sub_arrays_of_an_array_having_distinct_elemen_tuan_1_`
- **Ngôn ngữ:** C++ (chuẩn C++11)

## 1. Mô tả bài toán
Cho một mảng số nguyên `nums` gồm `n` phần tử. Hãy tìm và in ra tất cả các mảng con liên tiếp **cực đại** (không thể mở rộng thêm về hai phía mà vẫn giữ tính phân biệt) chỉ chứa các phần tử đôi một khác nhau.

- **Đầu vào (Input):** Mảng số nguyên `nums`.
- **Đầu ra (Output):** Danh sách các mảng con liên tiếp cực đại mà mọi phần tử bên trong đều phân biệt.

## 2. Ý tưởng & Cấu trúc dữ liệu
Nếu mọi phần tử trong đoạn `[left, right]` đều phân biệt thì mọi đoạn con nằm bên trong nó đương nhiên cũng phân biệt. Do đó, bài toán quy về việc tìm các cửa sổ cực đại `[left, right - 1]` bằng kỹ thuật **Hai con trỏ / Cửa sổ trượt (Two Pointers / Sliding Window)** kết hợp **Bảng băm (`std::unordered_map<int, bool>`)**:
- Dùng bảng băm `visited` để theo dõi các giá trị đang nằm trong cửa sổ hiện tại.
- Mở rộng biên phải `right` chừng nào chưa gặp phần tử trùng lặp.
- Khi gặp phần tử trùng lặp (hoặc chạm cuối mảng), lưu lại mảng con `[left, right - 1]`, sau đó dịch chuyển biên trái `left` và bỏ đánh dấu cho tới khi phần tử trùng ở `right` không còn trong cửa sổ.

## 3. Các bước thực hiện giải thuật
1. **Bước 1:** Nếu mảng `nums` rỗng, trả về danh sách rỗng.
2. **Bước 2:** Khởi tạo bảng băm `visited`, hai con trỏ `left = 0`, `right = 0`.
3. **Bước 3:** Trong khi `right < n`:
   - Tăng `right` và đánh dấu `visited[nums[right]] = true` khi `right < n` và `!visited[nums[right]]`.
   - Thêm mảng con `nums[left ... right - 1]` vào danh sách kết quả.
   - Trong khi `right < n` và `visited[nums[right]] == true`: bỏ đánh dấu `visited[nums[left]] = false` và tăng `left`.
4. **Bước 4:** Trả về danh sách các mảng con đã thu thập.

## 4. Phân tích độ phức tạp
- **Độ phức tạp thời gian:** $O(n)$ để xác định toàn bộ các cặp chỉ số `[left, right - 1]` (mỗi phần tử chỉ được đánh dấu và bỏ đánh dấu tối đa 1 lần). Việc sao chép/in toàn bộ các mảng con có thể tốn $O(n + L)$ với $L$ là tổng độ dài kết quả đầu ra (tối đa $O(n^2)$ trong trường hợp xấu nhất).
- **Độ phức tạp không gian:** $O(n)$ cho bảng băm `visited` (chưa tính bộ nhớ lưu kết quả đầu ra).

## 5. Test Cases (Input & Output)
| STT | Mô tả | Input | Output mong đợi |
| --- | --- | --- | --- |
| 1 | Trường hợp cơ bản có trùng xen kẽ | `[5, 2, 3, 5, 4, 3]` | `[[5, 2, 3], [2, 3, 5, 4], [5, 4, 3]]` |
| 2 | Mảng toàn phần tử phân biệt | `[1, 2, 3, 4]` | `[[1, 2, 3, 4]]` |
| 3 | Mảng toàn phần tử giống nhau | `[4, 4, 4]` | `[[4], [4], [4]]` |
| 4 | Mảng rỗng | `[]` | `[]` |

## 6. Hướng dẫn biên dịch và chạy
~~~bash
g++ -std=c++11 -O2 -Wall main.cpp -o main
./main
~~~
