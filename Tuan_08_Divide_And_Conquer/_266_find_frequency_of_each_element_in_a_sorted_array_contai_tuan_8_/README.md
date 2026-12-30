# Bài 266: Find Frequency of each element in a sorted array containing duplicates (Tìm tần suất của mỗi phần tử trong mảng đã sắp xếp có phần tử trùng lặp)

- **Tuần:** Tuần 8 — Divide & Conquer (Array, Divide & Conquer)
- **Thư mục:** `_266_find_frequency_of_each_element_in_a_sorted_array_contai_tuan_8_`
- **Ngôn ngữ:** C++ (chuẩn C++11)

## 1. Mô tả bài toán
Cho một mảng số nguyên `arr` gồm `n` phần tử đã được sắp xếp theo thứ tự tăng dần (có thể chứa các phần tử trùng lặp). Hãy tìm tần suất xuất hiện của từng giá trị phân biệt trong mảng.

## 2. Ý tưởng & Cấu trúc dữ liệu
- Nếu duyệt tuyến tính thì mất $O(n)$, nhưng tận dụng tính chất **mảng đã sắp xếp** kết hợp **Chia để trị (Divide & Conquer)**, ta có thể đạt hiệu năng $O(k \log n)$ với $k$ là số lượng phần tử phân biệt (rất nhanh khi $k \ll n$).
- Trên đoạn `[low, high]`, vì mảng tăng dần nên `arr[low] == arr[high]` xảy ra khi và chỉ khi **toàn bộ đoạn đó chỉ gồm một giá trị duy nhất**. Khi đó ta cộng thẳng `high - low + 1` vào tần suất của `arr[low]` mà không cần chia tiếp.
- Kết quả được lưu vào `std::vector<std::pair<int, int>>`. Vì luôn đệ quy nửa trái trước rồi mới đến nửa phải, các giá trị được thêm vào theo đúng thứ tự tăng dần; nếu phần tử cuối của `freq` đã trùng giá trị `arr[low]` thì chỉ việc cộng dồn số lượng.

## 3. Các bước thực hiện giải thuật
1. **Bước 1:** Khởi tạo vector kết quả `freq` rỗng. Nếu mảng rỗng thì trả về `freq`.
2. **Bước 2:** Gọi hàm đệ quy `countFrequencyRec(arr, 0, n - 1, freq)`.
3. **Bước 3:** Kiểm tra `low > high` để dừng nếu đoạn không hợp lệ.
4. **Bước 4:** Nếu `arr[low] == arr[high]`:
   - Tính `count = high - low + 1`.
   - Nếu `freq` không rỗng và `freq.back().first == arr[low]`, cộng `count` vào `freq.back().second`; ngược lại thêm cặp `(arr[low], count)` vào cuối `freq`.
   - Kết thúc nhánh đệ quy hiện tại.
5. **Bước 5:** Nếu `arr[low] != arr[high]`, tính `mid = low + (high - low) / 2`, gọi đệ quy cho `[low, mid]` rồi đến `[mid + 1, high]`.

## 4. Phân tích độ phức tạp
- **Độ phức tạp thời gian:** $O(k \log n)$ với $k$ là số giá trị phân biệt trong mảng. Mỗi trong số $k - 1$ ranh giới chuyển đổi giá trị chỉ làm tách tối đa $O(\log n)$ đoạn trên cây đệ quy. (Trường hợp xấu nhất khi $k = n$ là $O(n)$ vì cây đệ quy đầy đủ trên $n$ lá chỉ có $2n - 1$ nút).
- **Độ phức tạp không gian:** $O(\log n + k)$ cho ngăn xếp đệ quy và danh sách kết quả.

## 5. Test Cases (Input & Output)
| STT | Mô tả | Input | Output mong đợi |
| --- | --- | --- | --- |
| 1 | Mảng có nhiều phần tử trùng lặp | `[2, 2, 2, 4, 4, 4, 5, 5, 6, 8, 8, 9]` | `{2:3, 4:3, 5:2, 6:1, 8:2, 9:1}` |
| 2 | Trường hợp biên (mảng rỗng, toàn phần tử giống nhau) | `[]` và `[3, 3, 3, 3, 3]` | `{}` và `{3:5}` |
| 3 | Số âm, số 0 và tất cả phân biệt | `[-5, -5, -1, 0, 0, 0, 10]` và `[1, 2, 3, 4, 5]` | `{-5:2, -1:1, 0:3, 10:1}` và `{1:1, 2:1, 3:1, 4:1, 5:1}` |

## 6. Hướng dẫn biên dịch và chạy
~~~bash
g++ -std=c++11 -O2 -Wall main.cpp -o main
./main
~~~
