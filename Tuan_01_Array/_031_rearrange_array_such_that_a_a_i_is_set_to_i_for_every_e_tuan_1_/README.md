# Bài 031: Rearrange array such that A[A[i]] is set to i for every element A[i] (Sắp xếp lại mảng sao cho A[A[i]] = i với mọi phần tử)

- **Tuần:** Tuần 1 — Array
- **Thư mục:** `_031_rearrange_array_such_that_a_a_i_is_set_to_i_for_every_e_tuan_1_`
- **Ngôn ngữ:** C++ (chuẩn C++11)

## 1. Mô tả bài toán
Cho một mảng số nguyên `A` kích thước $n$ chứa đầy đủ các số nguyên phân biệt từ `0` đến `n - 1` (một hoán vị của $\{0, 1, \dots, n - 1\}$). Hãy biến đổi mảng `A` **tại chỗ (in-place)** sao cho nếu giá trị ban đầu tại vị trí `i` là `A_old[i]`, thì sau khi biến đổi ta thu được `A[A_old[i]] = i` với mọi $0 \le i < n$ (tức tìm hoán vị nghịch đảo của `A`).

- **Đầu vào:** Mảng `A` là một hoán vị của `0..n-1`.
- **Đầu ra:** Mảng `A` đã được biến đổi tại chỗ thỏa mãn `A_new[A_old[i]] = i`.

## 2. Ý tưởng & Cấu trúc dữ liệu
- Nếu dùng mảng phụ `B`, chỉ cần gán `B[A[i]] = i`, nhưng sẽ tốn $O(n)$ bộ nhớ phụ.
- Để đạt không gian phụ $O(1)$ và tránh tràn số của kỹ thuật mã hóa theo modulo, ta sử dụng **phương pháp duyệt chu trình hoán vị (Cycle Decomposition)** kết hợp đánh dấu bằng số âm:
  - Mỗi hoán vị đều phân rã thành các chu trình rời nhau. Khi gán giá trị mới `val` vào `arr[nextIdx]`, ta lưu `-(val + 1)` (luôn âm kể cả khi `val = 0`) để đánh dấu phần tử này đã được cập nhật, đồng thời giữ lại giá trị cũ vào biến tạm để tiếp tục chu trình.
  - Sau khi duyệt hết mọi chu trình, đổi dấu và trừ 1 (`-arr[i] - 1`) để khôi phục giá trị cuối cùng.
- **Cấu trúc dữ liệu:** Thao tác trực tiếp trên `std::vector<int>` đầu vào.

## 3. Các bước thực hiện giải thuật
1. **Bước 1:** Nếu kích thước mảng $n \le 1$, kết thúc ngay vì hoán vị nghịch đảo chính là chính nó.
2. **Bước 2:** Duyệt chỉ số `i` từ `0` đến `n - 1`:
   - Nếu `arr[i] < 0` (vị trí này đã được xử lý trong một chu trình trước đó), bỏ qua.
   - Ngược lại, bắt đầu một chu trình mới với `val = i` và `nextIdx = arr[i]`.
3. **Bước 3:** Trong khi `arr[nextIdx] >= 0`:
   - Lưu `temp = arr[nextIdx]` (giá trị cũ chưa xử lý tại `nextIdx`).
   - Gán `arr[nextIdx] = -(val + 1)` để ghi nhận kết quả mới và đánh dấu đã xử lý.
   - Cập nhật `val = nextIdx` và `nextIdx = temp` để đi tiếp đến phần tử kế tiếp trong chu trình.
4. **Bước 4:** Duyệt `i` từ `0` đến `n - 1`, khôi phục giá trị thực tế bằng công thức `arr[i] = -arr[i] - 1`.

## 4. Phân tích độ phức tạp
- **Độ phức tạp thời gian:** $O(n)$ — Mỗi phần tử của mảng được gán giá trị âm đúng một lần trong vòng lặp chu trình và khôi phục một lần ở vòng lặp cuối.
- **Độ phức tạp không gian:** $O(1)$ — Chỉ sử dụng một vài biến tạm kiểu `int`, biến đổi hoàn toàn tại chỗ và không có nguy cơ tràn số như cách nhân chia theo `n`.

## 5. Test Cases (Input & Output)
| STT | Mô tả | Input | Output mong đợi |
| --- | --- | --- | --- |
| 1 | Hoán vị cơ bản 5 phần tử | `[1, 3, 4, 2, 0]` | `[4, 0, 3, 1, 2]` |
| 2 | Hoán vị 4 phần tử | `[1, 3, 0, 2]` | `[2, 0, 3, 1]` |
| 3 | Trường hợp biên (1 phần tử `[0]`, rỗng `[]`, đồng nhất `[0, 1, 2, 3]`) | `[0]` | `[0]` |

## 6. Hướng dẫn biên dịch và chạy
~~~bash
g++ -std=c++11 -O2 -Wall main.cpp -o main
./main
~~~
