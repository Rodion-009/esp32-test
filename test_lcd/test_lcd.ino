#include <SPI.h>
#include <Adafruit_GFX.h>
#include <Adafruit_ST7735.h>

// ===== CHÂN KẾT NỐI (theo dây bạn đã đấu) =====
#define PIN_SCK   12
#define PIN_MOSI  11   // chân SDA trên màn hình
#define PIN_CS    10
#define PIN_DC     9   // chân A0 trên màn hình
#define PIN_RST   14

// ===== THAM SỐ MÀN HÌNH: đổi dòng này nếu hình bị lệch/sai màu =====
#define LOAI_MAN_HINH INITR_144GREENTAB
// Các phương án khác để thử: INITR_BLACKTAB, INITR_REDTAB, INITR_GREENTAB

// Dùng SPI cứng (FSPI) với chân tự chọn
SPIClass spi(FSPI);
Adafruit_ST7735 tft(&spi, PIN_CS, PIN_DC, PIN_RST);

// ===== 6 NÚT BẤM =====
const int SO_NUT = 6;
const int chanNut[SO_NUT]    = {4, 5, 6, 7, 15, 16};
const char* tenNut[SO_NUT]   = {"Len", "Xuong", "Trai", "Phai", "OK", "Back"};
bool nhanTruoc[SO_NUT];   // trạng thái lần đọc trước (true = đang nhấn)

// Vẽ 1 dòng trạng thái cho nút thứ i
void veDong(int i, bool nhan) {
  int y = 4 + i * 20;                          // mỗi dòng cao 20 điểm ảnh
  tft.fillRect(0, y, 128, 20, ST77XX_BLACK);   // xóa dòng cũ
  tft.setCursor(2, y + 2);
  tft.setTextSize(2);
  tft.setTextColor(nhan ? ST77XX_GREEN : ST77XX_WHITE);
  tft.print(tenNut[i]);
  tft.print(nhan ? ": NHAN" : ": tha");
}

void setup() {
  Serial.begin(115200);

  // Nút: kéo lên nội, nhấn = nối GND = LOW
  for (int i = 0; i < SO_NUT; i++) pinMode(chanNut[i], INPUT_PULLUP);

  // Khởi tạo SPI: (SCK, MISO không dùng, MOSI, CS)
  spi.begin(PIN_SCK, -1, PIN_MOSI, PIN_CS);

  tft.initR(LOAI_MAN_HINH);
  tft.setRotation(0);

  // Thử màu: đỏ -> xanh lá -> xanh dương, mỗi màu 0,7 giây
  tft.fillScreen(ST77XX_RED);   delay(700);
  tft.fillScreen(ST77XX_GREEN); delay(700);
  tft.fillScreen(ST77XX_BLUE);  delay(700);
  tft.fillScreen(ST77XX_BLACK);

  // Vẽ trạng thái ban đầu
  for (int i = 0; i < SO_NUT; i++) {
    nhanTruoc[i] = (digitalRead(chanNut[i]) == LOW);
    veDong(i, nhanTruoc[i]);
  }
  Serial.println("San sang. Bam nut de thu.");
}

void loop() {
  for (int i = 0; i < SO_NUT; i++) {
    bool nhan = (digitalRead(chanNut[i]) == LOW);
    if (nhan != nhanTruoc[i]) {
      delay(20);                                   // chống rung nút
      nhan = (digitalRead(chanNut[i]) == LOW);     // đọc lại để chắc chắn
      if (nhan != nhanTruoc[i]) {
        nhanTruoc[i] = nhan;
        veDong(i, nhan);                           // cập nhật màn hình
        Serial.print(tenNut[i]);
        Serial.println(nhan ? " : NHAN" : " : THA");
      }
    }
  }
}
