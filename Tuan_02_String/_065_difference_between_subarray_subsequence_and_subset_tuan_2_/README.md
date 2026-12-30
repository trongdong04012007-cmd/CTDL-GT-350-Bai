# Bài 065: Difference between Subarray, Subsequence and Subset (Phân biệt Subarray, Subsequence và Subset)

- **Tuần:** Tuần 2 — String (liên quan: Array, String)
- **Thư mục:** `_065_difference_between_subarray_subsequence_and_subset_tuan_2_`
- **Ngôn ngữ:** C++ (chuẩn C++11)

## 1. Mô tả bài toán
Cho một mảng (hoặc chuỗi) đầu vào gồm $n$ phần tử. Yêu cầu làm rõ sự khác biệt giữa ba khái niệm thường gặp trong Cấu trúc dữ liệu & Giải thuật:
1. **Subarray / Substring (Mảng con / Chuỗi con liên tiếp):** Một đoạn gồm các phần tử **liên tiếp** nhau trong mảng gốc và **giữ nguyên thứ tự**. Với $n$ phần tử, có $\frac{n(n+1)}{2}$ subarray khác rỗng.
2. **Subsequence (Dãy con):** Một dãy thu được bằng cách xóa một số phần tử (có thể không xóa phần tử nào) mà **giữ nguyên thứ tự tương đối** của các phần tử còn lại, **không bắt buộc liên tiếp**. Với $n$ phần tử, có $2^n - 1$ subsequence khác rỗng.
3. **Subset (Tập con):** Một tập hợp các phần tử lấy từ tập gốc, **không quan tâm thứ tự**, **không bắt buộc liên tiếp** và trong tập hợp toán học thì **không chứa phần tử trùng lặp**. Nếu mảng có $k$ giá trị phân biệt thì có $2^k$ tập con (tính cả tập rỗng $\emptyset$).

**Đầu vào (Input):** Một mảng số nguyên `arr` độ dài $n$.  
**Đầu ra (Output):** Toàn bộ danh sách các subarray khác rỗng, subsequence khác rỗng và các subset phân biệt của `arr`.

## 2. Ý tưởng & Cấu trúc dữ liệu
- Dùng `std::vector<std::vector<int>>` để lưu trữ kết quả sinh ra cho từng loại.
- **Subarray:** Duyệt mọi cặp chỉ số `(start, end)` với $0 \le \text{start} \le \text{end} < n$ bằng hai vòng lặp lồng nhau.
- **Subsequence:** Dùng đệ quy quay lui (Backtracking) tại mỗi chỉ số `idx` với 2 nhánh: chọn hoặc bỏ qua `arr[idx]`, lọc bỏ trường hợp rỗng khi đạt cuối mảng.
- **Subset:** Sắp xếp và loại bỏ phần tử trùng lặp bằng `std::sort` + `std::unique` để thu được tập các giá trị phân biệt, sau đó dùng quay lui sinh tập lũy thừa (Power Set) gồm $2^k$ tập con (bao gồm $\emptyset$).

## 3. Các bước thực hiện giải thuật
1. **Bước 1 (Sinh Subarray):** Khởi tạo `start` từ `0` đến `n - 1`. Với mỗi `start`, mở rộng `end` từ `start` đến `n - 1`, thêm dần `arr[end]` vào mảng tạm và đẩy vào danh sách kết quả.
2. **Bước 2 (Sinh Subsequence):** Gọi hàm quay lui `backtrackSubsequences(arr, 0, current, result)`. Ở mỗi bước `idx`, thử thêm `arr[idx]` rồi đệ quy tới `idx + 1`, sau đó `pop_back()` và thử nhánh không thêm `arr[idx]`. Khi `idx == n`, nếu `!current.empty()` thì ghi nhận kết quả.
3. **Bước 3 (Sinh Subset):** Sao chép `arr`, sắp xếp tăng dần và loại bỏ các phần tử trùng lặp để tạo tập giá trị phân biệt `uniqueSorted`. Gọi `backtrackSubsets` tương tự Bước 2 nhưng cho phép cả tập rỗng `[]`.
4. **Bước 4 (Kiểm chứng tính chất):** Kiểm tra số lượng phần tử sinh ra và xác minh các phần tử đặc trưng (ví dụ `[1, 3]` thuộc `Subsequence` nhưng không thuộc `Subarray`).

## 4. Phân tích độ phức tạp
- **Độ phức tạp thời gian:**
  - `generateSubarrays`: $O(n^3)$ nếu sao chép mảng mỗi lần đẩy vào kết quả (hoặc $O(n^2)$ nếu chỉ đếm/in trực tiếp), vì có $\frac{n(n+1)}{2}$ mảng con độ dài tối đa $n$.
  - `generateSubsequences`: $O(n \cdot 2^n)$ vì có $2^n$ trạng thái và mỗi lần lưu kết quả mất tối đa $O(n)$.
  - `generateSubsets`: $O(n \log n + k \cdot 2^k)$ với $k \le n$ là số phần tử phân biệt.
- **Độ phức tạp không gian:**
  - Không gian lưu kết quả: $O(n^3)$ cho toàn bộ subarrays, $O(n \cdot 2^n)$ cho subsequences, $O(k \cdot 2^k)$ cho subsets.
  - Không gian ngăn xếp đệ quy: $O(n)$.

## 5. Test Cases (Input & Output)
| STT | Mô tả | Input | Output mong đợi |
| --- | --- | --- | --- |
| 1 | Mảng cơ bản phân biệt | `[1, 2, 3]` | `subarrays=6, subsequences=7, subsets=8` |
| 2 | Mảng rỗng (trường hợp biên) | `[]` | `subarrays=0, subsequences=0, subsets=1` |
| 3 | Mảng 1 phần tử âm | `[-5]` | `subarrays=1, subsequences=1, subsets=2` |
| 4 | Mảng có phần tử trùng lặp | `[2, 1, 2]` | `subarrays=6, subsequences=7, subsets=4` |

## 6. Hướng dẫn biên dịch và chạy
~~~bash
g++ -std=c++11 -O2 -Wall main.cpp -o main
./main
~~~
