# Bài 240: Group anagrams together from given list of words (Gom nhóm các từ đảo ngữ)

- **Tuần:** Tuần 7 — Sorting
- **Thư mục:** `_240_group_anagrams_together_from_given_list_of_words_tuan_7_`
- **Ngôn ngữ:** C++ (chuẩn C++11)

## 1. Mô tả bài toán
Hai từ được gọi là **đảo ngữ (anagram)** của nhau nếu chúng chứa cùng tập các ký tự với tần suất xuất hiện y hệt nhau (ví dụ: `"eat"`, `"tea"`, `"ate"`).

**Yêu cầu:**
- **Input:** Danh sách `words` gồm $N$ chuỗi ký tự.
- **Output:** Danh sách các nhóm chuỗi, sao cho tất cả các từ là anagram của nhau được đặt vào cùng một nhóm.

## 2. Ý tưởng & Cấu trúc dữ liệu
- **Chuẩn hóa khóa bằng sắp xếp (Sorting as Canonical Key):** Hai chuỗi là anagram của nhau khi và chỉ khi sau khi sắp xếp các ký tự theo thứ tự tăng dần, chúng tạo ra cùng một chuỗi khóa `key`.
- **Bảng băm (`std::unordered_map<std::string, size_t>`):** Ánh xạ từ chuỗi khóa `key` sang chỉ số của nhóm tương ứng trong `std::vector<std::vector<std::string>> groups`. Cách này vừa gom nhóm trong thời gian trung bình $O(1)$ cho mỗi lần tra cứu, vừa giữ nguyên thứ tự xuất hiện của các nhóm và các từ trong input.

## 3. Các bước thực hiện giải thuật
1. **Bước 1 (Khởi tạo):** Tạo danh sách kết quả `groups` rỗng và bảng băm `keyToIndex`.
2. **Bước 2 (Tạo khóa chuẩn hóa):** Duyệt từng từ `w` trong `words`, sao chép thành `key` rồi sắp xếp `key` theo thứ tự ký tự tăng dần (`std::sort`).
3. **Bước 3 (Phân nhóm):** Kiểm tra xem `key` đã có trong `keyToIndex` chưa:
   - Nếu chưa có: lưu `keyToIndex[key] = groups.size()` và tạo một nhóm mới chứa `w` ở cuối `groups`.
   - Nếu đã có: thêm `w` vào nhóm `groups[keyToIndex[key]]`.
4. **Bước 4 (Trả kết quả):** Trả về `groups`.

## 4. Phân tích độ phức tạp
- **Độ phức tạp thời gian:** $O(N \cdot L \log L)$, với $N$ là số lượng từ và $L$ là độ dài tối đa của một từ (do chi phí `std::sort` trên từng chuỗi).
- **Độ phức tạp không gian:** $O(N \cdot L)$ để lưu trữ các khóa trong bảng băm và danh sách nhóm đầu ra.

## 5. Test Cases (Input & Output)
| STT | Mô tả | Input | Output mong đợi |
| --- | --- | --- | --- |
| 1 | Danh sách cơ bản có nhiều nhóm anagram | `["eat", "tea", "tan", "ate", "nat", "bat"]` | `[["eat", "tea", "ate"], ["tan", "nat"], ["bat"]]` |
| 2 | Trường hợp biên danh sách rỗng | `[]` | `[]` |
| 3 | Từ trùng lặp, 1 ký tự và không có anagram | `["a", "b", "a", "abc", "cba", "xyz"]` | `[["a", "a"], ["b"], ["abc", "cba"], ["xyz"]]` |
| 4 | Chuỗi rỗng xen kẽ với các từ khác | `["", "ab", "", "ba"]` | `[["", ""], ["ab", "ba"]]` |

## 6. Hướng dẫn biên dịch và chạy
~~~bash
g++ -std=c++11 -O2 -Wall main.cpp -o main
./main
~~~
