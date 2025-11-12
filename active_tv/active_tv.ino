#include <SPI.h>
#include <TFT_eSPI.h>
#include "study.h"
#include "relax.h"
#include "eat.h"

#define TFT_LED  5

TFT_eSPI tft = TFT_eSPI();

enum TaskType { TEXT_ONLY, STUDY, EAT, RELAX };

struct Task {
  int startHour, startMin, endHour, endMin;
  String activity;
  TaskType type;
};

Task routine[] = {
  {9, 0, 9, 30, "Wake up & Freshup", TEXT_ONLY},
  {9, 30, 10, 0, "Breakfast", EAT},
  {10, 0, 12, 0, "Study Session 1", STUDY},
  {12, 0, 12, 30, "Break & Snack", EAT},
  {12, 30, 14, 0, "Study Session 2", STUDY},
  {14, 0, 15, 0, "Lunch & Leave", EAT},
  {15, 0, 17, 30, "EXAM TIME", TEXT_ONLY},
  {17, 30, 18, 30, "Return Home", TEXT_ONLY},
  {18, 30, 19, 0, "Evening Break", RELAX},
  {19, 0, 21, 0, "Revision Session", STUDY},
  {21, 0, 21, 30, "Dinner", EAT},
  {21, 30, 23, 0, "Light Study", STUDY},
  {23, 0, 0, 0, "Relaxation Time", RELAX},
  {0, 0, 1, 30, "Night Study", STUDY},
  {1, 30, 2, 0, "Wind Down", RELAX},
  {2, 0, 9, 0, "SLEEP TIME", TEXT_ONLY}
};

int totalTasks = sizeof(routine) / sizeof(routine[0]);
bool screenOn = true;
int lastDisplayedHour = -1;
int lastDisplayedMin = -1;

// === CHANGE THIS TO CURRENT TIME EACH DAY ===
int currentHour = 13;    // Set to current hour (13 = 1 PM)
int currentMin = 5;      // Set to current minute
// ============================================

int currentSec = 0;
unsigned long lastSecUpdate = 0;

void drawHeaderInfo(String activity, int hour, int minute) {
  tft.fillRect(0, 0, 320, 35, TFT_BLACK);
  tft.setTextColor(TFT_WHITE);
  tft.setTextSize(2);
  tft.setCursor(5, 10);
  char timeStr[10];
  sprintf(timeStr, "%02d:%02d", hour, minute);
  tft.print(timeStr);
  tft.setTextColor(TFT_YELLOW);
  tft.setCursor(80, 10);
  if(activity.length() > 15) {
    tft.print(activity.substring(0, 15));
  } else {
    tft.print(activity);
  }
}

void displayTextActivity(String activity, int hour, int minute) {
  tft.fillScreen(TFT_BLACK);
  drawHeaderInfo(activity, hour, minute);
  tft.setTextColor(TFT_CYAN);
  tft.setTextSize(3);
  tft.setCursor(20, 80);
  tft.println("NOW:");
  tft.setTextColor(TFT_YELLOW);
  tft.setTextSize(2);
  int maxChars = 18, startPos = 0, lineY = 120;
  while(startPos < activity.length()) {
    int endPos = startPos + maxChars;
    if(endPos > activity.length()) endPos = activity.length();
    tft.setCursor(20, lineY);
    tft.println(activity.substring(startPos, endPos));
    startPos += maxChars;
    lineY += 20;
  }
}

Task* findCurrentTask(int hour, int minute) {
  for (int i = 0; i < totalTasks; i++) {
    int taskStartMin = routine[i].startHour * 60 + routine[i].startMin;
    int taskEndMin = routine[i].endHour * 60 + routine[i].endMin;
    int nowMin = hour * 60 + minute;
    if (taskEndMin < taskStartMin) taskEndMin += 1440;
    if (nowMin < taskStartMin && taskStartMin > 12 * 60) nowMin += 1440;
    if (nowMin >= taskStartMin && nowMin < taskEndMin) {
      return &routine[i];
    }
  }
  return nullptr;
}

