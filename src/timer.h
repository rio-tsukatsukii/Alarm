#ifndef TIMER_H
#define TIMER_H

#include <stdint.h>

struct timer_t {
	uint64_t delay;
	struct timer_t *next_timer;
};

void timer_push(uint64_t delay, struct timer_t **head);
void timer_pop(struct timer_t **head);

#endif
