# Bài 331: External merge sort (Sắp xếp trộn ngoài)

- **Tuần:** Tuần 11 — Heap (Array, Heap, Sorting)
- **Thư mục:** `_331_external_merge_sort_tuan_11_`
- **Ngôn ngữ:** C++ (chuẩn C++11)

## 1. Mô tả bài toán
**External Merge Sort** là thuật toán sắp xếp dữ liệu có kích thước lớn ($N$ phần tử) vượt quá dung lượng bộ nhớ chính (RAM chỉ chứa tối đa $B$ phần tử cùng lúc, với $B \ge 2$). Dữ liệu được chia nhỏ thành các đoạn (*runs*), sắp xếp từng đoạn trong RAM rồi lưu ra bộ nhớ ngoài, sau đó trộn chúng lại bằng thuật toán trộn $K$-đường sử dụng Min-Heap.

- **Input:** Mảng dữ liệu `input` gồm $N$ số nguyên và giới hạn bộ nhớ `ramCapacity` ($B$).
- **Output:** Mảng gồm $N$ phần tử đã được sắp xếp tăng dần.

## 2. Ý tưởng & Cấu trúc dữ liệu
Thuật toán gồm 2 pha rõ rệt (được mô phỏng an toàn không tạo tệp rác trên ổ đĩa):
1. **Pha tạo Run (Run Generation):** Chia dữ liệu đầu vào thành các khối có tối đa $B$ phần tử, nạp từng khối vào RAM, sắp xếp tăng dần bằng `std::sort` và ghi thành các run độc lập.
2. **Pha trộn $K$-đường (Multi-pass K-way Merge):** Do số lượng run có thể lớn hơn $B$, ta thực hiện nhiều lượt trộn. Ở mỗi lượt, nhóm tối đa $K = B$ run lại và dùng **Min-Heap** kích thước $K$ để trộn thành một run lớn hơn cho tới khi chỉ còn đúng 1 run duy nhất.

## 3. Các bước thực hiện giải thuật
1. **Bước 1:** Nếu số phần tử $\le 1$, trả về ngay mảng đầu vào. Chuẩn hóa giới hạn bộ nhớ `chunkLimit = max(2, ramCapacity)`.
2. **Bước 2 (Pha 1):** Cắt mảng `input` thành các đoạn `chunk` dài tối đa `chunkLimit`, gọi `std::sort` trên từng đoạn rồi lưu vào danh sách `runs`.
3. **Bước 3 (Pha 2):** Lặp khi `runs.size() > 1`:
   - Gom các run thành từng nhóm kích thước tối đa `kWays = chunkLimit`.
   - Với mỗi nhóm `[startRun, endRun)`, nạp phần tử đầu tiên của từng run vào Min-Heap (`HeapNode(value, runIdx, elemIdx)`).
   - Lần lượt rút phần tử nhỏ nhất ở đỉnh Min-Heap đưa vào run hợp nhất và nạp phần tử kế tiếp của cùng run đó vào Heap.
   - Thay thế `runs` bằng tập các run mới vừa trộn.
4. **Bước 4:** Khi chỉ còn 1 run duy nhất `runs[0]`, trả về kết quả.

## 4. Phân tích độ phức tạp
- **Độ phức tạp thời gian:** $O(N \log N)$. Pha 1 sắp xếp $\lceil N / B \rceil$ khối mất $O(N \log B)$. Pha 2 thực hiện $\lceil \log_K(N / B) \rceil$ lượt trộn, mỗi lượt xử lý $N$ phần tử qua Min-Heap kích thước $K$ mất $O(N \log K)$, tổng cộng là $O(N \log N)$ (với $K = B$).
- **Độ phức tạp không gian:** Tại thời điểm xử lý trong RAM, Pha 1 chỉ giữ tối đa $O(B)$ phần tử và Pha 2 chỉ giữ tối đa $O(K) = O(B)$ phần tử trong Min-Heap (bộ nhớ lưu các run mô phỏng bộ nhớ ngoài tốn $O(N)$).

## 5. Test Cases (Input & Output)
| STT | Mô tả | Input | Output mong đợi |
| --- | --- | --- | --- |
| 1 | 12 phần tử với `ramCapacity = 3` (trộn nhiều lượt) | `[35, 12, 43, 8, 51, 20, 3, 29, 17, 40, 6, 25]`, `B = 3` | `[3, 6, 8, 12, 17, 20, 25, 29, 35, 40, 43, 51]` |
| 2 | Có số âm, số 0 và trùng lặp với `ramCapacity = 4` | `[9, 9, -3, 5, -3, 0, -10, 4, 4, 1]`, `B = 4` | `[-10, -3, -3, 0, 1, 4, 4, 5, 9, 9]` |
| 3 | Trường hợp `ramCapacity >= N` (và kiểm tra rỗng / 1 phần tử) | `[4, 2, 7, 1]`, `B = 10` | `[1, 2, 4, 7]` |

## 6. Hướng dẫn biên dịch và chạy
~~~bash
g++ -std=c++11 -O2 -Wall main.cpp -o main
./main
~~~
