# Bài 303: Construct a Binary Tree from Ancestor Matrix (Xây dựng cây nhị phân từ ma trận tổ tiên)

- **Tuần:** Tuần 9 — Binary Tree
- **Thư mục:** `_303_construct_a_binary_tree_from_ancestor_matrix_tuan_9_`
- **Ngôn ngữ:** C++ (chuẩn C++11)

## 1. Mô tả bài toán
Cho một ma trận vuông $N \times N$ gồm các giá trị `0` và `1` (gọi là ma trận tổ tiên `mat`), trong đó `mat[i][j] = 1` có nghĩa là nút `i` là tổ tiên của nút `j` trong cây nhị phân, ngược lại `mat[i][j] = 0` (với `mat[i][i] = 0`). Các nút được đánh số từ `0` đến `N - 1`. Hãy xây dựng một cây nhị phân hợp lệ thỏa mãn ma trận tổ tiên đã cho.

- **Đầu vào:** Ma trận hai chiều `mat` kích thước $N \times N$.
- **Đầu ra:** Con trỏ gốc `Node*` của cây nhị phân được xây dựng (có thể kiểm chứng bằng cách tái tạo lại ma trận tổ tiên từ cây thu được).

## 2. Ý tưởng & Cấu trúc dữ liệu
Nhận xét quan trọng: trong cây nhị phân, tổng các phần tử trên hàng `i` của ma trận tổ tiên chính là **số lượng hậu duệ** của nút `i`:
- Nút lá có số hậu duệ bằng `0`.
- Nút gốc có số hậu duệ lớn nhất (bằng `N - 1`).
- Mọi tổ tiên luôn có số hậu duệ lớn hơn con cháu của nó.

Do đó, nếu sắp xếp các nút theo thứ tự **tăng dần của số lượng hậu duệ**, ta có thể xây dựng cây theo hướng từ dưới lên (bottom-up). Ta sử dụng `std::multimap<int, int>` để sắp xếp `(số_hậu_duệ, chỉ_số_nút)` và mảng đánh dấu `hasParent` để biết nút con nào đã được gán cha hay chưa.

## 3. Các bước thực hiện giải thuật
1. **Bước 1:** Nếu ma trận rỗng ($N = 0$), trả về `nullptr`.
2. **Bước 2:** Duyệt từng hàng `i` từ `0` đến `N - 1`, tính tổng hàng `sum` và chèn cặp `(sum, i)` vào `std::multimap`.
3. **Bước 3:** Khởi tạo mảng con trỏ `nodes` kích thước `N` (giá trị `nullptr`) và mảng `hasParent` kích thước `N` (giá trị `false`).
4. **Bước 4:** Duyệt qua `std::multimap` theo thứ tự số hậu duệ tăng dần. Với mỗi nút `u`:
   - Cấp phát `nodes[u] = new Node(u)` và cập nhật `root = nodes[u]`.
   - Nếu `u` không phải nút lá (`descCount != 0`), duyệt `v` từ `0` đến `N - 1`: nếu `mat[u][v] == 1` và `!hasParent[v]`, gắn `nodes[v]` làm con trái (nếu trống) hoặc con phải của `nodes[u]`, rồi đánh dấu `hasParent[v] = true`.
5. **Bước 5:** Nút cuối cùng được xử lý trong `multimap` chính là gốc cây; trả về `root`.

## 4. Phân tích độ phức tạp
- **Độ phức tạp thời gian:** $O(N^2)$ — Tính tổng mỗi hàng mất $O(N^2)$, chèn vào `multimap` mất $O(N \log N)$, và vòng lặp gán con cho mỗi nút mất tối đa $O(N^2)$.
- **Độ phức tạp không gian:** $O(N^2)$ để lưu ma trận đầu vào (và $O(N)$ không gian phụ cho `multimap`, `nodes`, `hasParent`, cùng cây kết quả).

## 5. Test Cases (Input & Output)
| STT | Mô tả | Input | Output mong đợi |
| --- | --- | --- | --- |
| 1 | Cây nhị phân 6 nút chuẩn | Ma trận $6 \times 6$ với gốc `5`, `2` là cha `1, 4`; `1` là cha `0`; `4` là cha `3` | Cây có gốc `5`, ma trận tổ tiên tái tạo khớp hoàn toàn |
| 2 | Cây chỉ có 1 nút | Ma trận $1 \times 1$: `[[0]]` | Cây có gốc `0`, ma trận tổ tiên tái tạo khớp `[[0]]` |
| 3 | Cây lệch phải 4 nút (`0->1->2->3`) | Ma trận $4 \times 4$ tam giác trên | Cây có gốc `0`, ma trận tổ tiên tái tạo khớp đầu vào |
| 4 | Ma trận rỗng | Ma trận $0 \times 0$ | Cây rỗng (`nullptr`) |

## 6. Hướng dẫn biên dịch và chạy
~~~bash
g++ -std=c++11 -O2 -Wall main.cpp -o main
./main
~~~
