# ESP32 Exam Routine Display 📚

An animated routine tracker using ESP32 and ILI9341 TFT display with GIF animations for different activities. Perfect for keeping track of your daily exam schedule!

![Project Image](https://github.com/yourusername/exam-routine-display/blob/main/images/display.jpg)

## Features ✨

- **Animated GIF Display** - Shows custom animations for study, eating, and relaxing
- **Auto Time Tracking** - Keeps accurate time after initial setup
- **Smart Backlight Control** - Automatically turns off at 2:05 AM, on at 9:00 AM
- **Activity-Based Display** - Shows different screens based on your routine schedule
- **No WiFi Required** - Works completely offline after initial setup
- **Low Power Consumption** - WiFi disabled after time sync

## Components Required 🛠️

| Component | Quantity | Notes |
|-----------|----------|-------|
| ESP32 Dev Module | 1 | Any ESP32 board |
| ILI9341 2.8" TFT LCD Display | 1 | 240x320 SPI display |
| Jumper Wires | Several | Male-to-female recommended |
| USB Cable | 1 | For programming and power |
| 3D Printed Enclosure | 1 | Optional but recommended |

## Pin Connections 🔌

### ILI9341 Display to ESP32

| Display Pin | ESP32 GPIO | Function |
|-------------|------------|----------|
| VCC | 3.3V or 5V | Power Supply |
| GND | GND | Ground |
| CS | GPIO 17 | Chip Select |
| RESET | GPIO 4 | Reset |
| DC | GPIO 2 | Data/Command |
| MOSI | GPIO 23 | SPI MOSI |
| SCK | GPIO 18 | SPI Clock |
| LED | GPIO 5 | Backlight Control |
| MISO | GPIO 19 | SPI MISO |

**Note:** Make sure to configure these pins in the TFT_eSPI library's `User_Setup.h` file.

## Software Requirements 💻

### Arduino IDE Setup

1. **Install ESP32 Board Support:**
   - File → Preferences → Additional Board Manager URLs
   - Add: `https://dl.espressif.com/dl/package_esp32_index.json`
   - Tools → Board → Boards Manager → Search "ESP32" → Install

2. **Install Required Libraries:**
   ```
   - TFT_eSPI (by Bodmer)
   - ArduinoJson (v6.x) - Optional, only for HTTP time method
   ```

3. **Configure TFT_eSPI Library:**
   - Navigate to: `Documents/Arduino/libraries/TFT_eSPI/`
   - Open `User_Setup.h`
   - Uncomment `#define ILI9341_DRIVER`
   - Set ESP32 pin definitions:
     ```
     #define TFT_MISO 19
     #define TFT_MOSI 23
     #define TFT_SCLK 18
     #define TFT_CS   17
     #define TFT_DC   2
     #define TFT_RST  4
     ```

4. **Set Partition Scheme:**
   - Tools → Partition Scheme → "Huge APP (3MB No OTA/1MB SPIFFS)"
   - This is required for large GIF animations

## Installation 📥

1. **Clone the Repository:**
   ```
   git clone https://github.com/yourusername/exam-routine-display.git
   cd exam-routine-display
   ```

2. **Prepare GIF Animations:**
   - Use [EZGIF.com](https://ezgif.com) to resize/optimize your GIFs
   - Convert GIFs to C header files using [GIF2C Utility](https://github.com/voidlooprobotech/GIF2C_Utility)
   - Place header files (`study.h`, `eat.h`, `relax.h`) in the sketch folder

3. **Upload Code:**
   - Open `exam_routine_display.ino` in Arduino IDE
   - Set current time in the code (lines 38-39):
     ```
     int currentHour = 13;    // Set to current hour (24-hour format)
     int currentMin = 0;      // Set to current minute
     ```
   - Select Board: "ESP32 Dev Module"
   - Select Port: Your COM port
   - Click Upload

## Time Synchronization Methods ⏰

### Method 1: Manual Time (Recommended)

**Pros:**
- ✅ Works anywhere, no internet required
- ✅ Simple and reliable
- ✅ Instant startup

**Cons:**
- ❌ Must set time on each restart

**Setup:**
Just edit the time variables before uploading:
```
int currentHour = 13;    // Current hour (0-23)
int currentMin = 30;     // Current minute (0-59)
```

### Method 2: NTP Time Server (If Network Allows)

**Pros:**
- ✅ Automatic time sync
- ✅ No manual setting needed

**Cons:**
- ❌ Requires port 123 (NTP) to be open
- ❌ May not work on institutional networks

**Code:**
```
#include <WiFi.h>
#include <time.h>

const char* ssid = "YOUR_WIFI";
const char* password = "YOUR_PASSWORD";
const char* ntpServer = "pool.ntp.org";
const long gmtOffset_sec = 19800;  // IST = UTC+5:30

configTime(gmtOffset_sec, 0, ntpServer);
```

### Method 3: HTTP Time API (If NTP Blocked)

**Pros:**
- ✅ Works on most networks (uses port 80)
- ✅ Automatic time sync

**Cons:**
- ❌ Requires HTTP access
- ❌ Some networks block all outbound HTTP

**Setup:**
1. Host this PHP script on your server (`time.php`):
   ```
   <?php
   header('Content-Type: application/json');
   date_default_timezone_set('Asia/Kolkata');
   $now = new DateTime();
   echo json_encode([
       'hour' => (int)$now->format('H'),
       'minute' => (int)$now->format('i'),
       'second' => (int)$now->format('s')
   ]);
   ?>
   ```

2. Update ESP32 code:
   ```
   #include <HTTPClient.h>
   const char* timeApiUrl = "http://yourserver.com/time.php";
   ```

## Daily Routine Schedule 📅

| Time | Activity | Display Type |
|------|----------|--------------|
| 09:00 - 09:30 | Wake up & Freshup | Text |
| 09:30 - 10:00 | Breakfast | Eating GIF |
| 10:00 - 12:00 | Study Session 1 | Study GIF |
| 12:00 - 12:30 | Break & Snack | Eating GIF |
| 12:30 - 14:00 | Study Session 2 | Study GIF |
| 14:00 - 15:00 | Lunch & Leave | Eating GIF |
| 15:00 - 17:30 | EXAM TIME | Text |
| 17:30 - 18:30 | Return Home | Text |
| 18:30 - 19:00 | Evening Break | Relax GIF |
| 19:00 - 21:00 | Revision Session | Study GIF |
| 21:00 - 21:30 | Dinner | Eating GIF |
| 21:30 - 23:00 | Light Study | Study GIF |
| 23:00 - 00:00 | Relaxation Time | Relax GIF |
| 00:00 - 01:30 | Night Study | Study GIF |
| 01:30 - 02:00 | Wind Down | Relax GIF |
| 02:00 - 09:00 | SLEEP TIME | Text (Auto-off) |

## Customization 🎨

### Change Your Routine

Edit the `routine[]` array in the code:
```
Task routine[] = {
  {startHour, startMin, endHour, endMin, "Activity Name", TYPE},
  // ...
};
```

Types available: `TEXT_ONLY`, `STUDY`, `EAT`, `RELAX`

### Add New GIF Animations

1. Convert your GIF to header file using GIF2C
2. Include the header: `#include "newanimation.h"`
3. Add new enum type: `enum TaskType { ..., NEWTYPE };`
4. Add case in switch statement

### Change Backlight Schedule

Modify these lines:
```
if (currentHour == 2 && currentMin >= 5) {  // Turn off time
if (currentHour >= 9 || ...) {              // Turn on time
```

## Troubleshooting 🔧

### Display Not Working
- Check all pin connections
- Verify TFT_eSPI configuration in `User_Setup.h`
- Ensure 3.3V or 5V power supply (check display specs)

### Compilation Error: "Sketch too big"
- Change partition scheme to "Huge APP (3MB No OTA)"
- Reduce GIF frame count or resolution
- Remove unused animations

### Time Not Syncing
- Check WiFi credentials
- Test if NTP/HTTP is blocked: `w32tm /stripchart /computer:pool.ntp.org`
- Use manual time method instead

### GIF Animation Flickering
- Reduce frame delay in code (default: 80ms)
- Check power supply stability
- Reduce GIF complexity/colors

## Power Consumption 📊

- **Active Display:** ~120mA @ 5V
- **Backlight Off:** ~40mA @ 5V
- **Deep Sleep (future):** ~10mA @ 5V

## Future Enhancements 🚀

- [ ] Touch screen controls for time setting
- [ ] Battery operation with charging circuit
- [ ] Multiple routine profiles
- [ ] Pomodoro timer integration
- [ ] Exam countdown display
- [ ] Study statistics tracking

## Credits & References 📚

- [TFT_eSPI Library](https://github.com/Bodmer/TFT_eSPI) by Bodmer
- [GIF2C Utility](https://github.com/voidlooprobotech/GIF2C_Utility) by Void Loop Robotech
- [ESP32 Documentation](https://docs.espressif.com/projects/esp-idf/en/latest/esp32/)
- Tutorial reference: [How to Display Animated GIFs on TFT LCD](https://www.youtube.com/watch?v=4SVl1ZBOl_4)

## License 📄

MIT License - Feel free to use, modify, and distribute!

## Author ✍️

Created for KIIT exam preparation period 2025

---

**⭐ If this project helped you, please consider giving it a star!**

**📧 Questions? Open an issue or contact me!**

**🎓 Good luck with your exams!**