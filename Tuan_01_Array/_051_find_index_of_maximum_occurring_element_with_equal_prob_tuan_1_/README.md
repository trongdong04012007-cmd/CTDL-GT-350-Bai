# Bài 051: Find Index of Maximum Occurring Element with Equal Probability (Tìm chỉ số của phần tử xuất hiện nhiều nhất với xác suất đồng đều)

- **Tuần:** Tuần 1 — Array
- **Thư mục:** `_051_find_index_of_maximum_occurring_element_with_equal_prob_tuan_1_`
- **Ngôn ngữ:** C++ (chuẩn C++11)

## 1. Mô tả bài toán
Cho một mảng số nguyên `nums`. Hãy chọn và trả về một chỉ số bất kỳ của phần tử xuất hiện nhiều lần nhất trong mảng sao cho mọi vị trí của phần tử đó đều có **xác suất được chọn như nhau**.

- **Đầu vào (Input):** Mảng số nguyên `nums`.
- **Đầu ra (Output):** Một chỉ số `i` của phần tử có tần suất cao nhất (xác suất đồng đều $1 / \text{maxFreq}$ giữa các vị trí của phần tử đó), hoặc `-1` nếu mảng rỗng.

## 2. Ý tưởng & Cấu trúc dữ liệu
Ta kết hợp **Bảng băm (`std::unordered_map<int, int>`)** với bộ sinh số ngẫu nhiên chuẩn C++11 (**`std::mt19937`** và **`std::uniform_int_distribution<int>`**):
- Đầu tiên, đếm tần suất mọi phần tử để tìm ra giá trị `maxElem` có tần suất lớn nhất `maxFreq`.
- Sau đó, sinh một số nguyên ngẫu nhiên đều $k \in [1, \text{maxFreq}]$ và duyệt lại mảng để trả về chỉ số của lần xuất hiện thứ $k$ của `maxElem`. Vì mỗi $k$ có xác suất xuất hiện đúng bằng $1 / \text{maxFreq}$, mọi chỉ số hợp lệ đều có xác suất được chọn hoàn toàn bình đẳng.

## 3. Các bước thực hiện giải thuật
1. **Bước 1:** Nếu mảng rỗng, trả về `-1`.
2. **Bước 2:** Duyệt mảng để thống kê tần suất vào `freq`.
3. **Bước 3:** Tìm phần tử `maxElem` có tần suất `maxFreq` lớn nhất.
4. **Bước 4:** Sinh ngẫu nhiên đều số nguyên `k` trong đoạn `[1, maxFreq]` bằng `std::uniform_int_distribution<int>`.
5. **Bước 5:** Duyệt mảng từ đầu, đếm các lần gặp `maxElem` cho đến khi `k` giảm về `0` thì trả về chỉ số hiện tại.

## 4. Phân tích độ phức tạp
- **Độ phức tạp thời gian:** $O(n)$ trung bình (gồm 2 lượt duyệt tuyến tính và thao tác tra cứu bảng băm $O(1)$ trung bình).
- **Độ phức tạp không gian:** $O(n)$ cho bảng băm `freq` lưu tần suất các phần tử phân biệt.

## 5. Test Cases (Input & Output)
| STT | Mô tả | Input | Output mong đợi |
| --- | --- | --- | --- |
| 1 | Kiểm tra phân phối đều (10.000 lần) | `[4, 3, 6, 8, 4, 6, 2, 4, 5, 9, 7, 4]` | Chỉ số thuộc `{0, 4, 7, 11}`, mỗi vị trí ~25% (~2500 lần) |
| 2 | Mảng 1 phần tử | `[99]` | `0` |
| 3 | Tất cả phần tử giống nhau (3.000 lần) | `[-5, -5, -5]` | Chỉ số thuộc `{0, 1, 2}`, mỗi vị trí ~33.3% (~1000 lần) |
| 4 | Mảng rỗng | `[]` | `-1` |

## 6. Hướng dẫn biên dịch và chạy
~~~bash
g++ -std=c++11 -O2 -Wall main.cpp -o main
./main
~~~
