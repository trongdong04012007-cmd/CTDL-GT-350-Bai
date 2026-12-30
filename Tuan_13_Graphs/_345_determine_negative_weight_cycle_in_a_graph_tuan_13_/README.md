# Bài 345: Determine negative-weight cycle in a graph (Xác định chu trình có trọng số âm trong đồ thị)

- **Tuần:** Tuần 13 — Graphs
- **Thư mục:** `_345_determine_negative_weight_cycle_in_a_graph_tuan_13_`
- **Ngôn ngữ:** C++ (chuẩn C++11)

## 1. Mô tả bài toán
Cho một đồ thị có hướng, có trọng số gồm $V$ đỉnh và $E$ cạnh (đồ thị có thể **không liên thông**). Yêu cầu xác định xem đồ thị có chứa bất kỳ chu trình nào có tổng trọng số âm hay không, và nếu có thì chỉ ra một chu trình âm cụ thể.

- **Đầu vào (Input):** Số đỉnh $V$ và danh sách cạnh `edges`.
- **Đầu ra (Output):** `true` (kèm danh sách đỉnh tạo thành chu trình âm) nếu đồ thị có chu trình âm, ngược lại `false`.

## 2. Ý tưởng & Cấu trúc dữ liệu
Nếu chạy Bellman-Ford thông thường chỉ từ một đỉnh `0`, thuật toán sẽ bỏ sót các chu trình âm nằm ở thành phần liên thông khác không đi tới được từ `0`. Để phát hiện chu trình âm ở **mọi thành phần liên thông**:
- Ta tưởng tượng thêm một đỉnh nguồn ảo nối tới tất cả $V$ đỉnh với cạnh trọng số `0`, tương đương với việc **khởi tạo `dist[i] = 0` cho mọi đỉnh $i \in [0, V - 1]$**.
- Chạy thuật toán Bellman-Ford (quy hoạch động) đúng $V$ lượt nới lỏng trên toàn bộ tập cạnh `std::vector<Edge>`, lưu vết qua mảng `parent`.
- Nếu ở lượt thứ $V$ vẫn còn ít nhất một đỉnh `lastUpdated` được cập nhật, đồ thị chắc chắn có chu trình âm. Đi lùi $V$ bước theo `parent` từ `lastUpdated` để chắc chắn rơi vào bên trong chu trình, rồi lần theo `parent` để trích xuất các đỉnh của chu trình.

## 3. Các bước thực hiện giải thuật
1. **Bước 1 (Khởi tạo):** Nếu $V \le 0$ trả về `false`. Khởi tạo `dist` toàn `0` và `parent` toàn `-1`.
2. **Bước 2 (Nới lỏng $V$ lượt):** Lặp $V$ lần; trong mỗi lượt đặt `lastUpdated = -1`, duyệt mọi cạnh $(u, v, w)$. Nếu `dist[u] + w < dist[v]`, cập nhật `dist[v] = dist[u] + w`, `parent[v] = u`, `lastUpdated = v`. Nếu sau một lượt mà `lastUpdated == -1` thì không có chu trình âm, trả về `false`.
3. **Bước 3 (Truy vết chu trình âm):** Nếu kết thúc lượt thứ $V$ mà `lastUpdated != -1`, đặt `y = lastUpdated` và lùi `y = parent[y]` đúng $V$ lần để đưa `y` vào hẳn trong chu trình âm.
4. **Bước 4 (Khôi phục chu trình):** Xuất phát từ `y`, đi ngược `parent` cho đến khi quay lại `y`, đảo ngược danh sách để thu được chu trình đúng chiều cạnh và trả về `true`.

## 4. Phân tích độ phức tạp
- **Độ phức tạp thời gian:** $O(V \cdot E)$ do tối đa $V$ lượt duyệt qua $E$ cạnh.
- **Độ phức tạp không gian:** $O(V + E)$ cho danh sách cạnh, `dist`, `parent` và mảng kết quả chu trình.

## 5. Test Cases (Input & Output)
| STT | Mô tả | Input | Output mong đợi |
| --- | --- | --- | --- |
| 1 | Đồ thị liên thông có chu trình âm | `V=4`, chu trình `1->2->3->1` tổng `-2` | `hasNeg=true`, chu trình hợp lệ |
| 2 | Đồ thị không liên thông, chu trình âm ở thành phần `{2,3,4}` | `V=5`, cạnh `(0,1,3)` và chu trình `2->3->4->2` tổng `-2` | `hasNeg=true`, chu trình hợp lệ |
| 3 | Đồ thị có cạnh âm nhưng tổng chu trình dương & đồ thị rỗng | `V=4` (chu trình `+4`) và `V=0` | `hasNeg=false` |

## 6. Hướng dẫn biên dịch và chạy
~~~bash
g++ -std=c++11 -O2 -Wall main.cpp -o main
./main
~~~
