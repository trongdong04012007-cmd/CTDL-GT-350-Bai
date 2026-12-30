# Bài 085: Find the longest substring of given string containing k distinct characters (Tìm chuỗi con dài nhất chứa tối đa k ký tự phân biệt)

- **Tuần:** Tuần 2 — String
- **Thư mục:** `_085_find_the_longest_substring_of_given_string_containing_k_tuan_2_`
- **Ngôn ngữ:** C++ (chuẩn C++11)

## 1. Mô tả bài toán
Cho một chuỗi ký tự `s` và một số nguyên `k`. Hãy tìm chuỗi con (substring) liên tiếp dài nhất của `s` có chứa không quá `k` ký tự phân biệt. (Nếu tổng số ký tự phân biệt trong `s` nhỏ hơn hoặc bằng `k` thì kết quả là chính toàn bộ chuỗi `s`).

- **Đầu vào (Input):** Chuỗi `s` và số nguyên `k`.
- **Đầu ra (Output):** Chuỗi con liên tiếp dài nhất thỏa mãn điều kiện.

## 2. Ý tưởng & Cấu trúc dữ liệu
- **Ý tưởng:** Sử dụng kỹ thuật **cửa sổ trượt (Sliding Window)** với hai con trỏ `left` và `right`. Con trỏ `right` mở rộng cửa sổ sang phải để thêm ký tự mới; khi số ký tự phân biệt trong cửa sổ vượt quá `k`, ta dịch chuyển `left` sang phải và giảm tần suất cho đến khi số ký tự phân biệt trở về $\le k$.
- **Cấu trúc dữ liệu:** `std::unordered_map<char, int>` lưu tần suất xuất hiện của từng ký tự trong cửa sổ hiện tại; kích thước của bảng băm (`freq.size()`) chính là số lượng ký tự phân biệt hiện có trong cửa sổ.

## 3. Các bước thực hiện giải thuật
1. **Bước 1:** Nếu `s` rỗng hoặc `k <= 0`, trả về chuỗi rỗng `""`.
2. **Bước 2:** Khởi tạo `left = 0`, `bestStart = 0`, `bestLen = 0` và bảng tần suất `freq` rỗng.
3. **Bước 3:** Duyệt `right` từ `0` đến `n - 1`:
   - Tăng tần suất `freq[s[right]]`.
   - Trong khi `freq.size() > k`:
     - Giảm `freq[s[left]]`. Nếu tần suất về `0`, xóa `s[left]` khỏi `freq`.
     - Tăng `left` lên 1.
   - Tính độ dài cửa sổ hiện tại `currentLen = right - left + 1`. Nếu `currentLen > bestLen`, cập nhật `bestLen = currentLen` và `bestStart = left`.
4. **Bước 4:** Trả về chuỗi con `s.substr(bestStart, bestLen)`.

## 4. Phân tích độ phức tạp
- **Độ phức tạp thời gian:** $O(n)$ trung bình với $n$ là độ dài chuỗi `s`, vì mỗi con trỏ `left` và `right` chỉ di chuyển tối đa $n$ bước và các thao tác trên `std::unordered_map` tốn $O(1)$ trung bình.
- **Độ phức tạp không gian:** $O(\min(k, |\Sigma|))$ với $|\Sigma|$ là kích thước bảng chữ cái, do tại mọi thời điểm bảng băm lưu tối đa $k + 1$ phần tử.

## 5. Test Cases (Input & Output)
| STT | Mô tả | Input | Output mong đợi |
| --- | --- | --- | --- |
| 1 | Chuỗi cơ bản với `k = 2` và `k = 3` | `s = "abcbdbdbbdcdabd"`, `k = 2` và `k = 3` | `"bdbdbbd"` và `"bcbdbdbbdcd"` |
| 2 | Biên: `k = 0`, chuỗi rỗng, `k` lớn hơn số ký tự phân biệt | `("abcdef", 0)`, `("", 2)`, `("abcbdbdbbdcdabd", 10)` | `""`, `""`, `"abcbdbdbbdcdabd"` |
| 3 | `k = 1` trên chuỗi có nhiều đoạn lặp | `s = "aaabbccccdd"`, `k = 1` | `"cccc"` |

## 6. Hướng dẫn biên dịch và chạy
~~~bash
g++ -std=c++11 -O2 -Wall main.cpp -o main
./main
~~~
