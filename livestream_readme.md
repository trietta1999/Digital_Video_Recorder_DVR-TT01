# Hệ thống Phát sóng Trực tiếp (Video Livestream)

## 1. Tổng quan
Tính năng Video Livestream được tích hợp vào hệ thống máy ghi hình (DVR-TT01), cho phép người dùng phát sóng trực tiếp hình ảnh và âm thanh từ cổng HDMI lên các nền tảng trực tuyến (như YouTube, Twitch, Facebook,...). Đồng thời, hệ thống cung cấp màn hình xem trước (preview) ngay trên ứng dụng điều khiển, giúp người dùng dễ dàng theo dõi chất lượng luồng phát.

## 2. Kiến trúc Tổng thể
Hệ thống được thiết kế theo cơ chế đồng bộ, chia làm ba phân hệ hoạt động liền mạch:
- **Cổng Quản trị Cấu hình:** Một giao diện web cục bộ an toàn, cho phép thiết lập và quản lý luồng phát.
- **Giao diện Người dùng (UI):** Bảng điều khiển chính trên màn hình, tự động cập nhật biểu tượng và trạng thái theo cấu hình phát sóng.
- **Lõi Xử lý & Phân phối Hình ảnh:** Phân hệ ngầm chịu trách nhiệm thu nhận hình ảnh, nén dữ liệu, tối ưu hóa hệ điều hành và phân phối luồng phát.

## 3. Chi tiết Các chức năng Cốt lõi

### 3.1. Cổng Quản trị Cấu hình (Giao diện Web)
- Hệ thống cung cấp một trang quản lý nội bộ được bảo mật bằng tài khoản và mật khẩu định danh theo máy, sử dụng port mạng `1235`.
- Tại đây, người dùng có thể dễ dàng điền đường dẫn máy chủ phát sóng (URL), Khóa luồng (Stream Key) và gạt công tắc Bật/Tắt chế độ Livestream một cách trực quan.

![](Doc_images/livestream_config_web.png)


### 3.2. Giao diện Bảng điều khiển Tương tác
- **Nhận diện thông minh:** Ngay khi chế độ Livestream được bật từ cổng cấu hình, giao diện ứng dụng sẽ tự động thay đổi biểu tượng nút "Ghi hình" (Record) thành biểu tượng "Phát sóng" (Cast).

> Livestream mode đang tắt
![](Doc_images/livestream_off.png)

> Livestream mode đang bật
![](Doc_images/livestream_on.png)



- **Kiểm tra kết nối chủ động:** Khi người dùng bắt đầu phát sóng, hệ thống không chạy ngay mà tự động tiến hành một vòng kiểm tra tín hiệu mạng và độ trễ ngầm để đảm bảo đường truyền ổn định, thời gian kiểm tra là 1 phút, không có hiển thị thông báo xử lý.

### 3.3. Xử lý Phân phối Luồng Kép (Dual-Stream)
Hệ thống sử dụng công nghệ xử lý đa phương tiện mạnh mẽ để nhân đôi luồng tín hiệu camera và âm thanh mà không làm giảm chất lượng:
  - **Luồng 1 (Phát sóng):** Được nén ở chuẩn chất lượng cao và băng thông phù hợp, sau đó đẩy lên máy chủ mạng.
  - **Luồng 2 (Xem trước):** Được tối ưu độ trễ xuống mức cực thấp, truyền trực tiếp trở lại màn hình hiển thị của người dùng để giám sát thời gian thực.

### 3.4. Hệ thống Tối ưu hóa Hiệu năng Tự động
Khi tính năng phát sóng kích hoạt, ứng dụng sẽ tự động điều chỉnh hệ điều hành:
  - Tạm thời giới hạn tài nguyên của các chương trình quét virus hoặc ứng dụng chạy ngầm.
  - Vô hiệu hóa các tính năng ghi hình màn hình mặc định của hệ điều hành để tránh xung đột thiết bị, nhằm dồn 100% sức mạnh xử lý cho luồng Livestream.

## 4. Trải nghiệm & Quy trình Thao tác của Người dùng
1. **Thiết lập:** Người dùng mở cổng quản trị web nội bộ > Đăng nhập > Nhập thông tin URL, Khóa luồng > Bật tính năng Livestream và Lưu lại.
2. **Xác nhận:** Trở lại màn hình chính của máy, người dùng sẽ thấy nút ghi hình chuyển sang nút phát sóng.
3. **Bắt đầu Phát:** Nhấn nút phát sóng. Hệ thống sẽ dành ra 1 phút để kiểm tra đường truyền thực tế.
4. **Hoạt động & Giám sát:** Nếu đường truyền tốt, quá trình phát sóng tự động khởi chạy, màn hình xem trước hiển thị ngay trên ứng dụng để người dùng theo dõi. Nếu đường truyền bị lỗi, màn hình xem trước không hiển thị, tại đây người dùng có thể nhấn nút Dừng ghi hình.
5. **Kết thúc:** Khi nhấn nút dừng, ứng dụng sẽ tự động đóng luồng mạng, tắt màn hình xem trước và khôi phục lại tài nguyên hệ thống.

## 5. Đánh giá Hiệu năng & Lưu ý Sử dụng
- **Tối ưu hóa Phần cứng:** Hệ thống có khả năng tự động nhận diện các dòng máy sở hữu chip xử lý chuyên dụng để kích hoạt tính năng tăng tốc phần cứng. Điều này giúp thiết bị duy trì hoạt động mượt mà, không bị quá nhiệt.
- **Độ trễ khi khởi động:** Thao tác kiểm tra băng thông trước khi phát sẽ cần một khoảng thời gian chờ dài (1 phút). Đây là cơ chế bảo vệ đường truyền, người dùng nên chờ đợi và tránh nhấn nút liên tục.
- **Khóa an toàn màn hình:** Để đảm bảo cửa sổ xem trước không bị kéo lệch hoặc tắt nhầm, hệ thống được trang bị cơ chế hàng rào bảo vệ ngầm, ngăn con trỏ chuột vô tình can thiệp vào khung hình xem trước.
- **Bảo mật mạng nội bộ:** Trang cấu hình phát sóng hoạt động trên nền tảng mạng cục bộ có mật khẩu bảo vệ để tránh bị truy cập trái phép.
