# Raw Execution Layer
REL Là 1 máy ảo nhỏ , và đơn giản . Nó đơn giản đến mức chỉ là một phần mềm thực thi mã trung gian , các thiết kế của rel lấy cảm hứng rất nhiều từ toán học . Mục tiêu của REL là tạo ra một cái mà tôi gọi vui là "Mã Máy di động" ; Chỉ ảo hóa tối thiểu . Do đó nó phát sinh ít Overhead hơn rất nhiều so với Lua ; Nhằm để tạo ra các phần mềm có hiệu suất cao , đa nền tảng mà không cần sử dụng JIT ( Điều này rất hữu ích trên những môi trường thiếu tài nguyên ) . Và hơn nữa , nếu bạn là một người yêu thích việc viết Compiler nhưng không muốn phải đụng tới mã máy của X86 , ARM thì REL sẽ là một lựa chọn tốt . Vì ISA của nó cực kỳ đơn giản , sỡ hữu tính di động cao.
## Sử dụng
REL có một bộ Devkit nhỏ là [RDK](https://github.com/viet206/rdk) . Bạn có thể tìm cách biên dịch mã nguồn sang mã Bytecode . Khi đó , ta có 2 cách để thực thi mã bytecode:
- Cách 1 : Gọi hàm thực thi
```c
word_t instr[] = { ... };

int result = rel_main(instr);
```
- Cách 2 : Sử dụng Loader .
```
rdk -e a.rel
```
## Lưu ý
Dự án vẫn còn đang phát triển . Bạn có thể đóng góp nó
## Giấy phép
Dự án được cấp phép theo giấy phép MIT . vui lòng đọc LICENSE để biết thêm chi tiết
