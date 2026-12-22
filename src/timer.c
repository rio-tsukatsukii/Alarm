#include <stdio.h>
#include <stdlib.h>
#include "timer.h"

void timer_push(uint64_t delay, struct timer_t **head)
{
	struct timer_t *new_timer = malloc(sizeof(struct timer_t));
	struct timer_t *tmp = *head;

	new_timer->delay = delay;
	new_timer->next_timer = NULL;

	if (tmp == NULL) {
		*head = new_timer;
		return;
	}

	while (tmp->next_timer != NULL) {
		tmp = tmp->next_timer;
	}
	tmp->next_timer = new_timer;
}

void timer_pop(struct timer_t **head)
{
	struct timer_t *tmp = *head;

	*head = tmp->next_timer;

	free(tmp);
}
