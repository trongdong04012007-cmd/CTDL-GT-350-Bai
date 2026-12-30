# Bài 095: Find all N-digit binary numbers with k-bits set where k ranges from 1 to N (Tìm tất cả số nhị phân N chữ số có k bit 1 với k từ 1 đến N)

- **Tuần:** Tuần 2 — String
- **Thư mục:** `_095_find_all_n_digit_binary_numbers_with_k_bits_set_where_k_tuan_2_`
- **Ngôn ngữ:** C++ (chuẩn C++11)

## 1. Mô tả bài toán
Cho một số nguyên dương $N$. Hãy tìm và liệt kê tất cả các số nhị phân có độ dài $N$ (cho phép có số `0` ở đầu) sao cho số lượng bit `1` đúng bằng $k$, với $k$ chạy từ $1$ đến $N$.
- **Input:** Một số nguyên $N$.
- **Output:** Danh sách các chuỗi nhị phân độ dài $N$ được gom nhóm theo từng giá trị $k \in [1, N]$, các chuỗi trong mỗi nhóm sắp xếp theo thứ tự từ điển tăng dần. Nếu $N \le 0$, trả về danh sách rỗng.

## 2. Ý tưởng & Cấu trúc dữ liệu
Thay vì sinh toàn bộ $2^N$ chuỗi rồi lọc lại, ta dùng kỹ thuật **Quay lui có cắt tỉa (Backtracking with Pruning)** cho từng giá trị $k \in [1, N]$:
- Ở mỗi vị trí `pos` từ `0` đến `N - 1`, ta duy trì số lượng bit `1` đã đặt là `ones`.
- Nếu `ones > k` hoặc số vị trí còn lại `N - pos` không đủ để đặt thêm `k - ones` bit `1`, ta dừng nhánh đệ quy ngay lập tức.
- Luôn thử ký tự `'0'` trước rồi mới đến `'1'` để kết quả tự động có thứ tự từ điển tăng dần mà không cần sắp xếp lại.
- **Cấu trúc dữ liệu:** `std::string` để lưu chuỗi nhị phân đang xây dựng và `std::vector<std::vector<std::string>>` để lưu kết quả theo từng nhóm $k$.

## 3. Các bước thực hiện giải thuật
1. **Bước 1:** Kiểm tra điều kiện biên: nếu $N \le 0$, trả về danh sách rỗng.
2. **Bước 2:** Khởi tạo chuỗi `current` độ dài $N$ gồm toàn ký tự `'0'`.
3. **Bước 3:** Duyệt $k$ từ $1$ đến $N$. Với mỗi $k$, khởi tạo danh sách `group` rỗng và gọi hàm đệ quy `generateKSetBits(N, k, 0, 0, current, group)`.
4. **Bước 4:** Trong hàm đệ quy:
   - Kiểm tra điều kiện cắt tỉa: nếu `ones > k` hoặc `ones + (N - pos) < k` thì quay lui.
   - Nếu `pos == N`, thêm `current` vào `group` và kết thúc nhánh.
   - Gán `current[pos] = '0'` và đệ quy sang `pos + 1` với `ones` giữ nguyên.
   - Nếu `ones < k`, gán `current[pos] = '1'` và đệ quy sang `pos + 1` với `ones + 1`.
5. **Bước 5:** Thêm `group` vào kết quả chung và trả về sau khi kết thúc vòng lặp $k$.

## 4. Phân tích độ phức tạp
- **Độ phức tạp thời gian:** $O(N \cdot 2^N)$ trong trường hợp tổng quát, vì tổng số chuỗi hợp lệ sinh ra qua mọi $k \in [1, N]$ là $\sum_{k=1}^{N} \binom{N}{k} = 2^N - 1$, và mỗi chuỗi tốn tối đa $O(N)$ để sao chép vào kết quả.
- **Độ phức tạp không gian:** $O(N \cdot 2^N)$ để lưu toàn bộ các chuỗi kết quả; không gian ngăn xếp đệ quy là $O(N)$.

## 5. Test Cases (Input & Output)
| STT | Mô tả | Input | Output mong đợi |
| --- | --- | --- | --- |
| 1 | Trường hợp cơ bản ($N = 3$) | `N = 3` | `k=1: [001, 010, 100] \| k=2: [011, 101, 110] \| k=3: [111]` |
| 2 | Trường hợp nhỏ nhất ($N = 1$) | `N = 1` | `k=1: [1]` |
| 3 | Trường hợp biên ($N = 0$) | `N = 0` | `(empty)` |
| 4 | Trường hợp cơ bản ($N = 2$) | `N = 2` | `k=1: [01, 10] \| k=2: [11]` |

## 6. Hướng dẫn biên dịch và chạy
~~~bash
g++ -std=c++11 -O2 -Wall main.cpp -o main
./main
~~~
