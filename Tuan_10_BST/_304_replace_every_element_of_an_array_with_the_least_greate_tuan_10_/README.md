# Bài 304: Replace every element of an array with the least greater element on its right (Thay thế mỗi phần tử bằng phần tử lớn hơn nhỏ nhất ở bên phải)

- **Tuần:** Tuần 10 — BST
- **Thư mục:** `_304_replace_every_element_of_an_array_with_the_least_greate_tuan_10_`
- **Ngôn ngữ:** C++ (chuẩn C++11)

## 1. Mô tả bài toán
Cho một mảng số nguyên `arr` gồm `N` phần tử. Hãy thay thế mỗi phần tử `arr[i]` bằng **phần tử nhỏ nhất trong số các phần tử lớn hơn hẳn nó nằm ở bên phải** (`j > i` và `arr[j] > arr[i]`). Nếu không có phần tử nào bên phải lớn hơn `arr[i]`, thay thế bằng `-1`.

- **Đầu vào:** Mảng số nguyên `arr`.
- **Đầu ra:** Mảng kết quả sau khi thay thế từng phần tử.

## 2. Ý tưởng & Cấu trúc dữ liệu
Nếu duyệt **ngược từ phải sang trái** và chèn lần lượt các phần tử vào một **Cây tìm kiếm nhị phân (BST)**, thì tại thời điểm xét `arr[i]`, cây BST chứa đúng tập hợp các phần tử nằm ở bên phải `arr[i]`.

Trong quá trình chèn `arr[i]` vào BST:
- Mỗi khi đi sang nhánh trái (tức `arr[i] < root->data`), giá trị `root->data` hiện tại lớn hơn `arr[i]` và là ứng viên tốt hơn (nhỏ hơn) cho phần tử kế cận lớn hơn (`inorder successor`), nên ta cập nhật `successor = root->data`.
- Khi đi sang nhánh phải (`arr[i] > root->data`), `successor` giữ nguyên.
- Nếu gặp giá trị bằng nhau (`arr[i] == root->data`), không cập nhật `successor` (vì cần lớn hơn hẳn) mà tiếp tục xét nhánh phải để tìm phần tử lớn hơn gần nhất nếu có.

## 3. Các bước thực hiện giải thuật
1. **Bước 1:** Khởi tạo mảng kết quả `result` kích thước `N` với giá trị mặc định `-1`, và con trỏ `root = nullptr`.
2. **Bước 2:** Duyệt chỉ số `i` từ `N - 1` về `0`:
   - Khởi tạo `successor = -1`.
   - Gọi hàm `insertAndFindSuccessor(root, arr[i], successor)` để chèn `arr[i]` vào BST đồng thời cập nhật `successor`.
   - Gán `result[i] = successor`.
3. **Bước 3:** Giải phóng bộ nhớ toàn bộ BST và trả về mảng `result`.

## 4. Phân tích độ phức tạp
- **Độ phức tạp thời gian:** Trung bình $O(N \log N)$ nếu BST tương đối cân bằng; trường hợp xấu nhất $O(N^2)$ khi mảng đầu vào đã sắp xếp tăng/giảm làm BST bị lệch thành danh sách liên kết.
- **Độ phức tạp không gian:** $O(N)$ để lưu trữ các nút của BST và mảng kết quả.

## 5. Test Cases (Input & Output)
| STT | Mô tả | Input | Output mong đợi |
| --- | --- | --- | --- |
| 1 | Mảng nhiều phần tử chuẩn | `[8, 58, 71, 18, 31, 32, 63, 92, 43, 3, 91, 93, 25, 80, 28]` | `[18, 63, 80, 25, 32, 43, 80, 93, 80, 25, 93, -1, 28, -1, -1]` |
| 2 | Mảng giảm dần hoàn toàn | `[50, 40, 30, 20, 10]` | `[-1, -1, -1, -1, -1]` |
| 3 | Mảng có số âm và trùng lặp | `[-5, 5, 5, -10, 0, 5, 10]` | `[0, 10, 10, 0, 5, 10, -1]` |
| 4 | Mảng rỗng | `[]` | `[]` |

## 6. Hướng dẫn biên dịch và chạy
~~~bash
g++ -std=c++11 -O2 -Wall main.cpp -o main
./main
~~~
