# Bài 246: Inversion Count of an array (Đếm số cặp nghịch thế trong mảng)

- **Tuần:** Tuần 8 — Divide & Conquer
- **Thư mục:** `_246_inversion_count_of_an_array_tuan_8_`
- **Ngôn ngữ:** C++ (chuẩn C++11)

## 1. Mô tả bài toán
Cho một mảng số nguyên `arr` gồm $N$ phần tử. Một cặp chỉ số `(i, j)` được gọi là một **cặp nghịch thế (inversion)** nếu thỏa mãn đồng thời `i < j` và `arr[i] > arr[j]`.

**Yêu cầu:**
- **Input:** Mảng số nguyên `arr` có $N$ phần tử.
- **Output:** Tổng số cặp nghịch thế trong mảng (kiểu `long long` để tránh tràn số với $N$ lớn).

## 2. Ý tưởng & Cấu trúc dữ liệu
- **Chia để trị dựa trên Merge Sort:** Thay vì duyệt hai vòng lặp lồng nhau mất $O(N^2)$, ta chia đôi mảng tại `mid`:
  - Tổng nghịch thế = (nghịch thế trong nửa trái) + (nghịch thế trong nửa phải) + (nghịch thế chéo giữa hai nửa).
- **Đếm nhanh khi trộn (Merge):** Hai nửa `[low .. mid]` và `[mid + 1 .. high]` đã được sắp xếp tăng dần. Khi trộn với con trỏ `i` (nửa trái) và `j` (nửa phải):
  - Nếu `arr[i] <= arr[j]`: không có nghịch thế mới.
  - Nếu `arr[i] > arr[j]`: vì nửa trái đã sắp xếp tăng dần, tất cả các phần tử từ `arr[i]` đến `arr[mid]` đều lớn hơn `arr[j]`, do đó đóng góp ngay `mid - i + 1` cặp nghịch thế.
- Dùng mảng phụ `temp` kích thước $N$ dùng chung cho toàn bộ quá trình đệ quy để tránh cấp phát lặp lại.

## 3. Các bước thực hiện giải thuật
1. **Bước 1 (Kiểm tra biên):** Nếu mảng có tối đa 1 phần tử, trả về `0`.
2. **Bước 2 (Chia mảng):** Tính `mid = low + (high - low) / 2`. Cộng dồn số nghịch thế từ lời gọi đệ quy cho `[low .. mid]` và `[mid + 1 .. high]`.
3. **Bước 3 (Trộn và đếm nghịch thế chéo):** Duyệt đồng thời `i` từ `low` và `j` từ `mid + 1`:
   - Nếu `arr[i] <= arr[j]`, chép `arr[i]` vào `temp` và tăng `i`.
   - Ngược lại, chép `arr[j]` vào `temp`, cộng `mid - i + 1` vào biến đếm `inversions`, và tăng `j`.
4. **Bước 4 (Sao chép phần còn lại):** Đưa nốt các phần tử còn sót của mỗi nửa vào `temp`, rồi chép đoạn `temp[low .. high]` ngược lại `arr[low .. high]`.
5. **Bước 5 (Trả kết quả):** Trả về tổng số nghịch thế kiểu `long long`.

## 4. Phân tích độ phức tạp
- **Độ phức tạp thời gian:** $O(N \log N)$ trong mọi trường hợp (giống Merge Sort).
- **Độ phức tạp không gian:** $O(N)$ cho mảng tạm `temp` và $O(\log N)$ cho ngăn xếp đệ quy.

## 5. Test Cases (Input & Output)
| STT | Mô tả | Input | Output mong đợi |
| --- | --- | --- | --- |
| 1 | Mảng cơ bản có 5 cặp nghịch thế | `[1, 9, 6, 4, 5]` | `5` |
| 2 | Mảng giảm dần hoàn toàn (số nghịch thế cực đại) | `[5, 4, 3, 2, 1]` | `10` |
| 3 | Mảng tăng dần, toàn giá trị bằng nhau, 1 phần tử và rỗng | `[1, 2, 3, 4, 5]`, `[2, 2, 2]`, `[10]`, `[]` | `0`, `0`, `0`, `0` |
| 4 | Mảng có số âm và phần tử trùng lặp | `[2, -1, 3, -1, 0]` | `5` |

## 6. Hướng dẫn biên dịch và chạy
~~~bash
g++ -std=c++11 -O2 -Wall main.cpp -o main
./main
~~~
