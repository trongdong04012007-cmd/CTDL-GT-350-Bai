# Bài 030: Length of longest continuous sequence with same sum in given binary arrays (Độ dài dãy liên tiếp dài nhất có cùng tổng trong hai mảng nhị phân)

- **Tuần:** Tuần 1 — Array
- **Thư mục:** `_030_length_of_longest_continuous_sequence_with_same_sum_in_tuan_1_`
- **Ngôn ngữ:** C++ (chuẩn C++11)

## 1. Mô tả bài toán
Cho hai mảng nhị phân (chỉ gồm `0` và `1`) `X` và `Y` có cùng độ dài $n$. Hãy tìm độ dài lớn nhất của một đoạn chỉ số liên tiếp $[i, j]$ ($0 \le i \le j < n$) sao cho tổng các phần tử trên đoạn đó của hai mảng bằng nhau:
$$\sum_{k=i}^{j} X[k] = \sum_{k=i}^{j} Y[k]$$

- **Đầu vào:** Hai mảng nhị phân `X` và `Y`.
- **Đầu ra:** Một số nguyên là độ dài của đoạn con liên tiếp dài nhất thỏa mãn điều kiện (trả về `0` nếu không tồn tại hoặc mảng rỗng).

## 2. Ý tưởng & Cấu trúc dữ liệu
- Điều kiện $\sum_{k=i}^{j} X[k] = \sum_{k=i}^{j} Y[k]$ tương đương với $\sum_{k=i}^{j} (X[k] - Y[k]) = 0$.
- Gọi $D[t] = \sum_{k=0}^{t} X[k] - \sum_{k=0}^{t} Y[k]$ là hiệu tổng tiền tố tại chỉ số $t$ (quy ước $D[-1] = 0$). Nếu tại hai vị trí $p < i$ có $D[p] = D[i]$, thì tổng hiệu trên đoạn $[p + 1, i]$ bằng $0$, tức đoạn $[p + 1, i]$ có cùng tổng trên cả hai mảng và độ dài là $i - p$.
- Để đạt độ dài lớn nhất, ta chỉ cần lưu **chỉ số xuất hiện đầu tiên** của mỗi giá trị hiệu `diff` trong bảng băm.
- **Cấu trúc dữ liệu:** Bảng băm `std::unordered_map<int, int>` ánh xạ `diff -> chỉ số xuất hiện đầu tiên`.

## 3. Các bước thực hiện giải thuật
1. **Bước 1:** Xác định $n = \min(|X|, |Y|)$; nếu $n = 0$, trả về `0`.
2. **Bước 2:** Khởi tạo `firstSeen[0] = -1`, các biến `sumX = 0`, `sumY = 0`, `maxLen = 0`.
3. **Bước 3:** Duyệt `i` từ `0` đến `n - 1`:
   - Cộng dồn `sumX += x[i]` và `sumY += y[i]`.
   - Tính `diff = sumX - sumY`.
4. **Bước 4:** Kiểm tra `diff` đã có trong `firstSeen` hay chưa:
   - Nếu đã tồn tại ở vị trí `firstSeen[diff]`, cập nhật `maxLen = max(maxLen, i - firstSeen[diff])`.
   - Nếu chưa tồn tại, lưu `firstSeen[diff] = i`.
5. **Bước 5:** Trả về `maxLen`.

## 4. Phân tích độ phức tạp
- **Độ phức tạp thời gian:** $O(n)$ trung bình — Duyệt qua hai mảng đúng một lần, mỗi thao tác tra cứu/chèn trên `std::unordered_map` tốn $O(1)$ trung bình.
- **Độ phức tạp không gian:** $O(n)$ — Bảng băm lưu tối đa $n + 1$ giá trị hiệu `diff` phân biệt (nằm trong đoạn $[-n, n]$).

## 5. Test Cases (Input & Output)
| STT | Mô tả | Input | Output mong đợi |
| --- | --- | --- | --- |
| 1 | Trường hợp cơ bản có đoạn chung dài nhất độ dài 5 | `X = [0, 0, 1, 1, 1, 1]`, `Y = [0, 1, 1, 0, 1, 0]` | `5` |
| 2 | Toàn bộ hai mảng tạo thành một đoạn có tổng bằng nhau | `X = [0, 1, 0, 1]`, `Y = [1, 0, 1, 0]` | `4` |
| 3 | Trường hợp biên (không có đoạn nào cùng tổng) | `X = [1, 1, 1]`, `Y = [0, 0, 0]` | `0` |

## 6. Hướng dẫn biên dịch và chạy
~~~bash
g++ -std=c++11 -O2 -Wall main.cpp -o main
./main
~~~
