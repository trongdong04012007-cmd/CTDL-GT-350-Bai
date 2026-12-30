# Bài 004: Find largest sub-array formed by consecutive integers (Tìm mảng con liên tiếp dài nhất tạo thành từ các số nguyên liên tiếp)

- **Tuần:** Tuần 1 — Array
- **Thư mục:** `_004_find_largest_sub_array_formed_by_consecutive_integers_tuan_1_`
- **Ngôn ngữ:** C++ (chuẩn C++11)

## 1. Mô tả bài toán
Cho một mảng số nguyên `nums`. Hãy tìm mảng con liên tiếp (contiguous subarray) có độ dài lớn nhất sao cho tập hợp các phần tử trong mảng con đó (theo một thứ tự hoán vị bất kỳ) tạo thành một dãy số nguyên liên tiếp không trùng lặp.

- **Input:** Một mảng các số nguyên `nums` (có thể chứa số âm, số trùng lặp, hoặc rỗng).
- **Output:** Mảng con liên tiếp dài nhất thỏa mãn điều kiện (nếu có nhiều mảng con cùng độ dài lớn nhất, trả về mảng con xuất hiện đầu tiên; nếu mảng đầu vào rỗng, trả về mảng rỗng).

## 2. Ý tưởng & Cấu trúc dữ liệu
- **Cấu trúc dữ liệu:** Bảng băm `std::unordered_set<int>` để kiểm tra nhanh phần tử trùng lặp trong $O(1)$ trung bình.
- **Ý tưởng thuật toán:**
  Một đoạn con liên tiếp `nums[i..j]` tạo thành từ các số nguyên liên tiếp khi và chỉ khi đồng thời thỏa mãn **2 điều kiện**:
  1. **Không có phần tử trùng lặp** trong đoạn `nums[i..j]`.
  2. Hiệu giữa giá trị lớn nhất và nhỏ nhất đúng bằng độ lệch chỉ số: `maxVal - minVal == j - i`.
  
  Ta duyệt mọi điểm bắt đầu `i`, mở rộng điểm kết thúc `j` sang phải và duy trì `minVal`, `maxVal`, cùng tập `seen`. Ngay khi gặp `nums[j]` đã tồn tại trong `seen`, ta có thể dừng vòng lặp trong (`break`) vì mọi đoạn kéo dài thêm từ `i` đều chứa phần tử trùng lặp. Ngoài ra, nếu `n - i <= bestLen` thì có thể dừng sớm vòng lặp ngoài.

## 3. Các bước thực hiện giải thuật
1. **Bước 1:** Nếu mảng rỗng (`n == 0`), trả về mảng rỗng.
2. **Bước 2:** Khởi tạo `bestStart = 0` và `bestLen = 1` (vì mọi mảng khác rỗng luôn có ít nhất mảng con độ dài 1 thỏa mãn).
3. **Bước 3:** Duyệt chỉ số bắt đầu `i` từ `0` đến `n - 1`:
   - Nếu `n - i <= bestLen`, thoát vòng lặp sớm.
   - Khởi tạo bảng băm `seen` chứa `nums[i]`, đặt `minVal = nums[i]`, `maxVal = nums[i]`.
4. **Bước 4:** Duyệt chỉ số kết thúc `j` từ `i + 1` đến `n - 1`:
   - Nếu `nums[j]` đã có trong `seen`, dừng vòng lặp `j` (`break`).
   - Thêm `nums[j]` vào `seen`, cập nhật `minVal` và `maxVal`.
   - Kiểm tra `(long long)maxVal - (long long)minVal == (long long)(j - i)`. Nếu đúng và `j - i + 1 > bestLen`, cập nhật `bestLen = j - i + 1` và `bestStart = i`.
5. **Bước 5:** Trích xuất và trả về mảng con từ `bestStart` với độ dài `bestLen`.

## 4. Phân tích độ phức tạp
- **Độ phức tạp thời gian:** $O(n^2)$ trong trường hợp xấu nhất (khi mảng không có phần tử trùng lặp), với $n$ là số phần tử của mảng. Việc dùng `break` khi gặp phần tử trùng và cắt tỉa `n - i <= bestLen` giúp tăng tốc đáng kể trong thực tế.
- **Độ phức tạp không gian:** $O(n)$ — Tập `std::unordered_set<int> seen` lưu tối đa $n$ phần tử phân biệt trong một lượt duyệt từ `i`.

## 5. Test Cases (Input & Output)
| STT | Mô tả | Input | Output mong đợi |
| --- | --- | --- | --- |
| 1 | Trường hợp cơ bản có phần tử trùng lặp xen kẽ | `[2, 0, 2, 1, 4, 3, 1, 0]` | `[0, 2, 1, 4, 3]` |
| 2 | Mảng chứa số âm và thứ tự hoán vị | `[5, -1, 1, 0, 2, -2, 8]` | `[-1, 1, 0, 2, -2]` |
| 3 | Toàn bộ mảng là dãy số nguyên liên tiếp | `[10, 12, 11, 14, 13]` | `[10, 12, 11, 14, 13]` |
| 4 | Tất cả phần tử giống nhau | `[4, 4, 4, 4]` | `[4]` |
| 5 | Trường hợp biên: mảng 1 phần tử | `[7]` | `[7]` |
| 6 | Trường hợp biên: mảng rỗng | `[]` | `[]` |

## 6. Hướng dẫn biên dịch và chạy
```bash
g++ -std=c++11 -O2 -Wall main.cpp -o main
./main
```
