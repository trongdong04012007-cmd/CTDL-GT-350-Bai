# Bài 024: Longest Increasing Subsequence (Dãy con tăng dài nhất)

- **Tuần:** Tuần 1 — Array
- **Thư mục:** `_024_longest_increasing_subsequence_tuan_1_`
- **Ngôn ngữ:** C++ (chuẩn C++11)

## 1. Mô tả bài toán
Cho một mảng số nguyên `nums` gồm `n` phần tử. Hãy tìm độ dài của dãy con tăng nghiêm ngặt dài nhất (Longest Increasing Subsequence — LIS) và khôi phục một dãy con thỏa mãn. Một dãy con được tạo bằng cách xóa bỏ không hoặc một số phần tử mà vẫn giữ nguyên thứ tự tương đối của các phần tử còn lại.

- **Đầu vào (Input):** Mảng số nguyên `nums` gồm `n` phần tử.
- **Đầu ra (Output):** Độ dài của LIS (và một dãy con LIS hợp lệ).

## 2. Ý tưởng & Cấu trúc dữ liệu
Thay vì quy hoạch động cơ bản $O(n^2)$, ta dùng phương pháp **Tìm kiếm nhị phân kết hợp mảng đuôi (Patience Sorting / Binary Search)** đạt $O(n \log n)$:
- Duy trì mảng `tailIndices`, trong đó `tailIndices[k]` lưu **chỉ số** của phần tử kết thúc nhỏ nhất trong tất cả các dãy con tăng có độ dài `k + 1` tính đến thời điểm hiện tại. Giá trị `nums[tailIndices[k]]` luôn tăng nghiêm ngặt theo `k`.
- Duy trì thêm mảng `parent` kích thước `n` để lưu phần tử đứng ngay trước `nums[i]` trong dãy con tăng, giúp truy vết lại dãy LIS cụ thể sau khi duyệt xong.

**Cấu trúc dữ liệu:** `std::vector<int>` cho `tailIndices` và `parent`.

## 3. Các bước thực hiện giải thuật
1. **Bước 1:** Nếu mảng `nums` rỗng, trả về mảng rỗng (độ dài `0`).
2. **Bước 2:** Khởi tạo `tailIndices` rỗng và mảng `parent` có kích thước `n` với giá trị ban đầu `-1`.
3. **Bước 3:** Duyệt từng phần tử `nums[i]` với `i` từ `0` đến `n - 1`:
   - Dùng tìm kiếm nhị phân trên `tailIndices` để tìm vị trí `lo` nhỏ nhất thỏa mãn `nums[tailIndices[lo]] >= nums[i]`.
   - Nếu `lo > 0`, gán `parent[i] = tailIndices[lo - 1]` (liên kết với phần tử đứng trước).
   - Nếu `lo == tailIndices.size()`, thêm `i` vào cuối `tailIndices` (mở rộng độ dài LIS). Ngược lại, cập nhật `tailIndices[lo] = i` (tối ưu phần tử kết thúc nhỏ hơn).
4. **Bước 4:** Truy vết ngược từ chỉ số `tailIndices.back()` qua mảng `parent` đến khi gặp `-1`, sau đó đảo ngược kết quả để thu được một LIS hoàn chỉnh.

## 4. Phân tích độ phức tạp
- **Độ phức tạp thời gian:** $O(n \log n)$ — Với mỗi phần tử trong `n` phần tử, ta thực hiện một phép tìm kiếm nhị phân trên mảng có độ dài tối đa `n`.
- **Độ phức tạp không gian:** $O(n)$ — Lưu trữ mảng `tailIndices`, mảng `parent` và kết quả `lis`.

## 5. Test Cases (Input & Output)
| STT | Mô tả | Input | Output mong đợi (Độ dài LIS) |
| --- | --- | --- | --- |
| 1 | Dãy kinh điển nhiều nhánh đan xen | `[0, 8, 4, 12, 2, 10, 6, 14, 1, 9, 5, 13, 3, 11, 7, 15]` | `6` |
| 2 | Mảng cơ bản thông thường | `[10, 9, 2, 5, 3, 7, 101, 18]` | `4` |
| 3 | Mảng rỗng | `[]` | `0` |
| 4 | Mảng có 1 phần tử | `[42]` | `1` |
| 5 | Toàn bộ phần tử trùng nhau | `[7, 7, 7, 7]` | `1` |
| 6 | Dãy giảm dần nghiêm ngặt | `[5, 4, 3, 2, 1]` | `1` |
| 7 | Mảng có chứa số âm | `[-5, -2, -10, -1, 0, -3, 2]` | `5` |

## 6. Hướng dẫn biên dịch và chạy
~~~bash
g++ -std=c++11 -O2 -Wall main.cpp -o main
./main
~~~
