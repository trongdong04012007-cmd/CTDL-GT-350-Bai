# Bài 231: Merging Overlapping Intervals (Hợp nhất các khoảng chồng lấn)

- **Tuần:** Tuần 7 — Sorting
- **Thư mục:** `_231_merging_overlapping_intervals_tuan_7_`
- **Ngôn ngữ:** C++ (chuẩn C++11)

## 1. Mô tả bài toán
Cho một danh sách các khoảng đóng `[start, end]` (chưa nhất thiết phải sắp xếp theo thứ tự). Hai khoảng `[a, b]` và `[c, d]` (với `a <= c`) được xem là **chồng lấn** (overlapping) nếu `c <= b`. Hãy hợp nhất tất cả các khoảng chồng lấn lại và trả về danh sách các khoảng rời nhau (disjoint) theo thứ tự tăng dần.

- **Đầu vào (Input):** Danh sách các khoảng `intervals`, mỗi khoảng gồm `[start, end]`.
- **Đầu ra (Output):** Danh sách các khoảng sau khi đã hợp nhất, không còn chồng lấn.

## 2. Ý tưởng & Cấu trúc dữ liệu
- **Tư duy giải thuật (Sắp xếp + Tham lam tuyến tính):**
  - Nếu các khoảng được **sắp xếp tăng dần theo điểm bắt đầu `start`**, mọi khoảng có thể hợp nhất với khoảng đang xét sẽ luôn nằm liên tiếp ngay phía sau nó.
  - Duy trì danh sách kết quả `merged`. Đưa khoảng đầu tiên vào `merged`.
  - Khi xét khoảng tiếp theo `intervals[i]`:
    - Nếu `intervals[i].start <= merged.back().end` (có giao nhau hoặc tiếp giáp): hợp nhất bằng cách mở rộng `merged.back().end = max(merged.back().end, intervals[i].end)`.
    - Ngược lại: thêm `intervals[i]` làm một khoảng độc lập mới trong `merged`.
- **Cấu trúc dữ liệu:** Cấu trúc `Interval(start, end)` và `std::vector<Interval>`.

## 3. Các bước thực hiện giải thuật
1. **Bước 1:** Nếu danh sách `intervals` rỗng, trả về danh sách rỗng.
2. **Bước 2:** Sắp xếp `intervals` tăng dần theo `start` (nếu `start` bằng nhau thì tăng dần theo `end`).
3. **Bước 3:** Đưa `intervals[0]` vào danh sách kết quả `merged`.
4. **Bước 4:** Duyệt `i` từ `1` đến `intervals.size() - 1`:
   - Nếu `intervals[i].start <= merged.back().end`: cập nhật `merged.back().end = std::max(merged.back().end, intervals[i].end)`.
   - Nếu `intervals[i].start > merged.back().end`: đẩy `intervals[i]` vào cuối `merged`.
5. **Bước 5:** Trả về `merged`.

## 4. Phân tích độ phức tạp
- **Độ phức tạp thời gian:** $O(n \log n)$ — Sắp xếp `n` khoảng mất $O(n \log n)$, vòng lặp hợp nhất mất $O(n)$.
- **Độ phức tạp không gian:** $O(n)$ — Lưu bản sao mảng khoảng và danh sách các khoảng đã hợp nhất.

## 5. Test Cases (Input & Output)
| STT | Mô tả | Input | Output mong đợi |
| --- | --- | --- | --- |
| 1 | Nhiều khoảng chồng lấn và tiếp giáp | `[[1, 5], [2, 3], [4, 6], [7, 8], [8, 10], [12, 15]]` | `[[1, 6], [7, 10], [12, 15]]` |
| 2 | Các khoảng lồng nhau, chứa số âm và chưa sắp xếp | `[[2, 5], [-5, 0], [1, 10], [-10, -2], [-3, -1]]` | `[[-10, 0], [1, 10]]` |
| 3 | Trường hợp biên (rỗng và 1 khoảng) | `[]` và `[[3, 7]]` | `[]` và `[[3, 7]]` |

## 6. Hướng dẫn biên dịch và chạy
~~~bash
g++ -std=c++11 -O2 -Wall main.cpp -o main
./main
~~~
