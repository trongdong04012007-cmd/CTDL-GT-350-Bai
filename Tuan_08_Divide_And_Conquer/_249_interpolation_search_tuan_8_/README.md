# Bài 249: Interpolation search (Tìm kiếm nội suy)

- **Tuần:** Tuần 8 — Divide & Conquer
- **Thư mục:** `_249_interpolation_search_tuan_8_`
- **Ngôn ngữ:** C++ (chuẩn C++11)

## 1. Mô tả bài toán
Cho một mảng số nguyên `arr` gồm $n$ phần tử đã được sắp xếp theo thứ tự tăng dần và một giá trị `target`. Hãy cài đặt thuật toán **Tìm kiếm nội suy (Interpolation Search)** để trả về chỉ số của `target` trong mảng, hoặc `-1` nếu không tồn tại.

- **Đầu vào (Input):** Mảng đã sắp xếp `arr` và số nguyên `target`.
- **Đầu ra (Output):** Chỉ số của `target` trong `arr`, hoặc `-1` nếu không tìm thấy.

## 2. Ý tưởng & Cấu trúc dữ liệu
- **Cấu trúc dữ liệu:** `std::vector<int>` lưu trữ mảng đã sắp xếp.
- **Ý tưởng:** Thay vì luôn chia đôi ở vị trí chính giữa như tìm kiếm nhị phân, tìm kiếm nội suy ước lượng vị trí xuất hiện có khả năng cao nhất của `target` dựa trên giá trị tại hai đầu đoạn `[low, high]` theo công thức nội suy tuyến tính:
  $$pos = low + \left\lfloor \frac{(target - arr[low]) \times (high - low)}{arr[high] - arr[low]} \right\rfloor$$
  Khi dữ liệu phân bố đều (uniformly distributed), điểm dò `pos` sẽ tiến rất sát (hoặc trúng ngay) vị trí của `target`. Cần dùng kiểu `long long` khi nhân để tránh tràn số và xử lý trường hợp `arr[low] == arr[high]` để tránh lỗi chia cho `0`.

## 3. Các bước thực hiện giải thuật
1. **Bước 1:** Khởi tạo `low = 0` và `high = n - 1`.
2. **Bước 2:** Lặp trong khi `low <= high` và `target` nằm trong đoạn giá trị `[arr[low], arr[high]]`:
   - Nếu `arr[low] == arr[high]`: nếu `arr[low] == target` trả về `low`, ngược lại trả về `-1`.
   - Tính chỉ số ước lượng `pos` bằng công thức nội suy tuyến tính (ép kiểu `long long` ở phép nhân).
   - Nếu `arr[pos] == target`, trả về `pos`.
   - Nếu `arr[pos] < target`, cập nhật `low = pos + 1`.
   - Ngược lại (`arr[pos] > target`), cập nhật `high = pos - 1`.
3. **Bước 3:** Trả về `-1` nếu thoát khỏi vòng lặp mà chưa tìm thấy.

## 4. Phân tích độ phức tạp
- **Độ phức tạp thời gian:**
  - Trung bình (khi các phần tử phân bố đều): $O(\log(\log n))$.
  - Trường hợp xấu nhất (phần tử tăng theo hàm mũ / phân bố rất lệch): $O(n)$.
- **Độ phức tạp không gian:** $O(1)$ do chỉ dùng các biến chỉ số phụ.

## 5. Test Cases (Input & Output)
| STT | Mô tả | Input | Output mong đợi |
| --- | --- | --- | --- |
| 1 | Mảng phân bố đều | `arr = [10, 20, 30, 40, 50, 60, 70, 80, 90], target = 70` | `6` |
| 2 | Mảng phân bố không đều, có số âm | `arr = [-50, -10, 0, 1, 2, 100, 500, 1000], target = 100` | `5` |
| 3 | Giá trị không tồn tại trong mảng | `arr = [-50, -10, 0, 1, 2, 100, 500, 1000], target = 250` | `-1` |
| 4 | Mảng rỗng | `arr = [], target = 10` | `-1` |
| 5 | Mảng 1 phần tử (tìm thấy) | `arr = [15], target = 15` | `0` |
| 6 | Mảng 1 phần tử (không tìm thấy) | `arr = [15], target = 20` | `-1` |
| 7 | Mảng có các phần tử bằng nhau (tìm thấy) | `arr = [5, 5, 5, 5], target = 5` | `0` |
| 8 | Mảng có các phần tử bằng nhau (không tìm thấy) | `arr = [5, 5, 5, 5], target = 6` | `-1` |

## 6. Hướng dẫn biên dịch và chạy
~~~bash
g++ -std=c++11 -O2 -Wall main.cpp -o main
./main
~~~
