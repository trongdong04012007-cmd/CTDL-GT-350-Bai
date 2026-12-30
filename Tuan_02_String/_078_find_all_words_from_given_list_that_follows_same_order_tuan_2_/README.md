# Bài 078: Find all words from given list that follows same order of characters as given pattern (Tìm tất cả các từ có cùng trật tự ký tự với mẫu cho trước)

- **Tuần:** Tuần 2 — String
- **Thư mục:** `_078_find_all_words_from_given_list_that_follows_same_order_tuan_2_`
- **Ngôn ngữ:** C++ (chuẩn C++11)

## 1. Mô tả bài toán
Cho một danh sách các từ `words` và một chuỗi mẫu `pattern`. Hãy tìm tất cả các từ trong `words` tuân theo cùng một cấu trúc lặp/thứ tự ký tự với `pattern` — tức là tồn tại một ánh xạ song ánh (1-1) giữa các ký tự của `pattern` và ký tự tương ứng ở cùng vị trí của từ đó.

- **Đầu vào (Input):** Mảng chuỗi `words` và chuỗi mẫu `pattern`.
- **Đầu ra (Output):** Danh sách các từ trong `words` khớp với `pattern`.

## 2. Ý tưởng & Cấu trúc dữ liệu
- Để hai chuỗi `word` và `pattern` đồng cấu (isomorphic), chúng phải có cùng độ dài và mỗi ký tự trong `pattern` ánh xạ duy nhất tới một ký tự trong `word`, đồng thời mỗi ký tự trong `word` cũng chỉ tương ứng với một ký tự duy nhất trong `pattern` (song ánh).
- Sử dụng hai mảng cố định kích thước 256 (`pToW` và `wToP`) để lưu bảng ánh xạ hai chiều cho toàn bộ ký tự ASCII với thời gian truy cập $O(1)$.

## 3. Các bước thực hiện giải thuật
1. **Bước 1 (Kiểm tra độ dài):** Với mỗi `word` trong `words`, nếu `word.size() != pattern.size()`, loại bỏ ngay.
2. **Bước 2 (Khởi tạo bảng ánh xạ):** Khởi tạo hai mảng `pToW[256]` và `wToP[256]` bằng `0`.
3. **Bước 3 (Duyệt từng vị trí `i`):**
   - Nếu cả `pToW[pattern[i]]` và `wToP[word[i]]` đều bằng `0`, thiết lập cặp ánh xạ `pToW[pattern[i]] = word[i]` và `wToP[word[i]] = pattern[i]`.
   - Ngược lại, nếu ánh xạ hiện tại không khớp với cặp `(pattern[i], word[i])`, kết luận không khớp và trả về `false`.
4. **Bước 4 (Thu thập kết quả):** Nếu duyệt hết chuỗi mà không vi phạm, thêm `word` vào danh sách kết quả.

## 4. Phân tích độ phức tạp
- **Độ phức tạp thời gian:** $O(N \cdot L)$, với $N$ là số lượng từ trong `words` và $L$ là độ dài của `pattern`.
- **Độ phức tạp không gian:** $O(1)$ bộ nhớ phụ (hai mảng cố định 256 byte, không tính mảng kết quả trả về).

## 5. Test Cases (Input & Output)
| STT | Mô tả | Input | Output mong đợi |
| --- | --- | --- | --- |
| 1 | Cơ bản với mẫu `"moon"` | `words = ["leet", "abcd", "loot", "geek", "cool", "for", "noon", "otto", "mess"]`, `pattern = "moon"` | `["leet", "loot", "geek", "cool"]` |
| 2 | Biên - mẫu rỗng | `words = ["", "a"]`, `pattern = ""` | `[""]` |
| 3 | Đặc biệt - không từ nào thỏa mãn song ánh | `words = ["aaa", "abc", "ab"]`, `pattern = "aba"` | `[]` |

## 6. Hướng dẫn biên dịch và chạy
~~~bash
g++ -std=c++11 -O2 -Wall main.cpp -o main
./main
~~~
