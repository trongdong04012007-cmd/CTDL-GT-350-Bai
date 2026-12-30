# Bài 019: Find subarray having given sum in given array of integers (Tìm mảng con có tổng bằng giá trị cho trước)

- **Tuần:** Tuần 1 — Array
- **Thư mục:** `_019_find_subarray_having_given_sum_in_given_array_of_intege_tuan_1_`
- **Ngôn ngữ:** C++ (chuẩn C++11)

## 1. Mô tả bài toán
Cho một mảng số nguyên `nums` (có thể chứa số dương, số âm và số `0`) và một số nguyên `target`.
- **Đầu vào (Input):** Mảng `nums` có $n$ phần tử và giá trị tổng mục tiêu `target`.
- **Đầu ra (Output):** Xác định xem có tồn tại mảng con liên tiếp (khác rỗng) có tổng bằng `target` hay không; nếu có, trả về cặp chỉ số `[startIdx, endIdx]` của mảng con đó (ngược lại trả về `found = false`, `[-1, -1]`).

## 2. Ý tưởng & Cấu trúc dữ liệu
Nếu mảng chỉ chứa số không âm, ta có thể dùng cửa sổ trượt với bộ nhớ $\mathcal{O}(1)$. Tuy nhiên, vì đề bài cho **mảng số nguyên tổng quát** (bao gồm số âm), tổng cửa sổ không còn đơn điệu khi mở rộng hay thu hẹp.
Giải pháp tối ưu tổng quát là kết hợp **Tổng tiền tố (Prefix Sum)** và **Bảng băm (`std::unordered_map<long long, int>`)**:
- Gọi $P[i]$ là tổng các phần tử từ chỉ số `0` đến `i`. Tổng của mảng con `[j + 1, i]` bằng $P[i] - P[j]$.
- Để $P[i] - P[j] = \text{target}$, ta cần tìm $P[j] = P[i] - \text{target}$ đã từng xuất hiện trước đó hay chưa.
- Khởi tạo trước ánh xạ `prefixFirstIndex[0] = -1` để xử lý trường hợp mảng con bắt đầu ngay từ chỉ số `0`.

## 3. Các bước thực hiện giải thuật
1. **Bước 1:** Khởi tạo bảng băm `prefixFirstIndex` với phần tử ban đầu `{0: -1}` và biến `currentSum = 0`.
2. **Bước 2:** Duyệt chỉ số `i` từ `0` đến `n - 1`:
   - Cộng dồn `currentSum += nums[i]`.
   - Tính `needed = currentSum - target`.
   - Kiểm tra xem `needed` có nằm trong `prefixFirstIndex` hay không. Nếu có tại chỉ số `j = prefixFirstIndex[needed]`, trả về ngay kết quả `found = true` cùng khoảng `[j + 1, i]`.
   - Nếu `currentSum` chưa từng xuất hiện trong `prefixFirstIndex`, lưu `prefixFirstIndex[currentSum] = i`.
3. **Bước 3:** Nếu duyệt hết mảng mà không tìm thấy, trả về `found = false` và `[-1, -1]`.

## 4. Phân tích độ phức tạp
- **Độ phức tạp thời gian:** $\mathcal{O}(n)$ trung bình, do mỗi phần tử chỉ thực hiện số lần tra cứu và chèn vào bảng băm hằng số $\mathcal{O}(1)$.
- **Độ phức tạp không gian:** $\mathcal{O}(n)$ để lưu trữ tối đa $n + 1$ giá trị tổng tiền tố trong `std::unordered_map`.

## 5. Test Cases (Input & Output)
| STT | Mô tả | Input | Output mong đợi |
| --- | --- | --- | --- |
| 1 | Mảng không âm có phần tử `0` | `nums = [2, 6, 0, 9, 7, 3, 1, 4, 1, 10]`, `target = 15` | `found = true`, `range = [1, 3]` (`6 + 0 + 9 = 15`) |
| 2 | Mảng chứa số âm và `target` âm | `nums = [10, 2, -2, -20, 10]`, `target = -10` | `found = true`, `range = [0, 3]` (`10 + 2 - 2 - 20 = -10`) |
| 3 | Không tồn tại mảng con thỏa mãn | `nums = [1, 2, 3]`, `target = 7` | `found = false`, `range = [-1, -1]` |
| 4 | Trường hợp biên — mảng rỗng | `nums = []`, `target = 0` | `found = false`, `range = [-1, -1]` |

## 6. Hướng dẫn biên dịch và chạy
~~~bash
g++ -std=c++11 -O2 -Wall main.cpp -o main
./main
~~~
