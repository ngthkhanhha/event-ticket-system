# 🎟️ TicketCore: Hệ Thống Phân Phối Vé Sự Kiện Chịu Tải Cao

![C++20](https://img.shields.io/badge/C++-20-blue.svg?style=flat-square)
![Architecture](https://img.shields.io/badge/Architecture-SOLID-success.svg?style=flat-square)
![Status](https://img.shields.io/badge/Status-In_Progress-orange.svg?style=flat-square)

---

## 🎯 Project Overview

Dự án này ra đời nhằm giải quyết một trong những bài toán hóc búa nhất trong ngành thương mại điện tử: **sự cố sập nguồn và quá tải khi mở bán vé cho các liveshow lớn**. 

Khi hàng ngàn (thậm chí hàng triệu) người hâm mộ cùng truy cập vào hệ thống trong cùng một giây để tranh giành một số lượng vé có hạn, hệ thống cần đảm bảo ba yếu tố:
1. Hoạt động mượt mà, không bị sập.
2. Tuyệt đối không để xảy ra tình trạng "Double-Booking" (2 người mua cùng 1 vé).
3. Đảm bảo tính công bằng (First-Come, First-Served).

## 🏗️ System Architecture

Luồng đi của dữ liệu trong hệ thống được thiết kế tối giản nhưng chặt chẽ, tuân thủ nguyên lý SOLID:

1. **Request Nhận Diện**: Khi User chọn một ghế/vé (ticketId), hệ thống sẽ đẩy request xuống `TicketService`.
2. **Kiểm Tra Trạng Thái (Database Read)**: `ITicketRepository` truy vấn Database để kiểm tra xem vé có còn ở trạng thái `Available` hay không, đồng thời mang theo giá trị `version` hiện tại của vé lên RAM.
3. **Thực Hiện Khóa (Database Update)**: `TicketService` ra lệnh đổi trạng thái vé thành `Pending` kèm theo điều kiện khớp `version` cũ. Dữ liệu chạy xuống DB để thực hiện một Atomic Update.
4. **Tạo Đơn Hàng (Transaction/Order)**: Nếu Update trả về thành công (nghĩa là user này nhanh tay nhất), hệ thống tiếp tục gọi `IOrderRepository` để tạo một `Order` với trạng thái `Pending` cho user tiến hành thanh toán.
5. **Xử Lý Xung Đột**: Nếu 2 user cùng tranh 1 vé, chỉ 1 lệnh Update chạy qua trước được Database ghi nhận (version tăng lên 1). User đến sau bị trượt (phiên bản không khớp), Service sẽ tiếp nhận lỗi và cho phép tiến hành tìm vé khác (Retry) hoặc báo lỗi cho người dùng.

## 🧠 Key Technical Decisions

- **Sử Dụng Modern C++ (C++20)**: 
  Được chọn vì tốc độ thực thi (Performance) cực cao và kiểm soát bộ nhớ chặt chẽ. Hệ thống dùng triệt để `std::shared_ptr` và `std::optional` nhằm loại trừ rủi ro Memory Leak và Null Pointer Exception thường gặp ở các ngôn ngữ khác.
- **Cơ Chế Optimistic Locking (Khóa Lạc Quan)**: 
  Thay vì dùng Pessimistic Locking (Khóa cứng bảng/dòng) làm giảm nghiêm trọng khả năng mở rộng (Scalability) do tạo ra hàng chờ khổng lồ tại database, hệ thống chỉ dùng một biến `version`. Điều này cho phép database xử lý song song hàng nghìn lượt Request đọc dữ liệu mà không bị thắt cổ chai, và chỉ phân giải xung đột vào khoảnh khắc Update.
- **Interface-Based Design**: Việc dùng `IRepository` giúp tách biệt hoàn toàn Logic Nghiệp Vụ ra khỏi Database engine.

## 🚀 Getting Started

Yêu cầu máy tính có cài đặt trình biên dịch C++20 và CMake. Chạy các lệnh sau trong terminal để biên dịch dự án:

```bash
# 1. Tạo thư mục build
mkdir build

# 2. Di chuyển vào thư mục build
cd build

# 3. Tạo cấu hình bằng CMake
cmake ..

# 4. Tiến hành biên dịch mã nguồn
make
```

## 📊 Project Status

- [x] **Cấu trúc Model & Entity**: Đã hoàn thành.
- [x] **Interface Layer**: Đã hoàn thành (Thiết kế `IRepository`).
- [x] **Service Layer**: Đã hoàn thành (Xử lý giao dịch mua vé tại `TicketService`).
- [ ] **Database Integration**: Đang tiến hành kết nối với hệ quản trị CSDL thực tế.
- [ ] **REST API / Controller**: Lên kế hoạch mở cổng kết nối cho Client.