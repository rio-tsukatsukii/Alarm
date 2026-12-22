#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "pico/stdio.h"

#include "input.h"
#include "timer.h"

#define		MS	(1000ULL)
#define		S	(MS * 1000ULL)
#define		M	(S * 60ULL)
#define		H	(M * 60ULL)
#define		D	(H * 24ULL)

void get_timers(struct timer_t **head)
{
	char buf[128];

	fgets(buf, 127, stdin);
	if (!strcmp(buf, "START_TIMERS\n")) {
		uint64_t timer = 1;
		char *unit;
		while (true) {
			fgets(buf, 127, stdin);

			if (!strcmp(buf, "END_TIMERS\n")) {
				printf("End of timers\n");
				break;
			}

			timer = strtoull(buf, &unit, 10);

			if (!strcmp(unit, "ms\n")) {
				timer *= MS;
			} else if (!strcmp(unit, "s\n")) {
				timer *= S;
			} else if (!strcmp(unit, "m\n")) {
				timer *= M;
			} else if (!strcmp(unit, "h\n")) {
				timer *= H;
			} else if (!strcmp(unit, "d\n")) {
				timer *= D;
			}

			timer_push(timer, head);
		}
	} else {
		printf("Bad command\n");
		while (stdio_getchar_timeout_us(5000)
				!= PICO_ERROR_TIMEOUT) ;
		return;
	}
}
