# Bài 311: Check if given keys represents same BSTs or not without building the BST (Kiểm tra hai dãy khóa có tạo thành cùng một BST mà không cần dựng cây)

- **Tuần:** Tuần 10 — BST
- **Thư mục:** `_311_check_if_given_keys_represents_same_bsts_or_not_without_tuan_10_`
- **Ngôn ngữ:** C++ (chuẩn C++11)

## 1. Mô tả bài toán
Cho hai mảng số nguyên phân biệt `X` và `Y` biểu diễn thứ tự chèn các khóa vào hai cây tìm kiếm nhị phân (BST) ban đầu rỗng. Hãy kiểm tra xem hai dãy khóa này có tạo ra **cùng một cấu trúc BST giống hệt nhau** hay không mà **không cần khởi tạo hay dựng cây BST thực tế**.

- **Input:** Hai mảng số nguyên `X` và `Y`.
- **Output:** `true` nếu hai dãy tạo ra cùng một BST, ngược lại `false`.

## 2. Ý tưởng & Cấu trúc dữ liệu
Trong BST được dựng bằng cách chèn tuần tự từ trái sang phải:
- Phần tử đầu tiên của dãy luôn là **gốc** của cây.
- Mọi phần tử xuất hiện sau gốc và nhỏ hơn gốc đều đi vào **cây con trái**; mọi phần tử lớn hơn gốc đều đi vào **cây con phải**.
- Tổng quát hơn, tại bất kỳ nút con nào ứng với khoảng giá trị hợp lệ `(minBound, maxBound)`, **gốc của cây con đó chính là phần tử đầu tiên trong mảng nằm trong khoảng `(minBound, maxBound)`**.

Do đó, ta không cần cấp phát nút hay tạo mảng phụ tách trái/phải. Chỉ cần truyền hai chỉ số bắt đầu `(idx1, idx2)` cùng cặp cận `(minBound, maxBound)` kiểu `long long` (để xử lý an toàn cả `INT_MIN` và `INT_MAX`).

## 3. Các bước thực hiện giải thuật
1. **Bước 1:** Kiểm tra kích thước `X.size() != Y.size()`. Nếu khác nhau, trả về `false`.
2. **Bước 2:** Gọi hàm đệ quy `isSameBSTUtil(X, Y, 0, 0, INT_MIN - 1, INT_MAX + 1)`.
3. **Bước 3:** Trong mỗi lời gọi đệ quy, duyệt từ `idx1` trên `X` để tìm vị trí `j` đầu tiên thỏa `minBound < X[j] < maxBound`, và duyệt từ `idx2` trên `Y` để tìm vị trí `k` đầu tiên thỏa `minBound < Y[k] < maxBound`.
4. **Bước 4:** Xử lý điều kiện dừng:
   - Nếu cả `j == n` và `k == n` (cả hai cây con đều rỗng) → trả về `true`.
   - Nếu chỉ một trong hai bằng `n` → trả về `false`.
   - Nếu `X[j] != Y[k]` (khác gốc cây con) → trả về `false`.
5. **Bước 5:** Tiếp tục kiểm tra đệ quy song song cho cây con trái với khoảng `(minBound, X[j])` và cây con phải với khoảng `(X[j], maxBound)` bắt đầu từ `(j + 1, k + 1)`.

## 4. Phân tích độ phức tạp
- **Độ phức tạp thời gian:** $O(n^2)$ trong trường hợp xấu nhất (cây bị lệch hoàn toàn), với $n$ là số phần tử; mỗi nút được xác định bằng một vòng lặp tuyến tính tìm phần tử kế tiếp thỏa mãn khoảng giá trị.
- **Độ phức tạp không gian:** $O(h)$ cho ngăn xếp đệ quy (với $h$ là chiều cao cây BST, trường hợp xấu nhất là $O(n)$), không tốn bộ nhớ phụ tách mảng.

## 5. Test Cases (Input & Output)
| STT | Mô tả | Input | Output mong đợi |
| --- | --- | --- | --- |
| 1 | Hai dãy chèn khác thứ tự nhưng cùng tạo một BST | `X = [15, 25, 20, 22, 30, 18, 10, 8, 9, 12, 6]`, `Y = [15, 10, 12, 8, 25, 30, 6, 20, 18, 9, 22]` | `true` |
| 2 | Hai dãy cùng tập giá trị nhưng khác cấu trúc BST | `X = [10, 5, 15, 2, 7]`, `Y = [10, 15, 2, 5, 7]` | `false` |
| 3 | Trường hợp biên (rỗng, 1 phần tử, khác kích thước, khóa âm) | `([], [])`, `([-5], [-5])`, `([1, 2], [1, 2, 3])`, `([-10, -20, -5, -15, -3], [-10, -5, -3, -20, -15])` | `true`, `true`, `false`, `true` |

## 6. Hướng dẫn biên dịch và chạy
~~~bash
g++ -std=c++11 -O2 -Wall main.cpp -o main
./main
~~~
