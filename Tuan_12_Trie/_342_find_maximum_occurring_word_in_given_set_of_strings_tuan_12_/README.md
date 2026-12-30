# Bài 342: Find maximum occurring word in given set of strings (Tìm từ xuất hiện nhiều nhất trong tập hợp chuỗi)

- **Tuần:** Tuần 12 — Trie
- **Thư mục:** `_342_find_maximum_occurring_word_in_given_set_of_strings_tuan_12_`
- **Ngôn ngữ:** C++ (chuẩn C++11)

## 1. Mô tả bài toán
Cho một tập hợp gồm $N$ chuỗi ký tự (có thể trùng lặp). Yêu cầu tìm từ có số lần xuất hiện lớn nhất trong tập hợp đó cùng với tần suất xuất hiện của nó. Nếu có nhiều từ có cùng tần suất lớn nhất, ưu tiên chọn từ nhỏ nhất theo thứ tự từ điển (hoặc trả về `("", 0)` nếu tập hợp rỗng).

- **Đầu vào (Input):** Danh sách các chuỗi ký tự `words`.
- **Đầu ra (Output):** Cặp giá trị `(bestWord, bestCount)` gồm từ xuất hiện nhiều nhất và số lần xuất hiện của nó.

## 2. Ý tưởng & Cấu trúc dữ liệu
Thay vì lưu toàn bộ chuỗi lặp lại trong bảng băm, ta sử dụng cấu trúc dữ liệu **Trie (cây tiền tố)** để nén các tiền tố chung của các từ:
- Mỗi nút `TrieNode` chứa:
  - `children`: ánh xạ `std::map<char, TrieNode*>` từ ký tự sang nút con. Việc dùng `std::map` đảm bảo các nhánh con được lưu theo thứ tự ký tự tăng dần, giúp việc duyệt DFS tự động đi theo thứ tự từ điển và không giới hạn ở 26 chữ cái thường.
  - `count`: số nguyên lưu số lần kết thúc một từ tại nút hiện tại (mặc định bằng `0`).
- Khi chèn lần lượt tất cả các từ vào Trie, mỗi nút lá hoặc nút kết thúc từ sẽ tích lũy đúng tần suất xuất hiện của từ tương ứng.
- Sau khi dựng xong cây Trie, duyệt DFS tiền tự (pre-order) trên toàn cây để tìm nút có `count` lớn nhất. Do duyệt từ nhỏ đến lớn theo `std::map` và chỉ cập nhật khi `node->count > bestCount`, từ có thứ tự từ điển nhỏ nhất sẽ tự động được chọn khi hòa tần suất.

## 3. Các bước thực hiện giải thuật
1. **Bước 1 (Khởi tạo Trie):** Tạo nút gốc `root` rỗng với `count = 0`.
2. **Bước 2 (Chèn các chuỗi vào Trie):** Với mỗi chuỗi `word` trong `words`, đi từ `root` qua từng ký tự `ch`. Nếu nút con ứng với `ch` chưa tồn tại thì cấp phát `TrieNode` mới. Khi đến ký tự cuối cùng của `word`, tăng `curr->count` lên `1`.
3. **Bước 3 (Duyệt DFS tìm giá trị lớn nhất):** Khởi tạo `bestCount = 0`, `bestWord = ""`, chuỗi tạm `current = ""`. Tại mỗi nút đang xét, nếu `node->count > bestCount` thì cập nhật `bestCount = node->count` và `bestWord = current`. Sau đó lần lượt đẩy từng ký tự con vào `current`, đệ quy xuống nút con và quay lui (`pop_back()`).
4. **Bước 4 (Trả kết quả & Giải phóng bộ nhớ):** Trả về cặp `(bestWord, bestCount)`. Destructor của `WordFrequencyTrie` tự động duyệt hậu tự để `delete` toàn bộ nút đã cấp phát.

## 4. Phân tích độ phức tạp
Gọi $N$ là số lượng từ và $L$ là độ dài trung bình của mỗi từ, $\Sigma$ là kích thước bảng chữ cái.
- **Độ phức tạp thời gian:** $O(N \cdot L \cdot \log \Sigma)$ cho thao tác chèn và duyệt toàn bộ Trie (nếu bảng chữ cái có kích thước hằng số như ASCII thì tương đương $O(N \cdot L)$).
- **Độ phức tạp không gian:** $O(N \cdot L)$ trong trường hợp xấu nhất khi các từ không có tiền tố chung.

## 5. Test Cases (Input & Output)
| STT | Mô tả | Input | Output mong đợi |
| --- | --- | --- | --- |
| 1 | Tập từ có từ `"code"` lặp nhiều nhất | `["code", "coder", "coding", "codable", "codec", "codecs", "coded", "codeless", "code", "code"]` | `("code", 3)` |
| 2 | Trường hợp biên: rỗng và 1 phần tử | `[]` và `["algorithm"]` | `("", 0)` và `("algorithm", 1)` |
| 3 | Hòa tần suất và trùng tiền tố (chọn từ nhỏ hơn theo từ điển) | `["ten", "tea", "ted", "ten", "ted", "to"]` | `("ted", 2)` |

## 6. Hướng dẫn biên dịch và chạy
~~~bash
g++ -std=c++11 -O2 -Wall main.cpp -o main
./main
~~~
