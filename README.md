# PocketJava

Trình chạy ứng dụng **Java ME (J2ME/MIDP)** cho điện thoại Nokia S30+ chạy nền **MRE**, đóng gói thành một ứng dụng **VXP** duy nhất. Người dùng chép file `.jar`/`.jad` vào thẻ nhớ hoặc bộ nhớ máy, mở PocketJava và chọn game để chạy — không cần cài đặt Java.

> PocketJava là **trình thông dịch bytecode Java tự viết**, không phải máy ảo CLDC đầy đủ. Opcode/API không hỗ trợ sẽ dừng và báo lỗi rõ ràng thay vì chạy sai.

## Tính năng

- **Launcher kiểu RetroMRE**: quét toàn bộ thẻ nhớ và bộ nhớ máy để tìm `.jar`/`.jad`, 4 tab GAMES / JAR / JAD / INFO, hiển thị dung lượng từng file, cuộn có thanh scrollbar.
- **Thông dịch bytecode có giới hạn**: heap theo dõi chặt (~1.75 MB trên MRE), GC mark-sweep; chạy theo lát 8 ms hoặc 24.000 opcode, khung hình 33 ms để giao diện máy luôn phản hồi.
- **Hỗ trợ MIDP/CLDC**: vòng đời MIDlet, `Display`/`Canvas`/`GameCanvas`/`FullCanvas`, `Graphics`, `Image` (PNG không interlace ≤ 8-bit, GIF lấy khung đầu), `Font`, `Command`/`CommandListener`, `Alert`/`AlertType`, `Form`/`List`/`Item`/`StringItem`/`DateField`, `RecordStore` (RMS), `Timer`/`TimerTask`, `Thread` hợp tác, `String`/`StringBuffer`/`StringBuilder`, `Math`/`Random`, `Vector`/`Hashtable`/`Stack`/`Enumeration`, `Date`/`Calendar`, luồng `InputStream`/`DataInputStream`/`ByteArray*`, `Connector` với URL `file:`.
- **Âm thanh**: `Manager.playTone` phát một nốt MIDI qua MRE; không phát file audio.
- **Nokia UI API**: `DirectUtils`/`DirectGraphics` (`drawPixels` 4444/444/555/565/1555, `fillPolygon`).
- **Micro3D**: mới chỉ có lớp đăng ký, chưa có native — game dùng M3G sẽ dừng kèm lỗi.
- **Lưu trạng thái**: RMS ghi ra file trên thẻ/máy; cài đặt giữ sáng lưu trong cache `save.bin`.
- **Giữ màn hình sáng** (`VxpPower`): bật/tắt bằng phím mềm trái → `KEEP SCREEN`, tự nhả khi app xuống nền.

## Điều khiển

**Launcher**

| Phím | Chức năng |
| --- | --- |
| `2` / `8` (hoặc ↑ ↓) | Di chuyển lựa chọn |
| `4` / `6` (hoặc ← →) | Chuyển tab GAMES / JAR / JAD / INFO |
| `5` (hoặc OK) | Mở file đang chọn (tab GAMES có sẵn demo) |
| `#` | Quét lại thẻ nhớ / bộ nhớ máy |
| Phím mềm trái (MENU) | Mở hộp thoại: OPEN, RESCAN, INFO, BACK, KEEP SCREEN ON/OFF |
| Phím mềm phải (EXIT) | Thoát ứng dụng |

**Trong game**

| Phím | Chức năng |
| --- | --- |
| `*` | Tạm dừng (mở menu PAUSED) |
| `5` / `*` | Tiếp tục |
| `0` | Dừng game, quay về launcher |

## Cấu trúc dự án

