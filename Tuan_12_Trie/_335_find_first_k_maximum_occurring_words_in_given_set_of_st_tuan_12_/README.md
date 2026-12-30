# Bài 335: Find first k maximum occurring words in given set of strings (Tìm k từ xuất hiện nhiều nhất trong tập chuỗi)

- **Tuần:** Tuần 12 — Trie
- **Thư mục:** `_335_find_first_k_maximum_occurring_words_in_given_set_of_st_tuan_12_`
- **Ngôn ngữ:** C++ (chuẩn C++11)

## 1. Mô tả bài toán
Cho một danh sách các chuỗi (có thể chứa các từ trùng lặp) và số nguyên `k`. Hãy tìm `k` từ có tần suất xuất hiện cao nhất. Nếu hai từ có cùng tần suất xuất hiện, ưu tiên từ đứng trước theo thứ tự từ điển (lexicographical order).

- **Đầu vào:** Mảng `words` gồm `N` chuỗi và số nguyên `k`.
- **Đầu ra:** Danh sách tối đa `k` cặp `(từ, tần suất)` được sắp xếp theo tần suất giảm dần (cùng tần suất thì tăng dần theo thứ tự từ điển).

## 2. Ý tưởng & Cấu trúc dữ liệu
Kết hợp **Trie** và **Min-Heap (Hàng đợi ưu tiên kích thước cố định `k`)**:
- **Trie:** Đếm chính xác tần suất xuất hiện của từng từ mà không lưu trùng lặp các tiền tố chung. Tại nút cuối của mỗi từ lưu biến đếm `frequency`.
- **Min-Heap kích thước `k`:** Duyệt DFS trên Trie để thu thập từng từ phân biệt cùng `frequency`, đẩy vào Min-Heap (đặt phần tử "yếu nhất" — tần suất nhỏ nhất, hoặc cùng tần suất nhưng thứ tự từ điển lớn hơn — ở đỉnh heap). Khi heap vượt quá `k` phần tử hoặc gặp từ tốt hơn đỉnh heap, ta loại bỏ đỉnh heap.

## 3. Các bước thực hiện giải thuật
1. **Bước 1:** Khởi tạo Trie rỗng; nếu `k <= 0` thì trả về danh sách rỗng.
2. **Bước 2:** Chèn lần lượt từng từ trong `words` vào Trie, tăng `frequency` tại nút kết thúc từ thêm `1`.
3. **Bước 3:** Duyệt đệ quy DFS trên Trie (dùng `std::map` nên đi qua các nhánh theo thứ tự ký tự tăng dần):
   - Khi gặp nút có `frequency > 0`:
     - Nếu `minHeap.size() < k`, đẩy `(word, frequency)` vào heap.
     - Ngược lại, nếu `(word, frequency)` có tần suất lớn hơn đỉnh heap, hoặc bằng tần suất nhưng thứ tự từ điển nhỏ hơn, thì pop đỉnh heap và push phần tử mới vào.
4. **Bước 4:** Lấy toàn bộ phần tử từ `minHeap` ra mảng kết quả, sau đó đảo ngược mảng để thu được thứ tự tần suất giảm dần.

## 4. Phân tích độ phức tạp
- **Độ phức tạp thời gian:** $O(N \cdot L + U \cdot \log k)$, trong đó $N$ là tổng số từ đầu vào, $L$ là độ dài trung bình của từ, và $U \le N$ là số từ phân biệt (với bảng chữ cái cố định hoặc nhỏ).
- **Độ phức tạp không gian:** $O(N \cdot L + k)$ để lưu các nút Trie và Min-Heap kích thước tối đa $k$.

## 5. Test Cases (Input & Output)
| STT | Mô tả | Input | Output mong đợi |
| --- | --- | --- | --- |
| 1 | Tập từ chuẩn có nhiều lần lặp | `13 từ ("code":4, "coding":4, "codable":2, ...)`, `k = 3` | `[("code", 4), ("coding", 4), ("codable", 2)]` |
| 2 | Phá vỡ thế hòa bằng thứ tự từ điển | `{"banana", "apple", "cherry", "date", "apple", "banana"}`, `k = 3` | `[("apple", 2), ("banana", 2), ("cherry", 1)]` |
| 3 | Trường hợp biên (rỗng, `k = 0`, `k` lớn hơn số từ phân biệt) | `words = {}`, `k = 0`, `{"trie", "heap", "trie"}` với `k = 10` | `[]` / `[]` / `[("trie", 2), ("heap", 1)]` |

## 6. Hướng dẫn biên dịch và chạy
~~~bash
g++ -std=c++11 -O2 -Wall main.cpp -o main
./main
~~~
