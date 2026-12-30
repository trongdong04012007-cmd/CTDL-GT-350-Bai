# Bài 001: Check if subarray with 0 sum is exists or not (Kiểm tra mảng con có tổng bằng 0)

- **Tuần:** Tuần 1 — Array
- **Thư mục:** `_001_check_if_subarray_with_0_sum_is_exists_or_not_tuan_1_`
- **Ngôn ngữ:** C++ (chuẩn C++11)

## 1. Mô tả bài toán
Cho một mảng số nguyên `nums` gồm `n` phần tử (có thể chứa số dương, số âm và số `0`). Hãy kiểm tra xem trong mảng có tồn tại ít nhất một mảng con liên tiếp (subarray, khác rỗng) mà tổng các phần tử của nó bằng `0` hay không.
- **Đầu vào (Input):** Mảng số nguyên `nums`.
- **Đầu ra (Output):** Giá trị boolean (`true` nếu tồn tại mảng con có tổng bằng `0`, ngược lại trả về `false`).

## 2. Ý tưởng & Cấu trúc dữ liệu
Nếu duyệt tất cả các cặp chỉ số `(i, j)` để tính tổng đoạn con thì sẽ mất thời gian $O(n^2)$. Để tối ưu, ta sử dụng kỹ thuật **Tổng tiền tố (Prefix Sum)** kết hợp với bảng băm **`std::unordered_set<long long>`**:
- Gọi `prefixSum[i]` là tổng các phần tử từ chỉ số `0` đến `i`.
- Tổng của mảng con liên tiếp từ chỉ số `l` đến `r` được tính bằng `prefixSum[r] - prefixSum[l - 1]`.
- Do đó, mảng con từ `l` đến `r` có tổng bằng `0` khi và chỉ khi `prefixSum[r] == prefixSum[l - 1]` (hoặc `prefixSum[r] == 0` nếu `l == 0`).
- Ta dùng `std::unordered_set<long long>` để lưu lại các giá trị tổng tiền tố đã xuất hiện và chèn sẵn giá trị `0` trước khi duyệt mảng để bao phủ trường hợp mảng con bắt đầu từ vị trí `0`. Dùng kiểu `long long` để tránh tràn số nguyên khi cộng dồn.

## 3. Các bước thực hiện giải thuật
1. **Bước 1:** Khởi tạo `std::unordered_set<long long> seenPrefixSums` và chèn giá trị `0` vào tập hợp.
2. **Bước 2:** Khởi tạo biến tích lũy `long long prefixSum = 0`.
3. **Bước 3:** Duyệt lần lượt từng phần tử `nums[i]` từ đầu đến cuối mảng:
   - Cập nhật `prefixSum += nums[i]`.
   - Kiểm tra xem `prefixSum` đã tồn tại trong `seenPrefixSums` chưa. Nếu có, chứng tỏ tồn tại đoạn con có tổng bằng `0` -> trả về `true` ngay lập tức.
   - Ngược lại, thêm `prefixSum` vào `seenPrefixSums`.
4. **Bước 4:** Nếu duyệt hết mảng mà không tìm thấy giá trị tổng tiền tố lặp lại, trả về `false`.

## 4. Phân tích độ phức tạp
- **Độ phức tạp thời gian:** $O(n)$ trung bình (với $n$ là số phần tử của mảng), vì mỗi phần tử chỉ được duyệt qua một lần và thao tác tìm kiếm/chèn trong `std::unordered_set` mất $O(1)$ trung bình.
- **Độ phức tạp không gian:** $O(n)$ trong trường hợp xấu nhất khi mọi tổng tiền tố đều phân biệt và cần lưu vào `seenPrefixSums`.

## 5. Test Cases (Input & Output)
| STT | Mô tả | Input | Output mong đợi |
| --- | --- | --- | --- |
| 1 | Trường hợp cơ bản có nhiều mảng con tổng bằng 0 | `[3, 4, -7, 3, 1, 3, 1, -4, -2, -2]` | `true` |
| 2 | Mảng rỗng (trường hợp biên) | `[]` | `false` |
| 3 | Mảng 1 phần tử có giá trị bằng 0 | `[0]` | `true` |
| 4 | Mảng toàn số dương, không có tổng bằng 0 | `[1, 2, 3, 4]` | `false` |
| 5 | Mảng chứa số âm, mảng con tổng 0 nằm ở giữa | `[4, 2, -3, 1, 6]` | `true` |

## 6. Hướng dẫn biên dịch và chạy
```bash
g++ -std=c++11 -O2 -Wall main.cpp -o main
./main
```
