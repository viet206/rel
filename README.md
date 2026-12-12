# Raw Execution Layer
## Giới thiệu
REL ( Raw Execution Layer ) Là một máy trạng thái nhỏ , được thiết kế đơn giản nhằm cho mục đích nghiên cứu về giới hạn của các trình thông dịch thuần túy ( tức các trình thông dịch không sử dụng JIT ) và triển khai những thiết kế cốt lõi ( nghĩa là sẽ không có những thành phần cần thiết như GC , Type System , hay Checking ) . Thiết kế của REL thì được phát triển mạnh theo hướng AOT.
## Mục đích
REL được viết ra với khá nhiều mục đích:
- Nghiên cứu : Tìm hiểu giới hạn tối đa của các trình thông dịch thuần túy
- Backend nhẹ : REL sẽ rất phù hợp nếu bạn là người thích viết Compiler nhưng lại không muốn viết Backend ( có thể là để nhằm tập trung hơn , ... )
- Portable : Phần cốt lõi của REL ( không tính REL Syscalls ) thì hoàn toàn Freestanding .
## Cài đặt
Dự án này có bao gồm một bộ công cụ phát triển là RDK . Nó bao gồm Assembler , DisAssembler , State Machine . Chúng sẽ được biên dịch lại để tạo thành một tệp duy nhất là `rdk` . Được rồi , để biên dịch dự án thì bạn có thể chạy `build.sh` trong thư mục `build/`
```sh
$ sh build.sh
```
## Sử dụng
Bạn có thể kham khảo bằng `rdk -h`
```sh
$ rdk -c file.rel -o file.rb
$ rdk -e file.rb
```
## Đóng góp
Hiện tại dự án vẫn còn đang phát triển và chưa hoàn thiện . Bạn có thể đóng góp một chút để giúp nó tốt hơn.
## Giấy phép
Dự án được đăng ký theo giấy phép MIT . Vui lòng đọc [LICENSE](LICENSE) để biết thêm chi tiết.
