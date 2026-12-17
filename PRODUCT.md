# 1. Tổng quan ứng dụng

**Giao diện tổng thể:** Digital Video Recorder (DVR-TT01) là một ứng dụng Desktop (Windows) hoạt động với giao diện toàn màn hình, mô phỏng lại trải nghiệm của một thiết bị thu phát video chuyên dụng. Toàn bộ khu vực tương tác được thiết kế tối ưu cho cả thao tác chuột lẫn cảm ứng.

![](Doc_images/main_screen.png)

**Khu vực điều khiển trung tâm (Main Workspace):**
1. Khu vực hiển thị Video (Review/Playback) được lồng ghép trực tiếp vào không gian ứng dụng.
2. Các cụm phím điều khiển cơ bản: Ghi hình, Phát, Tạm dừng, Dừng hẳn, Tua đi/Tua lại.

![](Doc_images/main_screen_info_1.png)

**Khu vực thông tin hệ thống (System Status):**
1. Đồng hồ thời gian thực và Ngày tháng.
2. Thông số dung lượng ổ đĩa lưu trữ nội bộ (Local Storage) và dung lượng ổ đĩa ngoại vi (USB/SD Card) nếu đã kết nối.

![](Doc_images/main_screen_info_2.png)

# 2. Phần mềm & Giao diện trên thiết bị

Giao diện người dùng được xây dựng trên nền tảng thư viện đồ họa hiện đại và thiết kế qua công cụ trực quan. Phần mềm hoạt động dựa trên cơ chế phản hồi tự động giúp giao diện luôn cập nhật với các thay đổi từ hệ thống xử lý ngầm (backend).

Kiến trúc phần mềm bao gồm **5 màn hình chính** độc lập và các phân hệ dịch vụ:

## 2.1. Màn hình chính (Main Screen)

Là trung tâm điều khiển toàn bộ các hoạt động thu/phát và quản lý trạng thái hệ thống:
- **Thanh công cụ & Phím chức năng:**
1. Nút **Video Mới** (Tạo phiên ghi hình mới).
2. Nút **Đóng Video** (Lưu và kết thúc hồ sơ video đang mở).
3. Nút **Danh sách Video** (Chuyển sang màn hình quản lý các video đã lưu).
4. Nút **Cài đặt Hệ thống** (Chuyển sang màn hình cấu hình).
5. Nút bật/tắt âm thanh (Mute/Unmute).

![](Doc_images/main_screen_info_3.png)

- **Hệ thống điều khiển Trạng thái tự động:**
  - Các trạng thái hoạt động (Dừng, Ghi, Phát, Tạm dừng) được giám sát chặt chẽ. Hệ thống sẽ tự động vô hiệu hóa các nút bấm không hợp lệ tùy thuộc vào trạng thái hiện tại (VD: Đang ghi hình thì không thể bấm Phát).
- **Trình chiếu Video tích hợp & Phát sóng trực tiếp (Livestream):**
  - Khi bắt đầu Phát hoặc Ghi hình, cửa sổ luồng video sẽ được chèn đè hoàn hảo lên khu vực hiển thị. Đi kèm là cơ chế khóa chuột bảo vệ luồng video khỏi thao tác chạm nhầm.
  - **Chế độ Livestream:** Ứng dụng tích hợp khả năng chuyển đổi nút Ghi hình sang chức năng Phát sóng (Cast) khi cấu hình livestream được kích hoạt. Luồng video sẽ vừa hiển thị trực tiếp trên giao diện vừa được phát lên mạng với độ phân giải cao và tính năng tăng tốc từ chip xử lý đồ họa.

## 2.2. Màn hình nhập thông tin (Video Input Screen)

Xuất hiện khi người dùng muốn bắt đầu ghi mới để đóng gói dữ liệu mô tả (Metadata):
- **Trường thông tin chi tiết:** Khai báo thông tin Sự kiện (Event), Tên Video (Name), Thể loại (Category), Mô tả (Description), và Tác giả (Author).
- Mỗi video sẽ được cấp một mã định danh duy nhất và gán thời gian thực tế ngay tại thời điểm ghi hình.
- Thông tin được cấu trúc hóa và lưu trữ an toàn trong thư mục quản lý.

![](Doc_images/new_screen.png)

## 2.3. Bàn phím ảo (Keyboard Screen)

Hỗ trợ hoạt động như một thiết bị cảm ứng độc lập với bàn phím ảo đầy đủ:
- Tự động hiển thị khi chạm vào các ô nhập liệu tại màn hình Nhập Thông Tin hoặc Cài Đặt.
- Trải nghiệm nhập liệu mượt mà, hỗ trợ các ký tự cơ bản và điều hướng.
- Có khả năng cấu hình để làm việc với các bộ bàn phím ngoài (đặc biệt là bàn phím phím số chuẩn T9 chuyên dụng).

![](Doc_images/keyboard_screen.png)


## 2.4. Màn hình Quản lý danh sách Video (Record List Screen)

Nơi lưu trữ và điều phối các video đã ghi:
- **Hiển thị danh sách:** Tự động đọc và trình bày thông tin mô tả chi tiết của từng video.
- **Xuất dữ liệu an toàn:** Hỗ trợ sao chép tệp video vật lý ra thiết bị USB ngoại vi với thanh tiến trình trực quan và cơ chế ép bộ đệm an toàn để tránh hỏng dữ liệu khi rút USB đột ngột.
- **Chia sẻ mạng nội bộ:** Cho phép gửi trực tiếp tệp video qua mạng LAN/WiFi bằng giao thức nội bộ bảo mật cao.
- **Quản lý dữ liệu:** Xóa hoàn toàn video và tệp cấu hình tương ứng khỏi hệ thống.

