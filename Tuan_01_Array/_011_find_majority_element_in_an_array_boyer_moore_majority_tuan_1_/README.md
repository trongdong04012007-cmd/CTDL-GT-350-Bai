# Bài #011: Find majority element in an array (Boyer–Moore majority vote algorithm) (Tìm phần tử chiếm đa số trong mảng bằng thuật toán Boyer–Moore)

- **Tuần:** Tuần 1 — Array
- **Thư mục:** `_011_find_majority_element_in_an_array_boyer_moore_majority_tuan_1_`
- **Ngôn ngữ:** C++ (chuẩn C++11)

## 1. Mô tả bài toán
Cho một mảng số nguyên gồm `n` phần tử. Một phần tử được gọi là **phần tử chiếm đa số (majority element)** nếu nó xuất hiện **nhiều hơn `⌊n / 2⌋` lần** trong mảng.
- **Đầu vào (Input):** Mảng số nguyên `nums` kích thước `n`.
- **Đầu ra (Output):** Trả về trạng thái có tồn tại phần tử chiếm đa số hay không và giá trị của phần tử đó nếu tồn tại.

## 2. Ý tưởng & Cấu trúc dữ liệu
Sử dụng **thuật toán Boyer–Moore Majority Vote** với tư duy loại trừ theo cặp:
- Nếu ta ghép cặp hai phần tử khác nhau bất kỳ rồi loại bỏ cả hai, phần tử chiếm đa số (nếu tồn tại, vì xuất hiện `> n/2` lần) vẫn sẽ còn dư lại sau khi loại trừ hết các cặp khác nhau.
- Ta chỉ cần hai biến nguyên đơn giản: `candidate` (ứng viên hiện tại) và `votes` (bộ đếm số phiếu ròng), không cần dùng mảng phụ hay bảng băm.
- Sau khi chọn được `candidate`, cần một vòng lặp xác minh lại số lần xuất hiện thực tế để xử lý trường hợp mảng không có phần tử chiếm đa số.

## 3. Các bước thực hiện giải thuật
- **Bước 1:** Kiểm tra nếu mảng rỗng (`n == 0`) thì trả về không tìm thấy.
- **Bước 2 (Pha tìm ứng viên):** Khởi tạo `candidate = 0`, `votes = 0`. Duyệt từng phần tử `x` trong mảng:
  - Nếu `votes == 0`, gán `candidate = x` và `votes = 1`.
  - Ngược lại, nếu `x == candidate`, tăng `votes` thêm 1.
  - Ngược lại, giảm `votes` đi 1.
- **Bước 3 (Pha xác minh):** Đếm số lần xuất hiện thực tế `count` của `candidate` trong mảng.
- **Bước 4:** Nếu `count > n / 2`, trả về tìm thấy `candidate`; ngược lại trả về không tìm thấy.

## 4. Phân tích độ phức tạp
- **Độ phức tạp thời gian:** `O(n)` — Thuật toán duyệt mảng đúng 2 lần tuyến tính (1 lần tìm ứng viên và 1 lần xác minh).
- **Độ phức tạp không gian:** `O(1)` — Chỉ sử dụng một số lượng hằng số các biến phụ (`candidate`, `votes`, `count`).

## 5. Test Cases (Input & Output)
| STT | Mô tả | Input | Output mong đợi |
| --- | --- | --- | --- |
| 1 | Trường hợp cơ bản có phần tử đa số | `[2, 8, 7, 2, 2, 5, 2, 3, 1, 2, 2]` | `Found (2)` |
| 2 | Trường hợp hòa (không vượt quá `n/2`) | `[1, 2, 1, 2]` | `Not found` |
| 3 | Mảng có 1 phần tử | `[42]` | `Found (42)` |
| 4 | Mảng rỗng | `[]` | `Not found` |
| 5 | Mảng có số âm chiếm đa số | `[-1, -1, 3, -1, 4, -1]` | `Found (-1)` |

## 6. Hướng dẫn biên dịch và chạy
~~~bash
g++ -std=c++11 -O2 -Wall main.cpp -o main
./main
~~~
