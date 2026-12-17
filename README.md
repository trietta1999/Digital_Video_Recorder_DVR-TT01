# 1. Tổng quan
## 1.1. Digital Video Recorder (DVR-TT01)
Digital Video Recorder (DVR-TT01) là một hệ thống phần mềm quản lý, ghi hình và phát lại video chuyên dụng được thiết kế tối ưu trên nền tảng Windows Desktop. Khác biệt với các phần mềm media thông thường, DVR-TT01 mang đến một trải nghiệm nguyên khối (all-in-one) từ việc thu phát video, lưu trữ video, cho đến xuất tệp ra thiết bị USB vật lý và truyền tải video qua mạng không dây.

> Máy Medical Imaging Recorder - nguồn cảm hứng tạo ra dự án \
[Tìm hiểu thêm](https://ms.teac.com/products/ur-4md/)
![](Doc_images/eyecatch-machine.png)

Điểm nhấn cốt lõi của dự án:
- **Giao diện mượt mà & Hiện đại:** Sử dụng sức mạnh của thư viện đồ họa để tạo ra một giao diện phản hồi tức thời, loại bỏ sự cồng kềnh của các nền tảng ứng dụng truyền thống.
- **Tích hợp trình xử lý nguyên bản:** Không cần nhúng các thư viện giải mã khổng lồ làm phình to ứng dụng, DVR-TT01 gọi trực tiếp các công cụ xử lý đa phương tiện thông qua hệ thống lệnh, sau đó sử dụng kỹ thuật can thiệp sâu vào hệ điều hành để "nhúng" luồng video vào thẳng giao diện ứng dụng.
- **Lưu trữ & Truyền tải thông minh:** Hỗ trợ nhận diện USB tự động, xuất video an toàn, cùng tính năng chia sẻ mạng LAN qua giao thức truyền tải cục bộ đầy mạnh mẽ.

![](Doc_images/main_screen.png)

## 1.2. Các tính năng cốt lõi
Trong hệ thống DVR-TT01, mọi tính năng đều được phân hệ hóa và giám sát chặt chẽ thông qua các luồng xử lý ngầm. Dưới đây là kho tính năng cốt lõi tạo nên sức mạnh của hệ thống:

- **Ghi & Phát Video (Record / Playback):** Sử dụng sức mạnh của công cụ xử lý video dòng lệnh. Ứng dụng tự động tạo ra một cửa sổ ẩn ngầm, tước bỏ viền cửa sổ, ép nó trở thành một thành phần phụ và chèn đè lên trên vùng xem trước (Preview) của giao diện.
- **Bảo vệ chống tương tác sai (Anti-click / Mouse Restrict):** Để ngăn người dùng vô tình tương tác hoặc click vào luồng video đang đè lấp, ứng dụng kích hoạt thuật toán khóa giới hạn chuột khi video đang phát.
- **Quản lý Thông tin Video (Metadata Management):** Mỗi video được gán một mã định danh duy nhất và lưu trữ trong cấu trúc thư mục riêng biệt kèm file cấu hình (chứa thông tin Tên, Tác giả, Sự kiện, Thể loại, Thời gian ghi).
- **Xuất tệp ra USB nhanh chóng:** Tự động dò tìm ổ đĩa ngoại vi. Chức năng copy hiển thị thanh tiến trình chuẩn xác theo phản hồi của hệ điều hành, và ép bộ đệm hệ thống để chống mất dữ liệu khi rút USB đột ngột.
- **Truyền tải Không dây (Local Network):** Tích hợp công cụ xử lý mạng để đóng gói dữ liệu và gửi thẳng qua mạng LAN/WiFi, cho phép chia sẻ video mượt mà giữa các thiết bị.
- **Cấu hình WiFi Tự động:** Tích hợp giao diện lập trình mạng không dây của hệ điều hành, cho phép quét mạng, và tự động tạo hồ sơ cấu hình để kết nối thiết bị với các mạng WiFi mong muốn ngay trong giao diện ứng dụng.
- **Phát sóng Trực tiếp (Video Livestream):** Tích hợp giải pháp livestream mạnh mẽ cho phép đẩy luồng video trực tiếp từ thiết bị lên các nền tảng mạng xã hội hoặc máy chủ RTMP. Hệ thống sở hữu cổng quản trị web nội bộ để cấu hình an toàn, kết hợp cơ chế luồng kép (dual-stream) – một luồng nén phát sóng và một luồng độ trễ siêu thấp để xem trước ngay trên giao diện ứng dụng. Trạng thái giao diện được đồng bộ logic chặt chẽ dựa trên cấu hình livestream.\
[Chi tiết chức năng livestream](livestream_readme.md)

## 1.3. Công nghệ Tăng tốc Phần cứng (Hardware Acceleration) với Intel iGPU
Trong các hệ thống ghi hình và phát sóng (livestream) liên tục, việc xử lý video độ phân giải cao thường đặt một gánh nặng khổng lồ lên bộ vi xử lý trung tâm (CPU). Để giải quyết triệt để vấn đề "nút thắt cổ chai" này, DVR-TT01 được thiết kế để khai thác tối đa sức mạnh của bộ xử lý đồ họa tích hợp (iGPU) từ Intel, thông qua các công nghệ xử lý đồ họa phần cứng chuyên biệt.

- **Giảm tải CPU, Tối ưu Hóa Luồng Dữ liệu:** Thay vì sử dụng phần mềm để giải mã luồng video đầu vào và mã hóa lại cho phát sóng (thường ngốn rất nhiều tài nguyên), DVR-TT01 can thiệp sâu vào chuỗi xử lý để chuyển giao toàn bộ tác vụ nặng nhọc này sang hệ thống đồ họa. Cụ thể, hệ thống khởi tạo các luồng xử lý phần cứng ảo và đẩy toàn bộ quá trình lọc ảnh vào bộ nhớ của card đồ họa.
- **Mã hóa và Giải mã Trực tiếp trên Silicon:** Với các kịch bản điều khiển được tối ưu hóa riêng biệt (đặc biệt cho các dòng chip cấu hình thấp), luồng video đầu vào được giải mã trực tiếp bằng phần cứng đồ họa và được chia tách thành luồng kép ngay trên đó. Sau đó, công cụ mã hóa phần cứng sẽ đảm nhiệm việc nén luồng xuất ra mạng và luồng xem trước nội bộ. Quá trình này diễn ra hoàn toàn trên các chip mạch chuyên dụng bên trong vi xử lý Intel, giúp giảm mức sử dụng CPU từ mức có thể lên tới 90-100% xuống chỉ còn 60-80% (vì chip cấu hình thấp cũng đảm nhận việc đọc frame ảnh từ USB Camera trước khi gửi qua iGPU). Điều này đảm bảo hệ thống không bị quá nhiệt, không bị rớt khung hình ngay cả khi hoạt động cường độ cao.
- **Hiệu năng Vượt trội cho Môi trường Nhúng/Desktop:** Việc tận dụng phần cứng đồ họa không chỉ giúp chức năng livestream chạy mượt mà còn "giải phóng" tài nguyên CPU quý giá cho các tác vụ quan trọng khác của hệ thống như: xử lý giao diện hiển thị, quét và sao chép dữ liệu ra USB an toàn, hoặc duy trì kết nối mạng LAN. Đây là chìa khóa kỹ thuật giúp phần mềm có thể hoạt động trơn tru trên các máy tính cấu hình thấp.

## 1.4. Nền tảng Windows Desktop & Tích hợp Hệ thống
Dự án này là một phiên bản phần mềm độc lập được biên dịch trên kiến trúc 64-bit dành cho nền tảng Windows. Thay vì sử dụng phần cứng vi điều khiển, dự án tận dụng tối đa sức mạnh của hệ điều hành thông qua các giao tiếp mức thấp.

### **Cơ chế Đánh chặn Bàn phím Cứng**
Hệ thống không chỉ điều khiển bằng chuột/cảm ứng mà còn hỗ trợ bàn phím vật lý chuyên dụng. Thông qua thủ thuật chặn bắt thông điệp của hệ điều hành, các tín hiệu phím đa phương tiện và các phím điều hướng được đánh chặn ở mức cao nhất và dịch thành sự kiện điều hướng giao diện, giúp ứng dụng có thể hoạt động như một cỗ máy DVR phần cứng thực thụ.

### **Xử lý tiến trình ngoại vi**
Trái tim của hệ thống là khả năng quản lý tiến trình. Ứng dụng tự động khởi chạy và điều phối các tệp kịch bản hệ thống để ghi, phát, hoặc xem lại video. Bằng cách mô phỏng các tín hiệu điều khiển, ứng dụng biến các công cụ dòng lệnh khô khan thành một module media tích hợp hoàn hảo.

## 1.5. Giao diện Đồ họa & Thiết kế Trực quan
Giao diện người dùng của dự án được phát triển bằng thư viện đồ họa nhúng siêu nhẹ, kết hợp cùng công cụ thiết kế giao diện trực quan.

![](Doc_images/lvgl_home_banner.jpg)

Điểm mạnh cốt lõi của giải pháp này:
- **Giao diện quản lý theo Trạng thái:** Thư viện đồ họa kết hợp với môi trường hệ điều hành tạo ra một ứng dụng siêu nhẹ. Việc hiển thị được cập nhật liên tục qua bộ định thời ngầm của hệ thống.
- **Thư viện Thành phần phong phú:** Hỗ trợ đầy đủ các tính năng như Bàn phím ảo, Danh sách cuộn, Nút bấm đa trạng thái.
- **Phát triển trực quan:** Công cụ cho phép thiết kế bố cục, quản lý hình ảnh/font chữ xuất ra các tệp mã chuẩn mực, dễ dàng tích hợp chéo lên nền tảng phần mềm của dự án.


# 2. Phần mềm & Kiến trúc hệ thống
Dự án được xây dựng dựa trên kiến trúc phần mềm tiêu chuẩn (thiết kế theo mô hình quan sát và điều phối giao diện), thiết kế để tách biệt rõ ràng trách nhiệm giữa việc hiển thị giao diện, quản lý trạng thái, và các luồng xử lý phần mềm ngầm. Cấu trúc hệ thống được chia thành các tầng lõi sau:

## **1. Tầng Giao Diện (GUI)**
- **Trách nhiệm:** Đảm nhiệm toàn bộ khía cạnh hiển thị đồ họa sinh tự động từ bộ công cụ thiết kế.
- **Chức năng:** Định nghĩa bố cục tĩnh cho các màn hình (Màn hình làm việc chính, Nhập thông tin, Quản lý và xuất video, Cài đặt hệ thống, Bàn phím ảo). Các phân vùng này hoàn toàn không chứa logic nghiệp vụ, chỉ có các hàm phản hồi rỗng.

## **2. Tầng Điều hướng & Trình diễn (VIEW)**
- **Trách nhiệm:** Là lớp điều phối kết nối giữa đồ họa hiển thị và Dữ liệu hệ thống.
- **Chức năng:**
  - Lớp trung tâm điều phối đóng vai trò định tuyến, gán bản đồ tên màn hình với các hàm khởi tạo, cho phép chuyển đổi màn hình động và xử lý sự kiện một cách an toàn.
  - Các lớp màn hình cụ thể định nghĩa lại các phản hồi, lắng nghe sự kiện nút bấm và gọi các hàm thực thi nghiệp vụ tương ứng.

## **3. Tầng Lưu Trữ Dữ liệu (DATA)**
- **Trách nhiệm:** Lưu trữ trạng thái toàn cục của hệ thống.
- **Chức năng:** 
  - Các thông số như địa chỉ mạng, dung lượng ổ đĩa, thông tin video tạm thời, phần trăm copy file, và trạng thái hoạt động (Dừng, Ghi, Phát) đều được bọc trong các đối tượng quản lý an toàn.
  - Khi dữ liệu thay đổi dưới nền, tầng điều phối sẽ tự động cập nhật lại giao diện (Ví dụ: Vô hiệu hóa nút Ghi hình nếu hệ thống đang Phát video).

## **4. Tầng Xử lý Nghiệp vụ & Dịch vụ (LIB)**
- **Trách nhiệm:** Xử lý logic nghiệp vụ và tương tác với các thành phần của hệ điều hành.
- **Chức năng:**
  - **Quản lý Video:** Bao bọc toàn bộ xử lý thao tác với công cụ xử lý đa phương tiện và điều phối cửa sổ.
  - **Kết nối Mạng:** Sử dụng các dịch vụ mạng của hệ điều hành để trích xuất địa chỉ IP, tạo cấu hình kết nối mạng không dây và đẩy lệnh truyền tải mạng nội bộ.
  - **Lưu trữ:** Gọi hàm hệ điều hành để lấy danh sách phân vùng ổ đĩa di động, theo dõi tiến trình copy dữ liệu bất đồng bộ.
  - **Thông tin Video:** Lưu và trích xuất cấu trúc dữ liệu mô tả vào tệp cấu hình tại không gian lưu trữ hệ thống.

## **5. Hệ thống Chính (SIM)**
- **Trách nhiệm:** Điều hành quản lý vòng đời ứng dụng.
- **Chức năng:** Nơi khởi tạo màn hình chính, khởi chạy các module hệ thống, thiết lập cơ chế phát hiện và kết xuất lỗi nhằm đảm bảo ứng dụng có thể lưu lại thông tin khi xảy ra sự cố. Nơi đây cũng chạy vòng lặp chính của toàn bộ chương trình.

### **Lợi ích của Kiến trúc này:**
- **Triệt tiêu Phụ thuộc Dữ liệu:** Giao diện hoàn toàn không biết về cách hệ điều hành hay phần mềm xử lý video hoạt động. Tầng Điều hướng chịu trách nhiệm lắng nghe giao diện và báo cáo cho Tầng Dữ liệu.
- **Quản lý đa luồng an toàn:** Các tiến trình ngoại vi (Copy USB, Truyền tải mạng, Xử lý Video) không làm treo cứng giao diện đồ họa.
- **Dễ dàng bảo trì và mở rộng:** Việc thêm một phần cứng mới hoặc một định dạng Video mới chỉ cần sửa đổi ở tầng Nghiệp vụ, các tầng khác giữ nguyên kiến trúc.

# 3. Sản phẩm hoàn thiện
Chi tiết về sản phẩm đã hoàn thiện cùng hình ảnh và hướng dẫn sử dụng các màn hình, xem tại [PRODUCT.md](PRODUCT.md)
