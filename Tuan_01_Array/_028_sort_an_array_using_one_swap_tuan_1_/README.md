# Bài 028: Sort an array using one swap (Sắp xếp mảng bằng tối đa một phép hoán đổi)

- **Tuần:** Tuần 1 — Array
- **Thư mục:** `_028_sort_an_array_using_one_swap_tuan_1_`
- **Ngôn ngữ:** C++ (chuẩn C++11)

## 1. Mô tả bài toán
Cho một mảng số nguyên `arr` có kích thước `n`, trong đó hầu hết các phần tử đã được sắp xếp theo thứ tự không giảm ngoại trừ tối đa hai phần tử bị hoán đổi vị trí cho nhau. Hãy sắp xếp lại mảng trong thời gian tuyến tính $O(n)$ chỉ bằng tối đa một phép hoán đổi (`swap`), kể cả trong trường hợp mảng có chứa phần tử trùng lặp.

- **Đầu vào (Input):** Mảng số nguyên `arr` kích thước `n`.
- **Đầu ra (Output):** Trả về `true` và mảng đã sắp xếp nếu có thể sắp xếp bằng tối đa 1 phép hoán đổi; trả về `false` (giữ nguyên mảng) nếu cần nhiều hơn 1 phép hoán đổi.

## 2. Ý tưởng & Cấu trúc dữ liệu
Nếu mảng đã sắp xếp có hai phần tử tại vị trí `p < q` bị đổi chỗ (`arr[p] > arr[q]`):
- Khi quét từ **trái sang phải**, nghịch thế đầu tiên `arr[x] > arr[x + 1]` giúp xác định vùng của phần tử lớn bị đưa lên trước. Nếu trước `x` có các phần tử bằng `arr[x]`, cần lùi `x` về vị trí đầu tiên của cụm giá trị bằng nhau đó.
- Khi quét từ **phải sang trái**, nghịch thế đầu tiên `arr[y] < arr[y - 1]` giúp xác định vùng của phần tử nhỏ bị đưa xuống sau. Nếu sau `y` có các phần tử bằng `arr[y]`, cần tiến `y` tới vị trí cuối cùng của cụm giá trị bằng nhau đó.
- Hoán đổi `arr[x]` và `arr[y]`, sau đó kiểm tra lại bằng `std::is_sorted` để đảm bảo mảng thực sự hợp lệ (loại trừ trường hợp mảng sai nhiều hơn một cặp).

**Cấu trúc dữ liệu:** Thao tác trực tiếp trên `std::vector<int>` đầu vào.

## 3. Các bước thực hiện giải thuật
1. **Bước 1:** Nếu `n <= 1`, mảng đã sắp xếp nên trả về `true`.
2. **Bước 2:** Duyệt `i` từ `0` đến `n - 2` tìm vị trí `x` đầu tiên thỏa `arr[x] > arr[x + 1]`. Nếu không tồn tại (`x == -1`), mảng đã sắp xếp sẵn, trả về `true`.
3. **Bước 3:** Lùi `x` sang trái chừng nào `x > 0` và `arr[x - 1] == arr[x]` để xử lý trường hợp có giá trị trùng lặp.
4. **Bước 4:** Duyệt `j` từ `n - 1` xuống `1` tìm vị trí `y` đầu tiên thỏa `arr[y] < arr[y - 1]`. Tiến `y` sang phải chừng nào `y + 1 < n` và `arr[y + 1] == arr[y]`.
5. **Bước 5:** Hoán đổi `arr[x]` và `arr[y]`. Kiểm tra `std::is_sorted(arr.begin(), arr.end())`: nếu đúng trả về `true`, ngược lại hoán đổi trả lại như cũ và trả về `false`.

## 4. Phân tích độ phức tạp
- **Độ phức tạp thời gian:** $O(n)$ — Chỉ thực hiện các lần quét tuyến tính trên mảng và không dùng vòng lặp lồng nhau.
- **Độ phức tạp không gian:** $O(1)$ — Sắp xếp tại chỗ (in-place), chỉ dùng vài biến chỉ số phụ trợ.

## 5. Test Cases (Input & Output)
| STT | Mô tả | Input | Output mong đợi |
| --- | --- | --- | --- |
| 1 | Hai phần tử không liền kề bị đổi chỗ | `[3, 8, 6, 7, 5, 9]` | `true`, `[3, 5, 6, 7, 8, 9]` |
| 2 | Hai phần tử liền kề bị đổi chỗ | `[3, 5, 7, 6, 8, 9]` | `true`, `[3, 5, 6, 7, 8, 9]` |
| 3 | Có phần tử trùng lặp (lùi/tiến con trỏ) | `[1, 5, 3, 3, 7]` | `true`, `[1, 3, 3, 5, 7]` |
| 4 | Phần tử nhỏ nhất đổi chỗ với cụm trùng | `[2, 2, 1, 2]` | `true`, `[1, 2, 2, 2]` |
| 5 | Mảng rỗng | `[]` | `true`, `[]` |
| 6 | Mảng có 1 phần tử | `[10]` | `true`, `[10]` |
| 7 | Mảng đã sắp xếp sẵn | `[1, 2, 3, 4]` | `true`, `[1, 2, 3, 4]` |
| 8 | Không thể sắp xếp chỉ với 1 swap | `[5, 4, 3, 2, 1]` | `false`, `[5, 4, 3, 2, 1]` |

## 6. Hướng dẫn biên dịch và chạy
~~~bash
g++ -std=c++11 -O2 -Wall main.cpp -o main
./main
~~~
