/*
 * display.c
 *
 *  Created on: 26 thg 11, 2026
 *      Author: Lenovo
 *
 *  Bố cục LCD (16 ký tự mỗi dòng):
 *    AUTO   : "AUTO 1:R05 2:G03"   | "T:28.5C H:65.2% "
 *    MANUAL : "MAN  1:R   2:G  "   | "T:28.5C H:65.2% "
 *    TUNING : "TUNE RED   = 05 "   | "R05 A02 G03     "  (hoặc "ERR: R != G+A" trong 2 s)
 *  Ký hiệu màu: R = Đỏ, A = Vàng, G = Xanh, - = Tắt.
 */

#include "display.h"
#include "fsm_automatic.h"
#include "fsm_manual.h"
#include "fsm_tuning.h"
#include <stdio.h>
#include <string.h>

static char shown[2][LCD_COLS + 1];

static char light_char(LightState s) {
	switch (s) {
	case LIGHT_RED:   return 'R';
	case LIGHT_AMBER: return 'A';
	case LIGHT_GREEN: return 'G';
	default:          return '-';
	}
}

static uint32_t clamp99(uint32_t v) {
	return (v > 99) ? 99 : v;
}

static int to_x10(float v) {
	return (int)(v >= 0.0f ? v * 10.0f + 0.5f : v * 10.0f - 0.5f);
}

static void build_env_line(char *buf) {
	int t = to_x10(DHT20_GetTemperature());
	int h = to_x10(DHT20_GetHumidity());
	const char *t_sign = (t < 0) ? "-" : "";
	if (t < 0) t = -t;
	snprintf(buf, LCD_COLS + 1, "T:%s%d.%dC H:%d.%d%%", t_sign, t / 10, t % 10, h / 10, h % 10);
}

static void pad_line(char *buf) {
	size_t len = strlen(buf);
	while (len < LCD_COLS) buf[len++] = ' ';
	buf[LCD_COLS] = '\0';
}

static void write_line_if_changed(uint8_t row, char *buf) {
	pad_line(buf);
	if (strcmp(shown[row], buf) != 0) {
		LCD_SetCursor(row, 0);
		LCD_PrintString(buf);
		strcpy(shown[row], buf);
	}
}

void display_invalidate(void) {
	shown[0][0] = '\0';
	shown[1][0] = '\0';
}

void display_run(void) {
	char line0[LCD_COLS + 1];
	char line1[LCD_COLS + 1];

	if (FSM_status >= INIT_FSM_AUTOMATIC && FSM_status <= AMBER1_RED2) {
		snprintf(line0, sizeof(line0), "AUTO 1:%c%02lu 2:%c%02lu",
				light_char(lane1.currentState), (unsigned long)clamp99(lane1.counter),
				light_char(lane2.currentState), (unsigned long)clamp99(lane2.counter));
		build_env_line(line1);
	} else if (FSM_status >= INIT_FSM_MANUAL && FSM_status <= AMBER1_RED2_MAN) {
		snprintf(line0, sizeof(line0), "MAN  1:%c   2:%c",
				light_char(lane1.currentState), light_char(lane2.currentState));
		build_env_line(line1);
	} else if (FSM_status >= INIT_FSM_TUNING && FSM_status <= TUNING_GREEN) {
		const TimeLed *d = fsm_tuning_get_draft();
		const char *name;
		uint32_t value;
		switch (FSM_status) {
		case TUNING_AMBER: name = "AMBER"; value = d->Yellow; break;
		case TUNING_GREEN: name = "GREEN"; value = d->Green;  break;
		default:           name = "RED";   value = d->Red;    break;
		}
		snprintf(line0, sizeof(line0), "TUNE %-5s = %02lu", name, (unsigned long)clamp99(value));

		if (fsm_tuning_has_error()) {
			snprintf(line1, sizeof(line1), "ERR: R != G+A");
		} else {
			snprintf(line1, sizeof(line1), "R%02lu A%02lu G%02lu",
					(unsigned long)clamp99(d->Red),
					(unsigned long)clamp99(d->Yellow),
					(unsigned long)clamp99(d->Green));
		}
	} else {
		line0[0] = '\0';
		line1[0] = '\0';
	}

	write_line_if_changed(0, line0);
	write_line_if_changed(1, line1);
}
