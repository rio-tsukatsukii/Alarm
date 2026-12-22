#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "pico/stdlib.h"
#include "pico/cyw43_arch.h"
#include "hardware/clocks.h"

#include "timer.h"
#include "input.h"

#define ALARM_NUM	(0)
#define ALARM_IRQ	timer_hardware_alarm_get_irq_num(timer_hw, ALARM_NUM)

static volatile bool alarm_fired;

static void alarm_irq(void)
{
	hw_clear_bits(&timer_hw->intr, 1U << ALARM_NUM);

	alarm_fired = true;
}

static void alarm_in_us(uint32_t delay_us)
{
#ifdef LOG_TIMERS

	uint64_t delay = 1 * D;
	int i = 0, count = 0;
	char *unit[] = {"us", "ms", "s", "m", "h", "d"};

	printf("Setting alarm for");

	do {
		if (delay >= D) {
			i = 5;
			count = delay / D;
			delay -= count * D;
			printf(" %d%s", count, unit[i]);
			i = 0;
		} else if (delay >= H) {
			i = 4;
			count = delay / H;
			delay -= count * H;
			printf(" %d%s", count, unit[i]);
			i = 0;
		} else if (delay >= M) {
			i = 3;
			count = delay / M;
			delay -= count * M;
			printf(" %d%s", count, unit[i]);
			i = 0;
		} else if (delay >= S) {
			i = 2;
			count = delay / S;
			delay -= count * S;
			printf(" %d%s", count, unit[i]);
			i = 0;
		} else if (delay >= MS) {
			i = 1;
			count = delay / MS;
			delay -= count * MS;
			printf(" %d%s", count, unit[i]);
			i = 0;
		} else {
			count = delay;
			delay -= count;
			printf(" %d%s", count, unit[i]);
		}
	} while (delay) ;

	putchar('\n');

#endif /* LOG_TIMERS */

	hw_set_bits(&timer_hw->inte, 1U << ALARM_NUM);

	irq_set_exclusive_handler(ALARM_IRQ, alarm_irq);

	irq_set_enabled(ALARM_IRQ, true);

	uint64_t target = timer_hw->timerawl + delay_us;

	timer_hw->alarm[ALARM_NUM] = (uint32_t) target;
}

static inline void toupper_s(char *s)
{
	while (*s) {
		*s = toupper(*s);
		s++;
	}
}

int main()
{
	struct timer_t *head = NULL;
	uint32_t target = 0, now_time = 0;
	char buf[128];

	stdio_init_all();

	if (cyw43_arch_init())
		return -1;

	sleep_ms(1000);

prompt_loop:
	while (stdio_getchar_timeout_us(5000)
			!= PICO_ERROR_TIMEOUT) ;
	buf[0] = '\0';
	while (1) {
		printf("> ");
		fgets(buf, 127, stdin);

		toupper_s(buf);

		if (!strcmp(buf, "ADD_TIMER\n")) {
			if (!head) {
				get_timers(&head);
			} else {
				printf("Set of timers already exists\n");
			}
		} else if (!strcmp(buf, "DELETE_TIMER\n")) {
			if (head) {
				while (head)
					timer_pop(&head);
			} else {
				printf("No set of timers found\n");
			}
		} else if (!strcmp(buf, "START_TIMER\n")) {
			break;
		} else {
			printf("Bad command\n");
			/* Flush any remaining bad input and invalidate
			   received input */
			while (stdio_getchar_timeout_us(5000)
					!= PICO_ERROR_TIMEOUT) ;
			buf[0] = '\0';
		}
	}

	target = time_us_32();
	while (true) {
		uint64_t remaining = head->delay;
		while (remaining > 0) {
			uint32_t chunk = remaining > (1ULL << 32)
				? (1ULL << 32)
				: remaining;
			target += chunk;

			alarm_fired = false;

			now_time = time_us_32();
			uint32_t delay = target - now_time;
			if ((int32_t) delay <= 0)
				break;

			alarm_in_us(delay);

			while (!alarm_fired) ;

			remaining -= chunk;
		}

		cyw43_arch_gpio_put(CYW43_WL_GPIO_LED_PIN, 1);
		busy_wait_us(75000);
		cyw43_arch_gpio_put(CYW43_WL_GPIO_LED_PIN, 0);

		timer_pop(&head);
		if (!head) {
			goto prompt_loop;
		}
	}
}
