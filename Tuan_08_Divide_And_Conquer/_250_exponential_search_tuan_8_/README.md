# Bài 250: Exponential search (Tìm kiếm lũy thừa)

- **Tuần:** Tuần 8 — Divide & Conquer
- **Thư mục:** `_250_exponential_search_tuan_8_`
- **Ngôn ngữ:** C++ (chuẩn C++11)

## 1. Mô tả bài toán
Cho một mảng số nguyên `arr` gồm $n$ phần tử đã được sắp xếp tăng dần và một giá trị `target`. Hãy cài đặt thuật toán **Tìm kiếm lũy thừa (Exponential Search)** để tìm vị trí của `target` trong mảng, hoặc trả về `-1` nếu không tìm thấy.

- **Đầu vào (Input):** Mảng đã sắp xếp `arr` và số nguyên `target`.
- **Đầu ra (Output):** Chỉ số của `target` trong `arr`, hoặc `-1` nếu không tồn tại.

## 2. Ý tưởng & Cấu trúc dữ liệu
- **Cấu trúc dữ liệu:** `std::vector<int>` lưu trữ mảng đã sắp xếp.
- **Ý tưởng:** Exponential Search gồm 2 giai đoạn chính:
  1. **Tìm khoảng chứa `target`:** Bắt đầu từ chỉ số `bound = 1`, liên tục nhân đôi (`bound *= 2`) cho đến khi `bound >= n` hoặc `arr[bound] >= target`. Lúc này, nếu `target` tồn tại trong mảng thì nó chắc chắn nằm trong đoạn `[bound / 2, min(bound, n - 1)]`.
  2. **Tìm kiếm nhị phân trên khoảng đã khoanh vùng:** Thực hiện Binary Search trên đoạn nhỏ `[bound / 2, min(bound, n - 1)]`.
  Cách tiếp cận này đặc biệt hiệu quả với mảng có kích thước vô hạn (unbounded) hoặc khi phần tử cần tìm nằm gần đầu mảng.

## 3. Các bước thực hiện giải thuật
1. **Bước 1:** Nếu mảng rỗng ($n = 0$), trả về `-1`. Nếu `arr[0] == target`, trả về `0`.
2. **Bước 2:** Khởi tạo `bound = 1`. Trong khi `bound < n` và `arr[bound] < target`, tăng `bound = bound * 2`.
3. **Bước 3:** Gọi tìm kiếm nhị phân (`binarySearchRange`) trên đoạn `[bound / 2, min(bound, n - 1)]` để tìm `target` và trả về kết quả.

## 4. Phân tích độ phức tạp
- **Độ phức tạp thời gian:** $O(\log i)$ với $i$ là vị trí của `target` (hoặc vị trí mà phần tử lớn hơn `target` đầu tiên xuất hiện). Bước nhân đôi tốn $O(\log i)$ và bước tìm kiếm nhị phân trên đoạn dài $i/2$ cũng tốn $O(\log i)$. Trong trường hợp xấu nhất, độ phức tạp là $O(\log n)$.
- **Độ phức tạp không gian:** $O(1)$ với cài đặt tìm kiếm nhị phân dạng lặp.

## 5. Test Cases (Input & Output)
| STT | Mô tả | Input | Output mong đợi |
| --- | --- | --- | --- |
| 1 | Phần tử nằm gần cuối mảng | `arr = [2, 3, 4, 10, 40, 55, 70, 90], target = 55` | `5` |
| 2 | Phần tử ở đầu mảng (index 0) | `arr = [2, 3, 4, 10, 40, 55, 70, 90], target = 2` | `0` |
| 3 | Mảng có số âm, không tìm thấy | `arr = [-15, -8, -1, 0, 5, 12, 30], target = 6` | `-1` |
| 4 | Mảng rỗng | `arr = [], target = 5` | `-1` |
| 5 | Mảng 1 phần tử (tìm thấy) | `arr = [100], target = 100` | `0` |
| 6 | Mảng 1 phần tử (không tìm thấy) | `arr = [100], target = 50` | `-1` |

## 6. Hướng dẫn biên dịch và chạy
~~~bash
g++ -std=c++11 -O2 -Wall main.cpp -o main
./main
~~~
