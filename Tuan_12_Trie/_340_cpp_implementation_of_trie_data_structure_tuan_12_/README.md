# Bài 340: C++ Implementation of Trie Data Structure (Cài đặt cấu trúc dữ liệu Trie bằng C++)

- **Tuần:** Tuần 12 — Trie
- **Thư mục:** `_340_cpp_implementation_of_trie_data_structure_tuan_12_`
- **Ngôn ngữ:** C++ (chuẩn C++11)

## 1. Mô tả bài toán
Thiết kế và cài đặt hoàn chỉnh lớp `Trie` theo hướng đối tượng (OOP) trong C++ cho tập ký tự ASCII (`0..127`), bao gồm quản lý bộ nhớ an toàn (constructor, destructor, cấm sao chép ngoài ý muốn) và các phương thức: `insert`, `search`, `startsWith`, `remove`, `wordsWithPrefix`, `clear`.

- **Đầu vào:** Các chuỗi ký tự ASCII chuẩn.
- **Đầu ra:** Kết quả chính xác từ các thao tác thêm, tìm kiếm, gợi ý theo tiền tố, xóa và làm rỗng cây.

## 2. Ý tưởng & Cấu trúc dữ liệu
- Lớp `Trie` đóng gói hoàn toàn cấu trúc `Node` ở mức `private` (gồm cờ `isLeaf` và mảng con trỏ `character[128]`).
- Hàm hủy `~Trie()` gọi `destroy(root)` giải phóng toàn bộ nút được cấp phát động; hàm `clear()` giải phóng cây hiện tại và khởi tạo lại nút gốc sạch.
- Thao tác `wordsWithPrefix(prefix)` đi tới nút đại diện cho `prefix` rồi duyệt DFS theo thứ tự mã ASCII để thu thập toàn bộ các từ có tiền tố đó (ứng dụng gợi ý tự động - autocomplete).

## 3. Các bước thực hiện giải thuật
1. **Bước 1 (`insert`):** Duyệt từng ký tự của `key`, ép sang `unsigned char`, kiểm tra `< 128`, cấp phát nút con nếu chưa tồn tại và gán `isLeaf = true` ở nút cuối.
2. **Bước 2 (`search` & `startsWith`):** Đi theo chuỗi ký tự từ `root`; nếu thiếu nhánh thì trả về `false`. `search` kiểm tra thêm `curr->isLeaf`.
3. **Bước 3 (`wordsWithPrefix`):** Đi tới nút cuối của `prefix`, sau đó gọi đệ quy `collectWords` duyệt qua chỉ số `0..127` để thu thập các từ theo thứ tự từ điển ASCII.
4. **Bước 4 (`remove`):** Đệ quy đi tới nút kết thúc `key`, tắt cờ `isLeaf`, và khi quay lui sẽ xóa dần các nút trung gian không còn nhánh con và không phải từ khác.
5. **Bước 5 (`clear` / `~Trie`):** Duyệt hậu thứ tự giải phóng toàn bộ cây.

## 4. Phân tích độ phức tạp
- **Độ phức tạp thời gian:** $O(L)$ cho `insert`, `search`, `startsWith`, `remove` (với $L$ là độ dài từ); $O(P + K)$ cho `wordsWithPrefix` (với $P$ là độ dài tiền tố và $K$ là tổng độ dài các nút thuộc cây con kết quả).
- **Độ phức tạp không gian:** $O(M \cdot 128)$ với $M$ là số nút trên Trie.

## 5. Test Cases (Input & Output)
| STT | Mô tả | Input | Output mong đợi |
| --- | --- | --- | --- |
| 1 | Thao tác cơ bản với ASCII | Chèn `"hello"`, `"helloworld"`, `"Hi!"` | `search("hello")=1`, `search("hell")=0`, `search("Hi!")=1`, `startsWith("hel")=1` |
| 2 | Gợi ý theo tiền tố & xóa từ | Chèn `"hello"`, `"hell"`, `"help"`, `"helloworld"`; xóa `"hello"` | Trước xóa: 4 từ; sau xóa: `["hell", "helloworld", "help"]`, `"helloworld"` vẫn còn |
| 3 | Trường hợp biên (`clear`, chuỗi rỗng) | Chèn `""`, `"data"`, gọi `clear()` | Trước `clear`: tìm thấy `""` và `"data"`; sau `clear`: đều trả về `false` |

## 6. Hướng dẫn biên dịch và chạy
~~~bash
g++ -std=c++11 -O2 -Wall main.cpp -o main
./main
~~~
