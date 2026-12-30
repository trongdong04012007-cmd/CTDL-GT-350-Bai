# Bài 339: Memory efficient Trie Implementation using Map | Insert, Search and Delete (Cài đặt Trie tiết kiệm bộ nhớ bằng Map)

- **Tuần:** Tuần 12 — Trie
- **Thư mục:** `_339_memory_efficient_trie_implementation_using_map_insert_s_tuan_12_`
- **Ngôn ngữ:** C++ (chuẩn C++11)

## 1. Mô tả bài toán
Cài đặt cấu trúc dữ liệu **Trie tiết kiệm bộ nhớ** bằng bảng băm (`std::unordered_map`) thay cho mảng con trỏ cố định kích thước lớn (26 hoặc 128 phần tử tại mỗi nút). Hỗ trợ đầy đủ thao tác `insert`, `search`, `startsWith` và `remove` cho mọi chuỗi ký tự bất kỳ.

- **Đầu vào:** Các chuỗi ký tự ASCII bất kỳ (chữ hoa, chữ thường, chữ số, ký hiệu).
- **Đầu ra:** Kết quả tìm kiếm chính xác và giải phóng triệt để các nút không còn sử dụng sau khi xóa.

## 2. Ý tưởng & Cấu trúc dữ liệu
- Trong Trie thông thường, mỗi nút luôn cấp phát mảng 26 hoặc 128 con trỏ dù thực tế phần lớn các con trỏ là `nullptr`.
- Khi thay thế mảng cố định bằng `std::unordered_map<char, TrieNode*>`, mỗi nút chỉ lưu trữ đúng các cạnh ký tự thực sự tồn tại trong dữ liệu, giảm mạnh bộ nhớ tiêu thụ khi dữ liệu thưa hoặc bảng chữ cái lớn.
- Ngoài ra, biến `nodeCount` theo dõi trực tiếp số nút hiện đang tồn tại trên cây để kiểm chứng việc giải phóng bộ nhớ sau khi `remove`.

## 3. Các bước thực hiện giải thuật
1. **Bước 1 (`insert`):** Bắt đầu từ `root`, với mỗi ký tự `c` trong `word`, tìm `c` trong `curr->children`. Nếu chưa có thì cấp phát `new TrieNode()`, tăng `nodeCount`, rồi đi tiếp. Đánh dấu `curr->isEnd = true`.
2. **Bước 2 (`search` / `startsWith`):** Tra cứu từng ký tự bằng `children.find(c)`. Nếu thiếu ký tự nào thì trả về `false`. Cuối chuỗi, `search` kiểm tra `curr->isEnd`, còn `startsWith` trả về `true`.
3. **Bước 3 (`remove`):** Dùng đệ quy `removeHelper(node, word, depth, removed)`:
   - Khi đạt `depth == word.size()`: nếu `node->isEnd == true`, đặt `isEnd = false`, `removed = true`, và trả về `true` cho cha nếu nút khác `root` và `children.empty()`.
   - Khi quay lui từ nút con về cha: nếu con báo cần xóa, `delete` nút con, `erase` khóa khỏi `node->children`, giảm `nodeCount`, và tiếp tục trả về `true` nếu nút cha cũng rỗng và không kết thúc từ nào.

## 4. Phân tích độ phức tạp
- **Độ phức tạp thời gian:** Trung bình $O(L)$ cho `insert`, `search`, `startsWith` và `remove` (với $L$ là độ dài từ, do tra cứu `unordered_map` trung bình $O(1)$).
- **Độ phức tạp không gian:** $O(M)$, trong đó $M$ là tổng số nút thực tế (số tiền tố phân biệt) trong Trie — không lãng phí bộ nhớ cho các nhánh rỗng.

## 5. Test Cases (Input & Output)
| STT | Mô tả | Input | Output mong đợi |
| --- | --- | --- | --- |
| 1 | Chèn & tìm kiếm chuẩn | Chèn `"techie"`, `"tech"`, `"technology"`, `"tea"` | `search("tech")=1`, `search("techno")=0`, `startsWith("techno")=1`, `nodeCount=14` |
| 2 | Xóa và thu hồi bộ nhớ | Chèn `"tech"`, `"technology"` (11 nút); xóa `"tech"`, rồi xóa `"technology"` | Sau xóa `"tech"`: 11 nút; sau xóa `"technology"`: còn 1 nút (`root`) |
| 3 | Ký tự hỗn hợp & chuỗi rỗng | Chèn `""`, `"C++11"`, `"C++14"`; xóa `"C++"`, `"C++11"` | `search("")=1`, `remove("C++")=0`, `remove("C++11")=1`, `"C++14"` vẫn còn |

## 6. Hướng dẫn biên dịch và chạy
~~~bash
g++ -std=c++11 -O2 -Wall main.cpp -o main
./main
~~~
