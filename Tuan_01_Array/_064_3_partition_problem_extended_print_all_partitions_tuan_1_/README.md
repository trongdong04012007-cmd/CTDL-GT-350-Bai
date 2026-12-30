# Bài 064: 3-partition problem extended | Print all partitions (Bài toán chia làm 3 tập con có tổng bằng nhau — In tất cả các cách chia)

- **Tuần:** Tuần 1 — Array
- **Thư mục:** `_064_3_partition_problem_extended_print_all_partitions_tuan_1_`
- **Ngôn ngữ:** C++ (chuẩn C++11)

## 1. Mô tả bài toán
Cho một mảng số nguyên `nums` gồm $n$ phần tử. Hãy tìm và in ra **tất cả** các cách phân hoạch mảng thành **3 tập con rời nhau (không rỗng)** sao cho tổng các phần tử trong cả 3 tập con đều bằng nhau (bằng `totalSum / 3`).

- **Input:** Mảng số nguyên `nums`.
- **Output:** Danh sách tất cả các phân hoạch 3 tập con hợp lệ (loại bỏ trùng lặp do hoán vị thứ tự 3 tập con).

## 2. Ý tưởng & Cấu trúc dữ liệu
Bài toán 3-Partition thuộc lớp NP-Complete nên sử dụng **Quay lui (Backtracking)** kết hợp **cắt tỉa (Pruning)** và **phá đối xứng (Symmetry Breaking)**:
- Điều kiện cần: `nums.size() >= 3` và tổng các phần tử `totalSum` phải chia hết cho `3`.
- Khi tất cả phần tử đều không âm:
  - Sắp xếp giảm dần trước khi quay lui giúp phát hiện nhanh nhánh vượt quá `target = totalSum / 3`.
  - Nếu `subsetSums[k] + val > target`, bỏ qua nhánh đặt vào tập `k`.
- **Phá đối xứng (tránh trùng hoán vị giữa 3 tập con):** Ở mỗi bước quay lui, nếu vừa thử đặt `nums[idx]` vào một tập con `k` đang rỗng (`wasEmpty == true`), ta dừng vòng lặp (`break`) thay vì thử tiếp các tập con rỗng phía sau, vì các tập rỗng là hoàn toàn tương đương nhau.
- Hỗ trợ cả trường hợp mảng chứa số âm (tắt cắt tỉa `subsetSums[k] + val > target` vì tổng có thể giảm trở lại sau đó).

## 3. Các bước thực hiện giải thuật
1. **Bước 1:** Kiểm tra `nums.size() < 3` hoặc `totalSum % 3 != 0` thì trả về danh sách rỗng.
2. **Bước 2:** Tính `target = totalSum / 3`. Kiểm tra mảng có chứa số âm hay không (`allowNegative`). Nếu không có số âm, sắp xếp `sortedNums` giảm dần và kiểm tra nếu phần tử lớn nhất `> target` thì kết thúc sớm.
3. **Bước 3:** Gọi hàm đệ quy `backtrackPartitions`:
   - **Điều kiện dừng (`idx == n`):** Nếu cả 3 tập con đều không rỗng và có tổng bằng `target`, lưu phân hoạch hiện tại vào `results`.
   - **Thử gán `nums[idx]` vào từng tập con `k` (`0..2`):**
     - Nếu không có số âm và `subsetSums[k] + val > target`, bỏ qua (hoặc `break` nếu tập `k` đang rỗng).
     - Ghi nhận `wasEmpty = current[k].empty()`, thêm `val` vào `current[k]`, cộng `val` vào `subsetSums[k]`, gọi đệ quy cho `idx + 1`, rồi hoàn tác (backtrack).
     - Nếu `wasEmpty` là `true`, thoát vòng lặp `k` (`break`) để tránh sinh trùng hoán vị tập con.
4. **Bước 4:** Trả về toàn bộ danh sách các phân hoạch tìm được.

## 4. Phân tích độ phức tạp
- **Độ phức tạp thời gian:** $O(3^n)$ trong trường hợp xấu nhất (tìm toàn bộ cây phân hoạch 3 nhánh cho $n$ phần tử); thực tế giảm đáng kể nhờ sắp xếp giảm dần, cắt tỉa tổng vượt `target` và phá đối xứng (giảm $3! = 6$ lần nhánh dư).
- **Độ phức tạp không gian:** $O(n)$ cho ngăn xếp đệ quy và lưu trạng thái phân hoạch hiện tại (chưa tính bộ nhớ lưu danh sách tất cả phân hoạch đầu ra).

## 5. Test Cases (Input & Output)
| STT | Mô tả | Input | Output mong đợi |
| --- | --- | --- | --- |
| 1 | Tập cơ bản có đúng 1 phân hoạch | `[7, 3, 2, 1, 5, 4, 8]` | `1` phân hoạch: `{8, 2}, {7, 3}, {5, 4, 1}` |
| 2 | Tập có nhiều phân hoạch | `[1, 2, 3, 4, 5, 6, 7, 8]` | `3` phân hoạch hợp lệ (mỗi nhóm tổng `12`) |
| 3 | Không chia được, ít phần tử, 3 phần tử bằng nhau, có số âm | `{3,1,1,2,2,1}`, `{3,3}`, `{4,4,4}`, `{5,-2,3,0,2,1}` | Số lượng tương ứng: `0`, `0`, `1`, `>= 1` |

## 6. Hướng dẫn biên dịch và chạy
~~~bash
g++ -std=c++11 -O2 -Wall main.cpp -o main
./main
~~~