```text
assets/                  scene/ảnh do người dùng quản lý
src/                     mã nguồn
  mre.c                  entry MRE: launcher, phím, timer, framebuffer, âm thanh, RMS
  ui.inc                 giao diện launcher (tab, danh sách, hộp thoại, pause menu)
  scanner.inc            quét thẻ nhớ/bộ nhớ máy theo hàng đợi có giới hạn
  vm.c                   trình thông dịch bytecode, class loader, GC, lịch chạy
  library.inc            native cho API Java ME (MIDP/Nokia) và các lớp java.*
  compat.inc             bổ sung CLDC/MIDP còn thiếu
  jar.c                  đọc ZIP/JAR: central directory, giải nén DEFLATE (miniz)
  host.c                 harness desktop để chạy thử bằng dòng lệnh
  png.inc, gif.inc       giải mã ảnh
  memory.c               cấp phát heap có theo dõi
  entry.c                glue khởi động arm-none-eabi
  vxp_public_cache.h     cache save.bin theo App ID
  vxp_power_config.h     cấu hình giữ sáng mặc định
.vxpe/                   pipeline build MRE do VXPEngine quản lý
scripts/                 build_arm.bat, run_vxpemu.bat
vendor/miniz/            thư viện inflate
```

## Build

Yêu cầu: **VXPEngine SDK** (gói `coremre`), **w64devkit** (cmake + ninja), **ARM GCC** (`arm-none-eabi-gcc`), **Python** cho tool đóng gói VXP.

```bat
scripts\build_arm.bat
scripts\run_vxpemu.bat
```

- `build_arm.bat` tạo `build-arm\main\pocketjava.vxp` (bản **chưa ký**).
- `run_vxpemu.bat` build rồi mở `.vxp` bằng VXPEmu với `--autostart`.
- Có thể override các biến `VXPE_W64DEVKIT`, `VXPE_ARM_TOOLCHAIN`, `MRE_SDK`, `VXPE_SDK_TOOLS`, `VXPE_PYTHON`, `VXPE_VXPEMU`.
- Bản ký (signed) dùng khóa của VXPEngine theo App ID/Vendor; không chứa khóa ký trong repo.

VXPEngine chỉ cập nhật các tệp do engine quản lý khi chưa bị sửa cục bộ; trạng thái đồng bộ nằm ở `.vxpe/template-state.json`, nên code và asset của dự án không bị ghi đè khi template mới phát hành.

## Thông tin ứng dụng

| Trường | Giá trị |
| --- | --- |
| Màn hình | 240 × 320 (MRE QVGA Portrait) |
| MRE SDK | 3.0 |
| API | File Audio ProMng |
| RAM khai báo | 800 KB |
| App ID | 8779189 |
| IMSI | 91234567890 |
| Developer | VXPstore |

## Giới hạn đã biết

- Không phải JVM đầy đủ: không JIT, không reflection, không xác minh bytecode đầy đủ; class/method lạ sẽ dừng kèm thông báo.
- Không có mạng: `Connector` chỉ chấp nhận URL `file:`; `http://`, `https://`, `socket:` bị từ chối.
- JAR: không hỗ trợ ZIP64, tối đa 16.384 entry, mỗi entry ≤ 2 MB, file JAR ≤ 64 MB.
- Ảnh: tối đa 1024 × 1024; PNG non-interlaced ≤ 8-bit; GIF chỉ khung đầu tiên.
- RMS: tối đa 32 record mỗi store, mỗi record ≤ 64 KB.
- Micro3D (M3G) và nhiều API mở rộng chưa có native.
- Heap MRE rất nhỏ: khi `Out of memory`, giảm kích thước ảnh/âm thanh hoặc số đối tượng game tạo.
- Timer MRE dừng khi đèn nền tắt; với game cần đếm thời gian dài, nên đọc `System.currentTimeMillis()` (ánh xạ `vm_get_tick_count`) thay vì cộng dồn tick.

## Lưu trữ

- **RMS**: `platform_record_*` ghi file `rms-<hash>-<id>.dat` trong thư mục quét gốc (`<drive>:\j2me\`).
- **Cache**: `save.bin` tại `<drive>:\@vxp_<APP_ID>\save.bin` (ưu tiên thẻ nhớ, tự chuyển sang bộ nhớ máy). Có header phiên bản, ghi qua file tạm rồi commit; dùng `vxpe_cache_load/save`. Chỉ lưu tiến độ/cài đặt, không chép ảnh/âm thanh.

## Topics

`j2me` · `java-me` · `midp` · `cldc` · `jar` · `jad` · `nokia` · `s30` · `mre` · `vxp` · `interpreter` · `bytecode-vm` · `embedded` · `c` · `retro`
