# Bài 310: Construct balanced BST from given keys (Xây dựng BST cân bằng từ tập khóa cho trước)

- **Tuần:** Tuần 10 — BST
- **Thư mục:** `_310_construct_balanced_bst_from_given_keys_tuan_10_`
- **Ngôn ngữ:** C++ (chuẩn C++11)

## 1. Mô tả bài toán
Cho một danh sách các khóa số nguyên `keys` (có thể chưa được sắp xếp và có thể chứa phần tử trùng lặp). Hãy xây dựng một **Cây tìm kiếm nhị phân cân bằng về chiều cao (Height-balanced BST)** từ tập khóa này, trong đó với mọi nút, độ chênh lệch chiều cao giữa cây con trái và cây con phải không vượt quá `1`.

- **Đầu vào:** Mảng số nguyên `keys`.
- **Đầu ra:** Con trỏ gốc `Node*` của cây BST cân bằng.

## 2. Ý tưởng & Cấu trúc dữ liệu
Để BST vừa thỏa mãn tính chất tìm kiếm nhị phân vừa cân bằng chiều cao tối đa:
1. Sắp xếp tập khóa tăng dần bằng `std::sort` và loại bỏ phần tử trùng lặp bằng `std::unique`.
2. Áp dụng chiến lược **Chia để trị (Divide and Conquer)**: chọn phần tử nằm chính giữa đoạn `[left, right]` làm nút gốc hiện tại, nửa bên trái `[left, mid - 1]` tạo thành cây con trái và nửa bên phải `[mid + 1, right]` tạo thành cây con phải. Vì số lượng nút hai bên chênh lệch tối đa `1`, cây thu được luôn cân bằng chiều cao.

## 3. Các bước thực hiện giải thuật
1. **Bước 1:** Nếu mảng `keys` rỗng, trả về `nullptr`.
2. **Bước 2:** Sắp xếp `keys` tăng dần và xóa các phần tử trùng lặp kế tiếp bằng `std::unique`.
3. **Bước 3:** Gọi hàm đệ quy `buildBalancedHelper(keys, 0, n - 1)`:
   - Nếu `left > right`, trả về `nullptr`.
   - Tính `mid = left + (right - left) / 2` và tạo nút gốc `new Node(keys[mid])`.
   - Gán `root->left = buildBalancedHelper(keys, left, mid - 1)`.
   - Gán `root->right = buildBalancedHelper(keys, mid + 1, right)`.
   - Trả về `root`.

## 4. Phân tích độ phức tạp
- **Độ phức tạp thời gian:** $O(N \log N)$ để sắp xếp mảng đầu vào; bước dựng cây cân bằng từ mảng đã sắp xếp chỉ mất $O(N)$.
- **Độ phức tạp không gian:** $O(N)$ cho cây BST và bản sao mảng khóa, cộng thêm $O(\log N)$ cho ngăn xếp đệ quy vì cây luôn cân bằng.

## 5. Test Cases (Input & Output)
| STT | Mô tả | Input | Output mong đợi (Inorder & Chiều cao cân bằng) |
| --- | --- | --- | --- |
| 1 | Mảng chưa sắp xếp chuẩn | `[15, 10, 20, 8, 12, 16, 25]` | `[8, 10, 12, 15, 16, 20, 25]`, chiều cao `3` |
| 2 | Mảng có số âm và trùng lặp | `[5, -3, 10, 5, -10, 0, -3, 7]` | `[-10, -3, 0, 5, 7, 10]`, chiều cao `3` |
| 3 | Mảng 1 phần tử | `[99]` | `[99]`, chiều cao `1` |
| 4 | Mảng rỗng | `[]` | `[]`, chiều cao `0` |

## 6. Hướng dẫn biên dịch và chạy
~~~bash
g++ -std=c++11 -O2 -Wall main.cpp -o main
./main
~~~
