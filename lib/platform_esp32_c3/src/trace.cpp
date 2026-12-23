#include "platform/trace.h"

#include <Arduino.h>

void do_print(const char *msg) {
  Serial.print(msg);
}
