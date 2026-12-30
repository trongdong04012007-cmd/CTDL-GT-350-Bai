# Bài 328: Find K’th smallest element in an array (Tìm phần tử nhỏ thứ K trong mảng)

- **Tuần:** Tuần 11 — Heap (Array, Heap)
- **Thư mục:** `_328_find_kth_smallest_element_in_an_array_tuan_11_`
- **Ngôn ngữ:** C++ (chuẩn C++11)

## 1. Mô tả bài toán
Cho một mảng số nguyên chưa sắp xếp gồm $N$ phần tử và một số nguyên dương $K$ ($1 \le K \le N$). Yêu cầu tìm phần tử nhỏ thứ $K$ trong mảng (tính theo thứ tự tăng dần có tính lặp, tức là phần tử tại chỉ số $K - 1$ nếu mảng được sắp xếp tăng dần).

- **Input:** Mảng số nguyên `arr` có $N$ phần tử và số nguyên $K$.
- **Output:** Một số nguyên là giá trị nhỏ thứ $K$ trong mảng.

## 2. Ý tưởng & Cấu trúc dữ liệu
Để giải bài toán bằng **Heap** với bộ nhớ phụ chỉ $O(K)$, ta dùng một **Max-Heap** (`std::priority_queue<int>`) có kích thước cố định bằng $K$:
- Max-Heap sẽ luôn lưu $K$ phần tử nhỏ nhất trong số các phần tử đã duyệt qua.
- Đỉnh của Max-Heap (`maxHeap.top()`) chính là phần tử lớn nhất trong nhóm $K$ phần tử nhỏ nhất đó.
- Khi gặp một phần tử mới nhỏ hơn đỉnh Heap, ta loại bỏ đỉnh cũ và đưa phần tử mới vào. Sau khi duyệt hết mảng, đỉnh của Max-Heap chính là phần tử nhỏ thứ $K$ của toàn mảng.

## 3. Các bước thực hiện giải thuật
1. **Bước 1:** Kiểm tra điều kiện hợp lệ $1 \le K \le N$ và khởi tạo một Max-Heap rỗng `maxHeap`.
2. **Bước 2:** Đẩy $K$ phần tử đầu tiên của mảng `arr[0..K-1]` vào `maxHeap`.
3. **Bước 3:** Duyệt các phần tử còn lại từ chỉ số $i = K$ đến $N - 1$:
   - Nếu `arr[i] < maxHeap.top()`, thực hiện `maxHeap.pop()` và `maxHeap.push(arr[i])`.
4. **Bước 4:** Trả về giá trị tại đỉnh `maxHeap.top()`.

## 4. Phân tích độ phức tạp
- **Độ phức tạp thời gian:** $O(N \log K)$. Khởi tạo Heap với $K$ phần tử mất $O(K \log K)$, sau đó tối đa $N - K$ lần cập nhật Heap, mỗi lần tốn $O(\log K)$. Khi $K$ nhỏ hơn nhiều so với $N$, cách này nhanh hơn sắp xếp toàn bộ mảng $O(N \log N)$.
- **Độ phức tạp không gian:** $O(K)$ để duy trì Max-Heap có tối đa $K$ phần tử.

## 5. Test Cases (Input & Output)
| STT | Mô tả | Input | Output mong đợi |
| --- | --- | --- | --- |
| 1 | Mảng cơ bản gồm các số dương phân biệt | `arr = [7, 4, 6, 3, 9, 1]`, `K = 3` | `4` |
| 2 | Mảng chứa số âm, số 0 và phần tử trùng lặp | `arr = [-5, -1, 0, -5, 3, 2]`, `K = 2` | `-5` |
| 3 | Trường hợp biên `K = N` (và kiểm tra mảng 1 phần tử `K = 1`) | `arr = [5, 2, 8, 1]`, `K = 4` | `8` |

## 6. Hướng dẫn biên dịch và chạy
~~~bash
g++ -std=c++11 -O2 -Wall main.cpp -o main
./main
~~~
