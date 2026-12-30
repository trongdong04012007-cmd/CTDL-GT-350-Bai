# Bài 040: Replace each element of the array by its corresponding rank in the array (Thay thế mỗi phần tử bằng thứ hạng tương ứng của nó trong mảng)

- **Tuần:** Tuần 1 — Array
- **Thư mục:** `_040_replace_each_element_of_the_array_by_its_corresponding_tuan_1_`
- **Ngôn ngữ:** C++ (chuẩn C++11)

## 1. Mô tả bài toán
Cho một mảng số nguyên `arr` gồm $n$ phần tử. Hãy thay thế mỗi phần tử bằng **thứ hạng (rank)** của nó trong mảng (bắt đầu từ 1 cho phần tử nhỏ nhất). Nếu nhiều phần tử có giá trị bằng nhau, chúng nhận **cùng một thứ hạng** (dense ranking).

- **Input:** Mảng số nguyên `arr` có $n$ phần tử.
- **Output:** Mảng mới sau khi thay thế từng phần tử bởi thứ hạng của nó (theo thứ tự vị trí ban đầu).

## 2. Ý tưởng & Cấu trúc dữ liệu
Để xác định nhanh thứ hạng của mọi phần tử mà vẫn giữ đúng vị trí gốc:
- Tạo một bản sao `sortedArr` của mảng ban đầu và sắp xếp tăng dần bằng `std::sort`.
- Dùng bảng băm `std::unordered_map<int, int>` (`rankMap`) để ánh xạ mỗi giá trị duy nhất trong `sortedArr` sang thứ hạng `1, 2, 3, ...`.
- Duyệt lại mảng gốc và thay thế từng `arr[i]` bằng `rankMap[arr[i]]` trong thời gian trung bình $O(1)$ mỗi phần tử.

## 3. Các bước thực hiện giải thuật
1. **Bước 1:** Nếu mảng `arr` rỗng, trả về mảng rỗng.
2. **Bước 2:** Sao chép `arr` sang `sortedArr` và sắp xếp `sortedArr` tăng dần.
3. **Bước 3:** Khởi tạo `rank = 1` và bảng băm `rankMap`. Duyệt `sortedArr` từ trái sang phải:
   - Nếu là phần tử đầu tiên (`i == 0`) hoặc khác phần tử đứng ngay trước (`sortedArr[i] != sortedArr[i - 1]`), gán `rankMap[sortedArr[i]] = rank` rồi tăng `rank` lên `1`.
4. **Bước 4:** Duyệt qua từng chỉ số `i` của `arr`, cập nhật `arr[i] = rankMap[arr[i]]`.
5. **Bước 5:** Trả về mảng kết quả.

## 4. Phân tích độ phức tạp
- **Độ phức tạp thời gian:** $O(n \log n)$ do bước sắp xếp bản sao `sortedArr`; việc gán nhãn và thay thế dùng `std::unordered_map` tốn trung bình $O(n)$.
- **Độ phức tạp không gian:** $O(n)$ cho mảng phụ `sortedArr` và bảng băm `rankMap`.

## 5. Test Cases (Input & Output)
| STT | Mô tả | Input | Output mong đợi |
| --- | --- | --- | --- |
| 1 | Mảng có các giá trị phân biệt | `arr = [10, 8, 15, 12, 6, 20, 1]` | `[4, 3, 6, 5, 2, 7, 1]` |
| 2 | Trường hợp biên mảng rỗng và mảng 1 phần tử | `[]` và `[-42]` | `[]` và `[1]` |
| 3 | Mảng có giá trị trùng lặp và số âm | `arr = [37, -12, 28, -12, 100, 56, 80, -30, 28]` | `[4, 2, 3, 2, 7, 5, 6, 1, 3]` |

## 6. Hướng dẫn biên dịch và chạy
~~~bash
g++ -std=c++11 -O2 -Wall main.cpp -o main
./main
~~~
