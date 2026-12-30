# Bài 009: Rearrange the array with alternate high and low elements (Sắp xếp mảng theo dạng sóng cao-thấp xen kẽ)

- **Tuần:** Tuần 1 — Array
- **Thư mục:** `_009_rearrange_the_array_with_alternate_high_and_low_element_tuan_1_`
- **Ngôn ngữ:** C++ (chuẩn C++11)

## 1. Mô tả bài toán
Cho một mảng số nguyên `nums` gồm $n$ phần tử. Hãy sắp xếp lại các phần tử của mảng tại chỗ sao cho mọi phần tử ở chỉ số lẻ đều lớn hơn hoặc bằng hai phần tử kề bên nó:
$$nums[0] \le nums[1] \ge nums[2] \le nums[3] \ge nums[4] \dots$$

- **Input:** Mảng số nguyên `nums` có $n$ phần tử.
- **Output:** Mảng `nums` đã được hoán vị tại chỗ thỏa mãn tính chất cao–thấp xen kẽ (dạng sóng).

## 2. Ý tưởng & Cấu trúc dữ liệu
Thay vì sắp xếp toàn bộ mảng mất $O(n \log n)$, ta có thể giải quyết trong **$O(n)$** và **$O(1)$ bộ nhớ** bằng cách chỉ kiểm tra các vị trí lẻ (`i = 1, 3, 5, ...`):
- Tại vị trí `i`:
  - Nếu `nums[i - 1] > nums[i]`, hoán đổi `nums[i - 1]` và `nums[i]` để đảm bảo `nums[i - 1] <= nums[i]`.
  - Tiếp theo, nếu `i + 1 < n` và `nums[i + 1] > nums[i]`, hoán đổi `nums[i + 1]` và `nums[i]`. Việc hoán đổi này làm `nums[i]` tăng lên nên vẫn giữ nguyên bất đẳng thức `nums[i - 1] <= nums[i]`, đồng thời đảm bảo `nums[i] >= nums[i + 1]`.
- Khi chuyển sang vị trí lẻ tiếp theo `i + 2`, phần tử `nums[i + 1]` chỉ có thể giảm xuống (nếu bị đổi với `nums[i + 2]`), do đó tính chất `nums[i] >= nums[i + 1]` ở bước trước không bao giờ bị phá vỡ.

## 3. Các bước thực hiện giải thuật
1. **Bước 1:** Duyệt chỉ số lẻ `i` từ `1` đến `n - 1` với bước nhảy `2`.
2. **Bước 2:** Nếu `nums[i - 1] > nums[i]`, thực hiện `std::swap(nums[i - 1], nums[i])`.
3. **Bước 3:** Nếu `i + 1 < n` và `nums[i + 1] > nums[i]`, thực hiện `std::swap(nums[i + 1], nums[i])`.
4. **Bước 4:** Kết thúc vòng lặp, mảng đạt cấu trúc cao–thấp xen kẽ.

## 4. Phân tích độ phức tạp
- **Độ phức tạp thời gian:** $O(n)$ vì chỉ duyệt qua các chỉ số lẻ một lần duy nhất.
- **Độ phức tạp không gian:** $O(1)$ vì hoán đổi trực tiếp trên mảng đầu vào.

## 5. Test Cases (Input & Output)
| STT | Mô tả | Input | Output mong đợi |
| --- | --- | --- | --- |
| 1 | Mảng tăng dần cơ bản | `[1, 2, 3, 4, 5, 6, 7]` | `[1, 3, 2, 5, 4, 7, 6]` |
| 2 | Mảng hỗn loạn tổng quát | `[9, 6, 8, 3, 7]` | `[6, 9, 3, 8, 7]` |
| 3 | Mảng rỗng (trường hợp biên) | `[]` | `[]` |
| 4 | Mảng có 1 phần tử | `[42]` | `[42]` |
| 5 | Mảng có số âm và phần tử trùng | `[-3, 0, -3, 2, 2, 5]` | `[-3, 0, -3, 2, 2, 5]` |

## 6. Hướng dẫn biên dịch và chạy
~~~bash
g++ -std=c++11 -O2 -Wall main.cpp -o main
./main
~~~
