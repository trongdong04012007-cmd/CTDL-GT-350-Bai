# Bài 172: Decode the given sequence to construct minimum number without repeated digits (Giải mã chuỗi I/D để tạo số nhỏ nhất không lặp chữ số)

- **Tuần:** Tuần 5 — Stack
- **Thư mục:** `_172_decode_the_given_sequence_to_construct_minimum_number_w_tuan_5_`
- **Ngôn ngữ:** C++ (chuẩn C++11)

## 1. Mô tả bài toán
Cho một chuỗi độ dài $n$ (tối đa $8$) chỉ gồm hai ký tự `'I'` (*Increasing* — tăng) và `'D'` (*Decreasing* — giảm). Hãy giải mã chuỗi này để tạo thành **số nhỏ nhất** có độ dài $n + 1$ chỉ dùng các chữ số từ `1` đến `9` và **không có chữ số nào bị lặp lại**, sao cho tại vị trí `i`:
- Nếu `seq[i] == 'I'` thì `num[i] < num[i + 1]`.
- Nếu `seq[i] == 'D'` thì `num[i] > num[i + 1]`.

- **Đầu vào (Input):** Chuỗi `seq` gồm các ký tự `'I'` và `'D'`.
- **Đầu ra (Output):** Chuỗi số nhỏ nhất thỏa mãn điều kiện đề bài.

## 2. Ý tưởng & Cấu trúc dữ liệu
- Để số tạo thành là nhỏ nhất, ta cần ưu tiên dùng các chữ số nhỏ nhất có thể (`1, 2, ..., n + 1`) từ trái sang phải.
- Khi gặp ký tự `'I'`, ta có thể dùng ngay chữ số nhỏ nhất hiện có. Nhưng khi gặp một chuỗi các ký tự `'D'` liên tiếp, ta phải đảo ngược thứ tự các chữ số tương ứng để tạo dãy giảm dần.
- Cấu trúc dữ liệu **`std::stack<int>`** tự nhiên thực hiện thao tác đảo ngược (LIFO): ta cứ đẩy tuần tự các số `1, 2, ..., n + 1` vào stack; mỗi khi gặp `'I'` hoặc đi hết chuỗi, ta lấy toàn bộ các số đang nằm trong stack ra để nối vào kết quả.

## 3. Các bước thực hiện giải thuật
1. **Bước 1:** Khởi tạo chuỗi kết quả `result` rỗng và ngăn xếp `std::stack<int> st`.
2. **Bước 2:** Duyệt chỉ số `i` từ `0` đến `seq.size()` (bao gồm cả vị trí cuối `seq.size()`):
   - Đẩy giá trị `i + 1` vào `st`.
   - Nếu `i == seq.size()` hoặc `seq[i] == 'I'`:
     - Lặp khi `!st.empty()`: lấy phần tử đỉnh `st.top()`, chuyển thành ký tự chữ số nối vào `result`, rồi `st.pop()`.
3. **Bước 3:** Trả về chuỗi `result`.

## 4. Phân tích độ phức tạp
- **Độ phức tạp thời gian:** $O(n)$ với $n$ là độ dài chuỗi `seq`, vì mỗi chữ số từ `1` đến `n + 1` chỉ được đẩy vào và lấy ra khỏi stack đúng một lần.
- **Độ phức tạp không gian:** $O(n)$ cho ngăn xếp `st` (trong trường hợp xấu nhất chuỗi toàn `'D'`, stack chứa tối đa $n + 1$ phần tử).

## 5. Test Cases (Input & Output)
| STT | Mô tả | Input | Output mong đợi |
| --- | --- | --- | --- |
| 1 | Chuỗi hỗn hợp `'I'` và `'D'` | `"IIDDIDID"` | `"125437698"` |
| 2 | Chuỗi xen kẽ `'I'` và `'D'` | `"IDIDII"` | `"1325467"` |
| 3 | Chuỗi rỗng | `""` | `"1"` |
| 4 | Chuỗi toàn `'I'` | `"III"` | `"1234"` |
| 5 | Chuỗi toàn `'D'` | `"DDDD"` | `"54321"` |

## 6. Hướng dẫn biên dịch và chạy
~~~bash
g++ -std=c++11 -O2 -Wall main.cpp -o main
./main
~~~
