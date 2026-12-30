# Bài 083: Run Length Encoding (RLE) data compression algorithm (Thuật toán nén dữ liệu Run Length Encoding)

- **Tuần:** Tuần 2 — String
- **Thư mục:** `_083_run_length_encoding_rle_data_compression_algorithm_tuan_2_`
- **Ngôn ngữ:** C++ (chuẩn C++11)

## 1. Mô tả bài toán
Cho một chuỗi ký tự `input`. Hãy cài đặt thuật toán **Run Length Encoding (RLE)** để nén chuỗi bằng cách thay thế mỗi dãy các ký tự giống nhau liên tiếp bằng số lần xuất hiện kèm theo chính ký tự đó theo định dạng `<số_lần><ký_tự>`.

- **Đầu vào (Input):** Chuỗi ký tự `input` (ví dụ: `"ABBCCCDDDD"`).
- **Đầu ra (Output):** Chuỗi đã được nén theo chuẩn RLE (ví dụ: `"1A2B3C4D"`). Đồng thời cài đặt thêm hàm giải nén `decodeRLE` để kiểm chứng tính toàn vẹn dữ liệu (khi chuỗi gốc không chứa chữ số).

## 2. Ý tưởng & Cấu trúc dữ liệu
- **Ý tưởng:** Vì các ký tự giống nhau nằm liên tiếp nhau, ta chỉ cần duyệt tuyến tính một lần từ trái sang phải (kỹ thuật hai con trỏ / đếm nhóm liên tiếp). Mỗi khi gặp một ký tự mới, ta đếm xem nó xuất hiện liên tiếp bao nhiêu lần rồi nối `<count><char>` vào chuỗi kết quả.
- **Cấu trúc dữ liệu:** Sử dụng `std::string` để lưu chuỗi vào/ra và `std::ostringstream` để chuyển đổi số nguyên `count` sang chuỗi một cách an toàn trên chuẩn C++11.

## 3. Các bước thực hiện giải thuật
1. **Bước 1:** Kiểm tra trường hợp biên: nếu `input` rỗng thì trả về chuỗi rỗng `""`.
2. **Bước 2:** Khởi tạo chuỗi kết quả `encoded` rỗng và con trỏ chỉ số `i = 0`.
3. **Bước 3:** Trong khi `i < n` (`n` là độ dài chuỗi):
   - Lưu ký tự hiện tại `currentChar = input[i]` và đặt `count = 0`.
   - Tăng `count` và `i` trong khi `i < n` và `input[i] == currentChar`.
   - Chuyển `count` thành chuỗi và nối `count` cùng `currentChar` vào cuối `encoded`.
4. **Bước 4:** Trả về chuỗi `encoded`. (Ở hàm `decodeRLE`, đọc lần lượt các chữ số để khôi phục `count`, sau đó nối `count` lần ký tự đứng ngay sau vào kết quả).

## 4. Phân tích độ phức tạp
- **Độ phức tạp thời gian:** $O(n)$ với $n$ là độ dài chuỗi đầu vào, vì mỗi ký tự được duyệt qua đúng một lần.
- **Độ phức tạp không gian:** $O(n)$ (không tính bộ nhớ chuỗi kết quả trả về thì là $O(1)$ không gian phụ; trong trường hợp xấu nhất không có ký tự nào lặp liên tiếp, chuỗi nén có độ dài $2n$).

## 5. Test Cases (Input & Output)
| STT | Mô tả | Input | Output mong đợi |
| --- | --- | --- | --- |
| 1 | Chuỗi cơ bản nhiều nhóm lặp dài | `"WWWWWWWWWWWWBWWWWWWWWWWWWBBBWWWWWWWWWWWWWWWWWWWWWWWWB"` | `"12W1B12W3B24W1B"` |
| 2 | Trường hợp biên: chuỗi rỗng và 1 ký tự | `""` và `"X"` | `""` và `"1X"` |
| 3 | Chuỗi không có ký tự lặp liên tiếp | `"ABCDA"` | `"1A1B1C1D1A"` |
| 4 | Chuỗi các nhóm tăng dần độ dài | `"ABBCCCDDDD"` | `"1A2B3C4D"` |

## 6. Hướng dẫn biên dịch và chạy
~~~bash
g++ -std=c++11 -O2 -Wall main.cpp -o main
./main
~~~
