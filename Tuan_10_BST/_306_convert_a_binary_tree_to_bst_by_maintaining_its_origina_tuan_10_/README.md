# Bài 306: Convert a Binary Tree to BST by maintaining its original structure (Chuyển đổi cây nhị phân thành BST giữ nguyên cấu trúc)

- **Tuần:** Tuần 10 — BST
- **Thư mục:** `_306_convert_a_binary_tree_to_bst_by_maintaining_its_origina_tuan_10_`
- **Ngôn ngữ:** C++ (chuẩn C++11)

## 1. Mô tả bài toán
Cho một cây nhị phân bất kỳ. Hãy chuyển đổi cây nhị phân này thành một **Cây tìm kiếm nhị phân (BST)** sao cho **hình dạng/cấu trúc ban đầu** (liên kết cha-con trái/phải của các nút) được giữ nguyên hoàn toàn, chỉ thay đổi giá trị bên trong các nút.

- **Đầu vào:** Con trỏ gốc `Node* root` của cây nhị phân.
- **Đầu ra:** Cây đã được cập nhật giá trị các nút thành một BST hợp lệ với cấu trúc giữ nguyên.

## 2. Ý tưởng & Cấu trúc dữ liệu
Tính chất cốt lõi của BST là phép duyệt trung thứ tự (**Inorder traversal**: Trái - Gốc - Phải) luôn tạo ra dãy giá trị **tăng dần**.

Vì cấu trúc cây phải được giữ nguyên, ta chỉ cần:
1. Thu thập tất cả giá trị hiện có của cây vào một `std::vector<int>`.
2. Sắp xếp mảng giá trị đó theo thứ tự tăng dần.
3. Duyệt lại cây đúng theo thứ tự Inorder và gán lần lượt từng giá trị đã sắp xếp vào các nút.

## 3. Các bước thực hiện giải thuật
1. **Bước 1:** Nếu `root == nullptr`, kết thúc hàm ngay.
2. **Bước 2:** Dùng hàm `storeInorder(root, vals)` để lưu toàn bộ giá trị các nút vào `std::vector<int> vals`.
3. **Bước 3:** Gọi `std::sort(vals.begin(), vals.end())` để sắp xếp các giá trị tăng dần.
4. **Bước 4:** Khởi tạo chỉ số `idx = 0`, gọi `assignInorder(root, vals, idx)` duyệt theo thứ tự Inorder để gán `root->data = vals[idx++]`.

## 4. Phân tích độ phức tạp
- **Độ phức tạp thời gian:** $O(N \log N)$ với $N$ là số nút của cây (duyệt cây mất $O(N)$, sắp xếp mảng mất $O(N \log N)$).
- **Độ phức tạp không gian:** $O(N)$ cho mảng `vals` lưu giá trị các nút và $O(H)$ cho ngăn xếp đệ quy.

## 5. Test Cases (Input & Output)
| STT | Mô tả | Input (Inorder ban đầu) | Output mong đợi (Inorder & Cấu trúc) |
| --- | --- | --- | --- |
| 1 | Cây nhị phân 5 nút cơ bản | `[8, 2, 4, 10, 7]` | `[2, 4, 7, 8, 10]`, cấu trúc giữ nguyên |
| 2 | Cây lệch trái chứa số âm | `[0, 12, -3, 5]` | `[-3, 0, 5, 12]`, cấu trúc giữ nguyên |
| 3 | Cây 1 nút | `[42]` | `[42]`, cấu trúc giữ nguyên |
| 4 | Cây rỗng | `[]` | `[]`, cấu trúc giữ nguyên |

## 6. Hướng dẫn biên dịch và chạy
~~~bash
g++ -std=c++11 -O2 -Wall main.cpp -o main
./main
~~~
