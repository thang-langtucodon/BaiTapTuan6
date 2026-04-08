Bước 1: Phân tích sơ bộ giải thuật
Bài toán yêu cầu quản lý danh sách file bằng Danh sách liên kết đơn (Singly Linked List).
Cấu trúc dữ liệu: Mỗi Node gồm 2 phần: Data (Thông tin file) và Next (Con trỏ tới node tiếp theo).
Tiêu chí sắp xếp: Thời gian (tăng dần hoặc giảm dần). Ở đây ta sẽ mặc định file mới hơn nằm sau.
Logic xử lý bộ nhớ: Đây là bài toán tối ưu (Greedy). Để tiết kiệm không gian mà vẫn giữ được nhiều file nhất, khi thiếu chỗ ta sẽ ưu tiên xóa file có kích thước nhỏ nhất trước.
Bước 2: Mô tả thuộc tính và hàm
1. Thuộc tính của File và Node:
Name: Tên file (chuỗi ký tự).
Size: Kích thước file (số thực, đơn vị MB).
Date: Thời gian (kiểu nguyên hoặc kiểu thời gian hệ thống).
Next: Con trỏ liên kết.
2. Các hàm cần thực thi:
Init(): Khởi tạo danh sách rỗng.
InsertSorted(): Chèn file vào đúng vị trí dựa trên thời gian.
CalculateTotalSize(): Tổng dung lượng của danh sách.
RemoveSmallest(): Tìm và giải phóng node có size bé nhất.
