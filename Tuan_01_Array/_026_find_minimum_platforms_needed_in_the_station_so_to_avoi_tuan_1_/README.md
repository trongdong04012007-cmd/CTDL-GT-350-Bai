# Bài 026: Find minimum platforms needed in the station so to avoid any delay in arrival of any train (Tìm số sân ga tối thiểu cần thiết để tàu không bị trễ)

- **Tuần:** Tuần 1 — Array
- **Thư mục:** `_026_find_minimum_platforms_needed_in_the_station_so_to_avoi_tuan_1_`
- **Ngôn ngữ:** C++ (chuẩn C++11)

## 1. Mô tả bài toán
Cho hai mảng số nguyên `arrivals` và `departures` có cùng kích thước `n`, lần lượt biểu diễn thời gian đến và thời gian rời ga của `n` chuyến tàu trong ngày (ví dụ dạng `HHMM` như `900` tương ứng `09:00`). Hãy tìm số sân ga tối thiểu cần có tại nhà ga sao cho không có chuyến tàu nào phải chờ khi đến ga.

*(Quy ước: Nếu một tàu đến đúng thời điểm một tàu khác rời ga `arrival <= departure`, hai tàu không dùng chung sân ga tại thời điểm đó nên cần thêm sân ga.)*

- **Đầu vào (Input):** Hai mảng số nguyên `arrivals` và `departures` cùng kích thước `n`.
- **Đầu ra (Output):** Số nguyên là số lượng sân ga tối thiểu cần thiết.

## 2. Ý tưởng & Cấu trúc dữ liệu
Số sân ga cần tại một thời điểm chính là số tàu đang đồng thời có mặt tại nhà ga. Thay vì gán từng tàu cụ thể vào sân ga, ta chỉ cần quan tâm đến **trình tự các sự kiện tàu đến và tàu đi** theo thời gian:
- Sắp xếp tăng dần mảng `arrivals` và mảng `departures` một cách độc lập.
- Dùng kỹ thuật **Hai con trỏ (Two Pointers)** mô phỏng quá trình quét thời gian (Sweep Line):
  - Khi sự kiện tiếp theo là tàu đến (`arrivals[i] <= departures[j]`), số tàu đang ở ga tăng thêm `1`.
  - Khi sự kiện tiếp theo là tàu rời đi (`arrivals[i] > departures[j]`), số tàu đang ở ga giảm đi `1`.
- Giá trị cực đại của số tàu đang có mặt tại ga chính là đáp án.

**Cấu trúc dữ liệu:** `std::vector<int>` và hai con trỏ chỉ số `i`, `j`.

## 3. Các bước thực hiện giải thuật
1. **Bước 1:** Nếu `n == 0` (không có chuyến tàu nào), trả về `0`.
2. **Bước 2:** Sắp xếp mảng `arrivals` tăng dần và mảng `departures` tăng dần bằng `std::sort`.
3. **Bước 3:** Khởi tạo `platformsNeeded = 0`, `maxPlatforms = 0`, `i = 0`, `j = 0`.
4. **Bước 4:** Lặp khi `i < n` và `j < n`:
   - Nếu `arrivals[i] <= departures[j]`: tăng `platformsNeeded`, cập nhật `maxPlatforms = max(maxPlatforms, platformsNeeded)`, tăng `i`.
   - Ngược lại: giảm `platformsNeeded`, tăng `j`.
5. **Bước 5:** Trả về `maxPlatforms`.

## 4. Phân tích độ phức tạp
- **Độ phức tạp thời gian:** $O(n \log n)$ — Chi phí lớn nhất đến từ việc sắp xếp hai mảng độ dài `n`; vòng lặp hai con trỏ chỉ tốn $O(n)$.
- **Độ phức tạp không gian:** $O(n)$ nếu sao chép mảng đầu vào để giữ nguyên dữ liệu gốc (hoặc $O(1)$ không gian phụ nếu cho phép sắp xếp trực tiếp tại chỗ).

## 5. Test Cases (Input & Output)
| STT | Mô tả | Input (`Arr`, `Dep`) | Output mong đợi |
| --- | --- | --- | --- |
| 1 | Lịch trình kinh điển có chồng chéo | `Arr: [900, 940, 950, 1100, 1500, 1800]`, `Dep: [910, 1200, 1120, 1130, 1900, 2000]` | `3` |
| 2 | Các tàu hoàn toàn nối tiếp nhau | `Arr: [900, 1000, 1100]`, `Dep: [930, 1030, 1130]` | `1` |
| 3 | Không có tàu nào | `Arr: []`, `Dep: []` | `0` |
| 4 | Chỉ có 1 chuyến tàu | `Arr: [830]`, `Dep: [915]` | `1` |
| 5 | Tàu đến trùng đúng giờ tàu khác đi | `Arr: [900, 1000]`, `Dep: [1000, 1100]` | `2` |
| 6 | Tất cả tàu chồng chéo, đầu vào chưa sắp xếp | `Arr: [130, 100, 120, 110]`, `Dep: [200, 500, 300, 400]` | `4` |

## 6. Hướng dẫn biên dịch và chạy
~~~bash
g++ -std=c++11 -O2 -Wall main.cpp -o main
./main
~~~
