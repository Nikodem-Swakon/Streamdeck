#include "serial_time_sync.h"
#include "time_keeper.h"
#include <Arduino.h>

namespace {
String lineBuf;
}

namespace SerialTimeSync {

static void print2(uint8_t v) {
  if (v < 10) {
    Serial.print('0');
  }
  Serial.print(v);
}

static bool parseTimeLine(const String &line) {
  // Expected: TIME=HH:MM or TIME=HH:MM:SS
  if (!line.startsWith("TIME=")) return false;
  int eq = line.indexOf('=');
  String rest = line.substring(eq + 1);
  rest.trim();

  int c1 = rest.indexOf(':');
  if (c1 < 0) return false;
  int c2 = rest.indexOf(':', c1 + 1);

  int h = rest.substring(0, c1).toInt();
  int m = 0;
  int s = 0;
  if (c2 >= 0) {
    m = rest.substring(c1 + 1, c2).toInt();
    s = rest.substring(c2 + 1).toInt();
  } else {
    m = rest.substring(c1 + 1).toInt();
  }

  if (h < 0 || h > 23 || m < 0 || m > 59 || s < 0 || s > 59) return false;

  uint32_t seconds = (uint32_t)h * 3600UL + (uint32_t)m * 60UL + (uint32_t)s;
  TimeKeeper::setSecondsSinceMidnight(seconds);
  Serial.print("TIME-OK ");
  print2((uint8_t)h);
  Serial.print(':');
  print2((uint8_t)m);
  if (c2 >= 0) {
    Serial.print(':');
    print2((uint8_t)s);
  }
  Serial.println();
  return true;
}

void process() {
  while (Serial.available() > 0) {
    char ch = (char)Serial.read();
    if (ch == '\r') continue;
    if (ch == '\n') {
      String ln = lineBuf;
      lineBuf = "";
      ln.trim();
      if (ln.length() == 0) continue;
      if (!parseTimeLine(ln)) {
        // Could add other commands here later
      }
    } else {
      if (lineBuf.length() < 64) lineBuf += ch;
    }
  }
}

}