![](Doc_images/info_screen.png)

## 2.5. Màn hình Cài đặt Hệ thống (Setting Screen)

- **Cài đặt Chung (General):**
  - Tùy chỉnh định dạng ngày (DD/MM/YYYY, MM/DD/YYYY, YYYY/MM/DD) và ký tự phân cách.
  - Thiết lập bật/tắt cho phép phát âm thanh video.
  - Thiết lập chế độ Xem trước hoặc Phát tự động sau khi quay.

![](Doc_images/general_setting_screen.png)

- **Cấu hình Bàn phím (Keyboard):**
  - Standard keyboard: Bàn phím máy tính thông thường.
  - Standard numpad: Sử dụng phím số để nhập văn bản (kiểu gõ T9 quen thuộc).
  - Internal numpad: Bàn phím số tích hợp riêng trên module máy, được thiết lập để gõ T9 chuẩn xác nhất.
  - Tùy chỉnh độ trễ gõ phím T9 và các cơ chế điền tự động thông minh (thêm phím cách sau dấu chấm, đóng ngoặc tự động).

![](Doc_images/keyboard_setting_screen.png)

- **Cấu hình Mạng (Network & WiFi):**
  - Lựa chọn cổng kết nối mạng LAN.
  - Tự động dò và quét các trạm phát WiFi xung quanh.
  - Kết nối và ghi nhớ cấu hình WiFi trực tiếp ngay trên giao diện mà không cần ra ngoài hệ điều hành.

![](Doc_images/network_setting_screen.png)
![](Doc_images/adapter_setting.png)

# 3. Hình ảnh thiết bị

- **Tổng quan thiết bị:**
![](Doc_images/device.png)

- **Mặt trước:**
1. Nút bật/tắt nguồn.
2. Màn hình hiển thị.
3. Bàn phím numpad tích hợp (Internal keyboard).

![](Doc_images/front.jpg)

- **Mặt bên hông:**
Gắn các quạt tản nhiệt thổi không khí nóng ra ngoài.

![](Doc_images/side.jpg)

- **Mặt sau:**
Gắn các quạt tản nhiệt thổi không khí mát từ bên ngoài vào. Các cổng kết nối thiết bị:
1. **Cổng mạng có dây (LAN).**
2. **Cổng HDMI in:** Nhận hình ảnh từ thiết bị khác (PC, thiết bị y tế,...).
3. **Cổng HDMI out:** Phát hình ảnh tới màn hình lớn, truyền qua (pass-through) từ cổng in.
4. **Núm xoay chỉnh âm lượng.**
5. **Núm xoay chọn cổng xuất âm thanh.**
6. **Cổng kết nối thiết bị USB/Chuột/Bàn phím.**
7. **Cổng kết nối Màn hình cảm ứng.**
8. **Lỗ cắm cáp nguồn AC và công tắc chính.**

![](Doc_images/back.jpg)

# 4. Đánh giá Hệ thống & Định hướng phát triển
## 4.1. Điểm mạnh
- **Giao diện hiện đại & Siêu mượt:** Nhờ thư viện đồ họa tối ưu, độ phản hồi vô cùng nhanh nhạy, tiêu tốn cực ít tài nguyên so với các ứng dụng máy tính thông thường.
- **Ổn định & Chia tách nhiệm vụ:** Giao diện điều khiển hoàn toàn độc lập với các tác vụ xử lý video nặng nhọc. Việc sử dụng công nghệ tăng tốc bằng đồ họa (GPU) cho tính năng phát sóng cũng đảm bảo thiết bị luôn mát mẻ.
- **Bảo mật và Thông minh:** Từ kết nối WiFi, dò tìm USB tự động cho đến sao chép tệp an toàn đều được xử lý ngầm, tạo ra môi trường làm việc khép kín và an toàn tối đa cho dữ liệu.

## 4.2. Những điểm có thể cải thiện
- Việc xử lý các danh sách dữ liệu quá lớn hoặc chờ kết nối mạng chậm đôi khi có thể làm giao diện chững lại trong thời gian ngắn (do cơ chế xử lý tuần tự).
- Việc dừng hẳn quá trình ghi hình đôi khi có độ trễ ngắn do hệ thống cần tìm và đóng an toàn các tiến trình ẩn đang ghi.

## 4.3. Hướng phát triển trong tương lai
- **Cải tiến Đa luồng (Multi-threading):** Chuyển việc tải dữ liệu mạng và đọc ổ cứng sang các luồng hoạt động song song để đảm bảo giao diện luôn đạt độ mượt mà tối đa (60 khung hình/giây).
- **Liên kết Hệ thống chặt chẽ hơn:** Thay thế các cơ chế điều khiển phím ảo hiện tại bằng các giao thức kiểm soát tiến trình chuẩn, giúp hệ thống theo dõi chuẩn xác từng mili-giây thời lượng video.
- **Tăng cường bảo mật Mạng & Quản lý Truyền phát:** Ẩn hoặc mã hóa triệt để mật khẩu mạng không dây, và mở rộng cấu hình Livestream để hỗ trợ linh hoạt thêm các chuẩn bảo mật mạng quốc tế.