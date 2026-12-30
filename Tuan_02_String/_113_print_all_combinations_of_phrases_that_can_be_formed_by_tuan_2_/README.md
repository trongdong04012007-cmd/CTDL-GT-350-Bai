# Bài 113: Print all combinations of phrases that can be formed by picking words from each of the given lists (In tất cả tổ hợp cụm từ được tạo bằng cách chọn một từ từ mỗi danh sách)

- **Tuần:** Tuần 2 — String
- **Thư mục:** `_113_print_all_combinations_of_phrases_that_can_be_formed_by_tuan_2_`
- **Ngôn ngữ:** C++ (chuẩn C++11)

## 1. Mô tả bài toán
Cho $N$ danh sách các từ (mỗi danh sách là một mảng chuỗi `std::vector<std::string>`). Hãy liệt kê tất cả các cụm từ có thể tạo thành bằng cách chọn **đúng một từ** từ mỗi danh sách theo đúng thứ tự từ danh sách đầu tiên đến danh sách cuối cùng, các từ được ngăn cách bởi một dấu cách.

- **Input:** Danh sách hai chiều `lists` gồm $N$ danh sách từ.
- **Output:** Danh sách tất cả các cụm từ tổ hợp hợp lệ (tích Đề-các của $N$ danh sách). Nếu đầu vào rỗng hoặc có bất kỳ danh sách con nào rỗng, kết quả trả về là rỗng.

## 2. Ý tưởng & Cấu trúc dữ liệu
Bài toán tương đương với việc sinh **tích Đề-các (Cartesian Product)** của $N$ tập hợp từ. Cách tiếp cận tự nhiên và trực quan nhất là sử dụng **Đệ quy quay lui (Backtracking / DFS)**:
- Ở độ sâu `index` (tương ứng với danh sách thứ `index`), ta lần lượt chọn từng từ trong `lists[index]`.
- Nối từ vừa chọn vào chuỗi cụm từ hiện tại `currentPhrase` (thêm dấu cách nếu không phải từ đầu tiên) rồi gọi đệ quy sang `index + 1`.
- Cấu trúc dữ liệu sử dụng: `std::vector<std::vector<std::string>>` lưu dữ liệu đầu vào và `std::vector<std::string>` lưu kết quả các cụm từ sinh ra.

## 3. Các bước thực hiện giải thuật
1. **Bước 1:** Kiểm tra điều kiện biên: nếu `lists` rỗng hoặc tồn tại bất kỳ `lists[i]` nào rỗng thì trả về danh sách kết quả rỗng.
2. **Bước 2:** Gọi hàm đệ quy `generateCombinations(lists, 0, "", result)`.
3. **Bước 3:** Tại mỗi bước đệ quy với chỉ số `index`:
   - Nếu `index == lists.size()`, tức là đã chọn đủ 1 từ từ mỗi danh sách, thêm `currentPhrase` vào `result` và kết thúc nhánh đệ quy.
   - Ngược lại, duyệt từng từ `lists[index][i]`, tạo `nextPhrase` bằng cách nối từ đó vào `currentPhrase` (có chèn `" "` ở giữa nếu `currentPhrase` chưa rỗng) và gọi đệ quy cho `index + 1`.
4. **Bước 4:** Trả về toàn bộ danh sách `result`.

## 4. Phân tích độ phức tạp
Giả sử có $N$ danh sách, mỗi danh sách có độ dài trung bình $M$, và độ dài trung bình của mỗi từ là $L$. Tổng số cụm từ sinh ra là $K = \prod_{i=0}^{N-1} |lists[i]| \approx M^N$.
- **Độ phức tạp thời gian:** $O(N \cdot L \cdot M^N)$ — có $M^N$ cụm từ đầu ra và mỗi cụm từ mất $O(N \cdot L)$ để xây dựng chuỗi hoàn chỉnh.
- **Độ phức tạp không gian:** $O(N \cdot L \cdot M^N)$ để lưu toàn bộ danh sách kết quả đầu ra (không tính bộ nhớ đầu ra thì ngăn xếp đệ quy và chuỗi tạm tốn $O(N \cdot L)$).

## 5. Test Cases (Input & Output)
| STT | Mô tả | Input | Output mong đợi |
| --- | --- | --- | --- |
| 1 | 3 danh sách cơ bản | `[["John", "Emma"], ["Plays", "Hates"], ["Cricket", "Soccer"]]` | `["John Plays Cricket", "John Plays Soccer", "John Hates Cricket", "John Hates Soccer", "Emma Plays Cricket", "Emma Plays Soccer", "Emma Hates Cricket", "Emma Hates Soccer"]` |
| 2 | Có danh sách chỉ chứa 1 từ | `[["Hello"], ["World", "C++", "Algo"]]` | `["Hello World", "Hello C++", "Hello Algo"]` |
| 3 | Trường hợp biên (danh sách rỗng / chứa danh sách con rỗng) | `[]` và `[["A", "B"], [], ["C"]]` | `[]` và `[]` |

## 6. Hướng dẫn biên dịch và chạy
~~~bash
g++ -std=c++11 -O2 -Wall main.cpp -o main
./main
~~~