void updateTime() {
  unsigned long currentMillis = millis();
  if (currentMillis - lastSecUpdate >= 1000) {
    lastSecUpdate = currentMillis;
    currentSec++;
    if (currentSec >= 60) {
      currentSec = 0;
      currentMin++;
      if (currentMin >= 60) {
        currentMin = 0;
        currentHour++;
        if (currentHour >= 24) {
          currentHour = 0;
        }
      }
    }
  }
}

void setup() {
  Serial.begin(115200);
  pinMode(TFT_LED, OUTPUT);
  digitalWrite(TFT_LED, HIGH);
  
  tft.init();
  tft.setRotation(3);
  tft.setSwapBytes(true);
  tft.fillScreen(TFT_BLACK);
  
  tft.setTextColor(TFT_GREEN);
  tft.setTextSize(2);
  tft.setCursor(60, 100);
  tft.println("Exam Routine");
  tft.setCursor(80, 130);
  tft.println("Display");
  delay(2000);
  
  tft.fillScreen(TFT_BLACK);
  lastSecUpdate = millis();
}

void loop() {
  updateTime();
  
  if (currentHour == 2 && currentMin >= 5) {
    if (screenOn) {
      digitalWrite(TFT_LED, LOW);
      tft.fillScreen(TFT_BLACK);
      screenOn = false;
    }
    delay(1000);
    return;
  } else if (currentHour >= 9 || currentHour < 2 || (currentHour == 2 && currentMin < 5)) {
    if (!screenOn) {
      digitalWrite(TFT_LED, HIGH);
      screenOn = true;
      lastDisplayedHour = -1;
    }
  }
  
  if (!screenOn) {
    delay(1000);
    return;
  }
  
  Task* currentTask = findCurrentTask(currentHour, currentMin);
  
  if (currentTask == nullptr) {
    if (lastDisplayedHour != currentHour || lastDisplayedMin != currentMin) {
      displayTextActivity("Free Time", currentHour, currentMin);
      lastDisplayedHour = currentHour;
      lastDisplayedMin = currentMin;
    }
    delay(1000);
    return;
  }
  
  switch(currentTask->type) {
    case STUDY: {
      int gifX = (320 - study_animation_width) / 2;
      int gifY = 40 + ((240 - 40 - study_animation_height) / 2);
      tft.fillScreen(TFT_BLACK);
      drawHeaderInfo(currentTask->activity, currentHour, currentMin);
      for(int i = 0; i < study_frames; i++) {
        updateTime();
        tft.pushImage(gifX, gifY, study_animation_width, study_animation_height, (uint16_t*)study[i]);
        delay(80);
      }
      break;
    }
    case EAT: {
      int gifX = (320 - eat_animation_width) / 2;
      int gifY = 40 + ((240 - 40 - eat_animation_height) / 2);
      tft.fillScreen(TFT_BLACK);
      drawHeaderInfo(currentTask->activity, currentHour, currentMin);
      for(int i = 0; i < eat_frames; i++) {
        updateTime();
        tft.pushImage(gifX, gifY, eat_animation_width, eat_animation_height, (uint16_t*)eat[i]);
        delay(80);
      }
      break;
    }
    case RELAX: {
      int gifX = (320 - relax_animation_width) / 2;
      int gifY = 40 + ((240 - 40 - relax_animation_height) / 2);
      tft.fillScreen(TFT_BLACK);
      drawHeaderInfo(currentTask->activity, currentHour, currentMin);
      for(int i = 0; i < relax_frames; i++) {
        updateTime();
        tft.pushImage(gifX, gifY, relax_animation_width, relax_animation_height, (uint16_t*)relax[i]);
        delay(80);
      }
      break;
    }
    case TEXT_ONLY:
      if (lastDisplayedHour != currentHour || lastDisplayedMin != currentMin) {
        displayTextActivity(currentTask->activity, currentHour, currentMin);
        lastDisplayedHour = currentHour;
        lastDisplayedMin = currentMin;
      }
      delay(1000);
      break;
  }
}
