# Bài 338: Trie Implementation | Insert, Search and Delete (Cài đặt Trie: Chèn, Tìm kiếm và Xóa)

- **Tuần:** Tuần 12 — Trie
- **Thư mục:** `_338_trie_implementation_insert_search_and_delete_tuan_12_`
- **Ngôn ngữ:** C++ (chuẩn C++11)

## 1. Mô tả bài toán
Cài đặt cấu trúc dữ liệu **Trie** (cây tiền tố) cho tập các chuỗi chữ cái tiếng Anh viết thường (`'a'`–`'z'`), hỗ trợ đầy đủ 3 thao tác cơ bản:
- `insert(word)`: Chèn một từ vào Trie.
- `search(word)`: Kiểm tra một từ có tồn tại đầy đủ trong Trie hay không (kèm `startsWith(prefix)` để kiểm tra tiền tố).
- `remove(word)`: Xóa một từ khỏi Trie mà không làm hỏng các từ khác chia sẻ cùng tiền tố, đồng thời giải phóng các nút không còn được dùng.

## 2. Ý tưởng & Cấu trúc dữ liệu
Mỗi nút `TrieNode` chứa:
- Mảng con trỏ tĩnh `children[26]` ứng với 26 chữ cái `'a'`–`'z'`.
- Cờ `isEnd` cho biết có từ nào kết thúc tại nút này không.

Khi xóa (`remove`), ta đi đệ quy từ gốc xuống đáy của từ cần xóa:
- Nếu nút ở cuối từ có `isEnd == true`, ta đặt `isEnd = false`.
- Khi quay lui từ dưới lên, nếu một nút (khác `root`) vừa có `isEnd == false` vừa không còn bất kỳ con nào (`!hasChildren(node)`), ta giải phóng bộ nhớ của nút đó và gán con trỏ ở nút cha về `nullptr`.

## 3. Các bước thực hiện giải thuật
1. **Bước 1 (`insert`):** Bắt đầu từ `root`, duyệt từng ký tự `c` của `word`, tính `idx = c - 'a'`. Nếu `children[idx] == nullptr` thì tạo nút mới, di chuyển xuống và cuối cùng đặt `isEnd = true`.
2. **Bước 2 (`search` / `startsWith`):** Đi theo từng ký tự của chuỗi từ `root`. Nếu gặp con trỏ `nullptr` thì trả về `false`. Kết thúc chuỗi: `startsWith` trả về `true`, còn `search` trả về `curr->isEnd`.
3. **Bước 3 (`remove`):** Gọi đệ quy `removeHelper(node, word, depth)`:
   - Khi `depth == word.size()`: nếu `!node->isEnd`, trả về `false` (từ không tồn tại); ngược lại đặt `node->isEnd = false`, đánh dấu đã xóa thành công và xóa nút nếu không phải `root` và không có con.
   - Ở các tầng trung gian: đệ quy xuống con `children[idx]`; khi quay lui, nếu nút con bị xóa và nút hiện tại không kết thúc từ nào cũng không còn con nào khác thì tiếp tục xóa nút hiện tại.

## 4. Phân tích độ phức tạp
- **Độ phức tạp thời gian:** $O(L)$ cho cả `insert`, `search`, `startsWith` và `remove`, với $L$ là độ dài từ thao tác.
- **Độ phức tạp không gian:** $O(N \cdot L \cdot \Sigma)$ trong trường hợp xấu nhất ($N$ từ, bảng chữ cái $\Sigma = 26$).

## 5. Test Cases (Input & Output)
| STT | Mô tả | Input | Output mong đợi |
| --- | --- | --- | --- |
| 1 | Chèn & tìm kiếm tiền tố lồng nhau | Chèn `"hello"`, `"hell"`, `"heaven"`, `"heavy"` | `search("hello")=1`, `search("hell")=1`, `search("hel")=0`, `startsWith("hea")=1` |
| 2 | Xóa tiền tố & xóa nhánh dài | Xóa `"hell"`, rồi xóa `"hello"` | Sau xóa `"hell"`: `"hello"` vẫn còn; sau xóa `"hello"`: `"hel"` mất, `"heaven"` vẫn còn |
| 3 | Trường hợp biên (chuỗi rỗng, không tồn tại, trùng lặp) | Chèn `""`, `"abc"`, xóa `"ab"`, `""`, `"abc"` 2 lần | `search("")=1`, `remove("ab")=0`, `remove("")=1`, `remove("abc")` lần 2 = `0` |

## 6. Hướng dẫn biên dịch và chạy
~~~bash
g++ -std=c++11 -O2 -Wall main.cpp -o main
./main
~~~
