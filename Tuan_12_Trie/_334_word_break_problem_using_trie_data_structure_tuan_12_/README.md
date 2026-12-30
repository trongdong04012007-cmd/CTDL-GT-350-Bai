# Bài 334: Word Break Problem | Using Trie Data Structure (Bài toán tách từ sử dụng cấu trúc dữ liệu Trie)

- **Tuần:** Tuần 12 — Trie
- **Thư mục:** `_334_word_break_problem_using_trie_data_structure_tuan_12_`
- **Ngôn ngữ:** C++ (chuẩn C++11)

## 1. Mô tả bài toán
Cho một chuỗi ký tự `s` và một tập hợp các từ điển `dict` (mảng các chuỗi). Hãy xác định xem chuỗi `s` có thể được tách thành một dãy liên tiếp gồm một hoặc nhiều từ có trong từ điển `dict` hay không. Mỗi từ trong từ điển có thể được sử dụng lại nhiều lần.

- **Đầu vào:** Chuỗi `s` và danh sách từ điển `dict`.
- **Đầu ra:** `true` nếu có thể tách `s` hợp lệ, ngược lại `false`.

## 2. Ý tưởng & Cấu trúc dữ liệu
Kết hợp **Quy hoạch động (Dynamic Programming)** và **Cây tiền tố (Trie)**:
- Nếu chỉ dùng DP thông thường, tại mỗi vị trí `i` ta phải tạo nhiều chuỗi con `s[i..j]` và tra cứu trong bảng băm.
- Khi lưu toàn bộ từ điển vào **Trie**, tại mỗi vị trí `i` mà `dp[i] = true`, ta chỉ cần đi thẳng xuống cây Trie theo các ký tự `s[i], s[i+1], ...`. Mỗi khi gặp một nút đánh dấu kết thúc từ (`isEnd == true`) ở chỉ số `j`, ta cập nhật `dp[j + 1] = true`. Nếu không còn nhánh đi tiếp trong Trie, ta dừng sớm vòng lặp ngay lập tức.

## 3. Các bước thực hiện giải thuật
1. **Bước 1:** Xử lý trường hợp biên: nếu `s` rỗng trả về `true`; nếu `dict` rỗng (khi `s` khác rỗng) trả về `false`.
2. **Bước 2:** Xây dựng cây Trie bằng cách chèn toàn bộ các từ khác rỗng trong `dict` vào Trie.
3. **Bước 3:** Khởi tạo mảng quy hoạch động `dp` kích thước `n + 1` (với `n` là độ dài `s`), gán toàn bộ `false` và đặt `dp[0] = true` (chuỗi rỗng luôn tách được).
4. **Bước 4:** Duyệt chỉ số `i` từ `0` đến `n - 1`:
   - Nếu `dp[i] == false`, bỏ qua.
   - Bắt đầu từ gốc `root` của Trie, duyệt `j` từ `i` đến `n - 1`:
     - Nếu không có cạnh ứng với `s[j]`, thoát vòng lặp `j`.
     - Di chuyển tới nút con tương ứng; nếu `curr->isEnd == true`, gán `dp[j + 1] = true`.
   - Nếu `dp[n] == true`, trả về `true` sớm.
5. **Bước 5:** Trả về giá trị `dp[n]`.

## 4. Phân tích độ phức tạp
- **Độ phức tạp thời gian:** $O(D \cdot L + N \cdot \min(N, L_{\max}))$, trong đó $D$ là số từ trong từ điển, $L$ là độ dài trung bình của từ, $N$ là độ dài chuỗi `s`, và $L_{\max}$ là độ dài lớn nhất của một từ trong từ điển (vì duyệt trên Trie dừng ngay khi hết nhánh khớp).
- **Độ phức tạp không gian:** $O(D \cdot L + N)$ để lưu cây Trie và mảng `dp`.

## 5. Test Cases (Input & Output)
| STT | Mô tả | Input | Output mong đợi |
| --- | --- | --- | --- |
| 1 | Trường hợp cơ bản, tách được | `s = "ilikesamsung"`, `dict = {"i", "like", "sam", "sung", "samsung", ...}` | `true` |
| 2 | Tái sử dụng từ & không tách được | `2a: s = "applepenapple"`, `dict = {"apple", "pen"}`; `2b: s = "catsandog"`, `dict = {"cats", "dog", "sand", "and", "cat"}` | `true` / `false` |
| 3 | Trường hợp biên (rỗng, 1 ký tự lặp) | `3a: s = "", dict = {}`; `3b: s = "abc", dict = {}`; `3c: s = "aaa", dict = {"a"}` | `true` / `false` / `true` |

## 6. Hướng dẫn biên dịch và chạy
~~~bash
g++ -std=c++11 -O2 -Wall main.cpp -o main
./main
~~~
