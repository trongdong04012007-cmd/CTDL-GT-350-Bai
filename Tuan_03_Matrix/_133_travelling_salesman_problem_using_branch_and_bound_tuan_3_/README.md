# Bài 133: Travelling Salesman Problem using Branch and Bound (Bài toán Người du lịch sử dụng Nhánh cận)

- **Tuần:** Tuần 3 — Matrix
- **Thư mục:** `_133_travelling_salesman_problem_using_branch_and_bound_tuan_3_`
- **Ngôn ngữ:** C++ (chuẩn C++11)

## 1. Mô tả bài toán
Cho một đồ thị có hướng có trọng số biểu diễn dưới dạng ma trận chi phí $N \times N$ (`costMatrix`), trong đó `costMatrix[i][j]` là chi phí đi từ thành phố `i` tới thành phố `j` (`INF` nếu không có đường đi trực tiếp). Xuất phát từ thành phố `0`, hãy tìm hành trình đi qua **mỗi thành phố đúng một lần** rồi quay trở lại thành phố `0` sao cho tổng chi phí là nhỏ nhất.

- **Đầu vào (Input):** Ma trận chi phí $N \times N$.
- **Đầu ra (Output):** Chi phí tối thiểu `minCost` và chu trình tối ưu `path` (trả về `-1` và danh sách rỗng nếu không tồn tại chu trình Hamilton).

## 2. Ý tưởng & Cấu trúc dữ liệu
Bài toán được giải tối ưu bằng kỹ thuật **Nhánh cận (Branch and Bound)** dựa trên **Ma trận chi phí rút gọn (Reduced Cost Matrix)** và **Hàng đợi ưu tiên cực tiểu (`std::priority_queue` Min-Heap)**:
- **Rút gọn ma trận:** Trừ mỗi hàng cho phần tử nhỏ nhất của hàng đó, rồi trừ mỗi cột cho phần tử nhỏ nhất của cột đó. Tổng các giá trị đã trừ chính là **cận dưới (lower bound)** của chi phí đi từ trạng thái hiện tại.
- **Mở rộng trạng thái tốt nhất (Least-Cost Branch and Bound):** Hàng đợi ưu tiên luôn lấy ra nút có cận dưới `cost` nhỏ nhất. Nếu nút có cận dưới $\ge$ chi phí hành trình hợp lệ tốt nhất đã tìm được (`bestCost`), ta cắt tỉa toàn bộ các nhánh còn lại.
- Khi đi cạnh `i -> j`, ta vô hiệu hóa hàng `i`, cột `j` và đặt `M[j][0] = INF` để ngăn hình thành chu trình con quay về `0` quá sớm.

## 3. Các bước thực hiện giải thuật
1. **Bước 1:** Xử lý trường hợp biên ($N = 0$ hoặc $N = 1$).
2. **Bước 2:** Tạo nút gốc tại đỉnh `0`, đặt đường chéo chính bằng `INF`, rút gọn ma trận gốc để tính cận dưới `root.cost` và đưa vào Min-Heap `pq`.
3. **Bước 3:** Lặp khi `pq` chưa rỗng:
   - Lấy nút `minNode` có `cost` nhỏ nhất. Nếu `minNode.cost >= bestCost`, dừng (cắt nhánh).
   - Nếu `minNode.level == N - 1` (đã đi qua đủ $N$ đỉnh), kiểm tra cạnh quay về `0`; nếu hợp lệ, tính tổng chi phí thực tế và cập nhật `bestCost`, `bestPath`.
   - Ngược lại, với mỗi đỉnh `j` khả dĩ (`reducedMatrix[i][j] < INF`), tạo nút con `child`: gán hàng `i`, cột `j` và ô `(j, 0)` bằng `INF`, rút gọn lại ma trận con để tính `child.cost = minNode.cost + edgeReducedCost + reduceMatrix(child)`. Nếu `child.cost < bestCost`, đẩy `child` vào `pq`.
4. **Bước 4:** Trả về `{bestCost, bestPath}` (hoặc `{-1, {}}` nếu không có chu trình hợp lệ).

## 4. Phân tích độ phức tạp
- **Độ phức tạp thời gian:** Trường hợp xấu nhất theo lý thuyết vẫn là $O(N^2 \cdot N!)$ do bài toán TSP là NP-hard, nhưng trong thực tế kỹ thuật rút gọn ma trận giúp cắt tỉa phần lớn không gian tìm kiếm, nhanh hơn rất nhiều so với vét cạn.
- **Độ phức tạp không gian:** $O(N^2 \cdot S)$ với $S$ là số nút đang lưu đồng thời trong hàng đợi ưu tiên (mỗi nút lưu một ma trận $N \times N$).

## 5. Test Cases (Input & Output)
| STT | Mô tả | Input | Output mong đợi |
| --- | --- | --- | --- |
| 1 | Ma trận 4 thành phố đối xứng | `[[INF,10,15,20],[10,INF,35,25],[15,35,INF,30],[20,25,30,INF]]` | `cost = 80` |
| 2 | Ma trận 5 thành phố đối xứng | `[[INF,10,8,9,7],[10,INF,10,5,6],[8,10,INF,8,9],[9,5,8,INF,6],[7,6,9,6,INF]]` | `cost = 34` |
| 3 | Ma trận 4 thành phố bất đối xứng | `[[INF,2,9,10],[1,INF,6,4],[15,7,INF,8],[6,3,12,INF]]` | `cost = 21`, `0 -> 2 -> 3 -> 1 -> 0` |
| 4 | Đồ thị không có chu trình Hamilton | `[[INF,5,INF],[INF,INF,5],[INF,5,INF]]` | `cost = -1` |

## 6. Hướng dẫn biên dịch và chạy
~~~bash
g++ -std=c++11 -O2 -Wall main.cpp -o main
./main
~~~
