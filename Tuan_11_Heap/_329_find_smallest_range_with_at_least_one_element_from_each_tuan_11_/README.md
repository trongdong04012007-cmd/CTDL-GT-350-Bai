# Bài 329: Find smallest range with at-least one element from each of the given lists (Tìm đoạn nhỏ nhất chứa ít nhất một phần tử từ mỗi danh sách)

- **Tuần:** Tuần 11 — Heap (Array, Heap)
- **Thư mục:** `_329_find_smallest_range_with_at_least_one_element_from_each_tuan_11_`
- **Ngôn ngữ:** C++ (chuẩn C++11)

## 1. Mô tả bài toán
Cho $M$ danh sách số nguyên đã sắp xếp tăng dần. Hãy tìm đoạn đóng $[low, high]$ có độ dài $(high - low)$ nhỏ nhất sao cho mỗi danh sách đều có ít nhất một phần tử nằm trong đoạn $[low, high]$. Nếu có nhiều đoạn cùng độ dài nhỏ nhất, chọn đoạn có $low$ nhỏ hơn.

- **Input:** Mảng hai chiều `lists` gồm $M$ danh sách tăng dần.
- **Output:** Cặp số nguyên `(low, high)` biểu diễn đoạn nhỏ nhất thỏa mãn điều kiện.

## 2. Ý tưởng & Cấu trúc dữ liệu
Nếu ở mỗi thời điểm ta chọn đúng 1 phần tử từ mỗi danh sách (tổng cộng $M$ phần tử), thì đoạn nhỏ nhất bao phủ $M$ phần tử này chính là $[minVal, maxVal]$.
Ta dùng một **Min-Heap** kích thước $M$ kết hợp với biến `currentMax`:
- Min-Heap luôn cung cấp phần tử nhỏ nhất hiện tại `currentMin` trong $M$ phần tử đang được chọn, còn `currentMax` giữ phần tử lớn nhất trong $M$ phần tử đó.
- Để có cơ hội thu hẹp khoảng $[currentMin, currentMax]$, cách duy nhất là tăng `currentMin` lên bằng cách thay thế phần tử ở đỉnh Min-Heap bằng phần tử kế tiếp trong cùng danh sách của nó. Quá trình dừng lại ngay khi có một danh sách bị duyệt hết.

## 3. Các bước thực hiện giải thuật
1. **Bước 1:** Khởi tạo Min-Heap và biến `currentMax`. Đưa phần tử đầu tiên của tất cả $M$ danh sách vào Min-Heap đồng thời cập nhật `currentMax` lớn nhất. (Nếu có danh sách rỗng thì không tồn tại đoạn hợp lệ).
2. **Bước 2:** Gán đoạn tốt nhất ban đầu `bestLow = minHeap.top().value`, `bestHigh = currentMax`.
3. **Bước 3:** Lặp vô hạn cho đến khi dừng:
   - Lấy phần tử nhỏ nhất `top` ra khỏi Min-Heap (`currentMin = top.value`).
   - So sánh độ dài `currentMax - currentMin` với `bestHigh - bestLow` (dùng kiểu `long long` để tránh tràn số); cập nhật `bestLow`, `bestHigh` nếu tìm được đoạn ngắn hơn (hoặc bằng nhưng `currentMin < bestLow`).
   - Nếu danh sách `top.listIdx` đã hết phần tử kế tiếp (`top.elemIdx + 1 >= lists[top.listIdx].size()`), thoát vòng lặp vì không thể duy trì đủ đại diện của mọi danh sách nữa.
   - Đẩy phần tử kế tiếp `nextVal` vào Min-Heap và cập nhật `currentMax = max(currentMax, nextVal)`.
4. **Bước 4:** Trả về cặp `(bestLow, bestHigh)`.

## 4. Phân tích độ phức tạp
- **Độ phức tạp thời gian:** $O(N \log M)$, với $N$ là tổng số phần tử của cả $M$ danh sách. Mỗi phần tử được đưa vào và rút khỏi Min-Heap kích thước $M$ tối đa một lần.
- **Độ phức tạp không gian:** $O(M)$ cho Min-Heap và các biến theo dõi đoạn tốt nhất.

## 5. Test Cases (Input & Output)
| STT | Mô tả | Input | Output mong đợi |
| --- | --- | --- | --- |
| 1 | 4 danh sách độ dài khác nhau | `[[3, 6, 8, 10, 15], [1, 5, 12], [4, 8, 15, 16], [2, 6]]` | `[4, 6]` |
| 2 | 3 danh sách kinh điển | `[[4, 10, 15, 24, 26], [0, 9, 12, 20], [5, 18, 22, 30]]` | `[20, 24]` |
| 3 | Danh sách có số âm (và kiểm tra các danh sách 1 phần tử bằng nhau) | `[[-10, -2, 5], [-4, 1], [-3, 8]]` | `[-4, -2]` |

## 6. Hướng dẫn biên dịch và chạy
~~~bash
g++ -std=c++11 -O2 -Wall main.cpp -o main
./main
~~~
