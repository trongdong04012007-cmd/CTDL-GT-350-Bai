# Bài 027: Decode the array constructed from another array (Giải mã mảng được xây dựng từ mảng khác)

- **Tuần:** Tuần 1 — Array
- **Thư mục:** `_027_decode_the_array_constructed_from_another_array_tuan_1_`
- **Ngôn ngữ:** C++ (chuẩn C++11)

## 1. Mô tả bài toán
Một mảng `inp` có kích thước $m = \frac{n(n - 1)}{2}$ được tạo từ một mảng số nguyên gốc `A` gồm $n$ phần tử ($n \ge 3$) bằng cách liệt kê lần lượt tổng của mọi cặp `A[i] + A[j]` với $0 \le i < j < n$:
$$\text{inp} = [A[0]+A[1],\; A[0]+A[2],\; \dots,\; A[0]+A[n-1],\; A[1]+A[2],\; \dots,\; A[n-2]+A[n-1]]$$
Cho mảng `inp`, hãy khôi phục lại mảng gốc `A`. Nếu dữ liệu đầu vào không hợp lệ (không ứng với kích thước hợp lệ, $n < 3$, hoặc tổng không nhất quán), trả về mảng rỗng.

- **Đầu vào (Input):** Mảng số nguyên `inp` kích thước `m`.
- **Đầu ra (Output):** Mảng số nguyên gốc `A` kích thước `n` (hoặc mảng rỗng nếu không hợp lệ).

## 2. Ý tưởng & Cấu trúc dữ liệu
Từ kích thước `m` của mảng `inp`, ta tính được kích thước `n` của mảng gốc bằng phương trình $n(n - 1) = 2m$:
$$n = \frac{1 + \sqrt{1 + 8m}}{2}$$

Do $n - 1$ phần tử đầu tiên của `inp` đều có dạng `A[0] + A[k]` ($1 \le k \le n - 1$), phần tử ngay sau khối này tại chỉ số `n - 1` chính là `A[1] + A[2]`. Từ 3 phương trình:
- `inp[0] = A[0] + A[1]`
- `inp[1] = A[0] + A[2]`
- `inp[n - 1] = A[1] + A[2]`

Ta rút ra công thức tìm trực tiếp `A[0]`:
$$A[0] = \frac{\text{inp}[0] + \text{inp}[1] - \text{inp}[n - 1]}{2}$$

Khi đã có `A[0]`, toàn bộ các phần tử còn lại được suy ra ngay: `A[i] = inp[i - 1] - A[0]` với mọi $i \in [1, n - 1]$. Cuối cùng kiểm tra lại toàn bộ $m$ cặp tổng để đảm bảo tính nhất quán.

**Cấu trúc dữ liệu:** `std::vector<int>` lưu mảng mã hóa đầu vào và mảng kết quả.

## 3. Các bước thực hiện giải thuật
1. **Bước 1:** Kiểm tra nếu `m < 3` thì trả về mảng rỗng (vì $n < 3$ không đủ phương trình để xác định duy nhất mảng `A`).
2. **Bước 2:** Tính biệt thức `disc = 1 + 8 * m` và kiểm tra `disc` có phải số chính phương để suy ra `n = (1 + sqrt(disc)) / 2`. Nếu không nguyên hoặc `n < 3`, trả về mảng rỗng.
3. **Bước 3:** Tính `twoA0 = inp[0] + inp[1] - inp[n - 1]`. Nếu `twoA0` lẻ, trả về mảng rỗng; ngược lại gán `result[0] = twoA0 / 2`.
4. **Bước 4:** Với `i` từ `1` đến `n - 1`, tính `result[i] = inp[i - 1] - result[0]`.
5. **Bước 5:** Duyệt tất cả các cặp `(i, j)` với `0 <= i < j < n` để đối chiếu `result[i] + result[j] == inp[idx]`. Nếu sai lệch, trả về mảng rỗng; ngược lại trả về `result`.

## 4. Phân tích độ phức tạp
- **Độ phức tạp thời gian:** $O(n^2) = O(m)$ — Khâu giải mã trực tiếp chỉ tốn $O(n)$, và khâu kiểm chứng toàn bộ $m$ cặp tổng tốn $O(m)$ (tức tuyến tính theo kích thước mảng đầu vào `inp`).
- **Độ phức tạp không gian:** $O(n)$ — Để lưu mảng kết quả `result` gồm `n` phần tử.

## 5. Test Cases (Input & Output)
| STT | Mô tả | Input (`Encoded`) | Output mong đợi |
| --- | --- | --- | --- |
| 1 | Mảng mã hóa gồm 10 phần tử (`n = 5`) | `[7, 8, 9, 8, 9, 10, 9, 11, 10, 11]` | `[3, 4, 5, 6, 5]` |
| 2 | Trường hợp nhỏ nhất xác định duy nhất (`n = 3`) | `[3, 4, 5]` | `[1, 2, 3]` |
| 3 | Mảng gốc có số âm và số `0` | `[-3, -5, -8, 2, -1, -3]` | `[-5, 2, 0, -3]` |
| 4 | Mảng đầu vào rỗng | `[]` | `[]` |
| 5 | Kích thước không khớp `n*(n-1)/2` | `[3, 4]` | `[]` |
| 6 | Tổng không cho kết quả nguyên | `[3, 4, 6]` | `[]` |
| 7 | Tổng các cặp không nhất quán (`n = 4`) | `[-3, -5, -8, 2, -1, 99]` | `[]` |

## 6. Hướng dẫn biên dịch và chạy
~~~bash
g++ -std=c++11 -O2 -Wall main.cpp -o main
./main
~~~
