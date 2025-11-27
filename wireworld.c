#include "wireworld.h"
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#ifdef _WIN32
#include <conio.h>
#else
#include <stdio.h>
#define clrscr() printf("\e[1;1H\e[2J")
#endif

static inline int
idx_to_xy(int length, int x, int y)
{
	return y * length + x;
}

static inline int
x_from_idx(int lengthg, int x, int y)
{
	return x % lengthg;
}

static inline int
y_from_idx(int lengthg, int x, int y)
{
	return x / lengthg;
}

struct world *
world_new(int length)
{
	struct world *w = (struct world *) malloc(sizeof(struct world));
	if (w == NULL) {
		fprintf(stderr, "Failed to allocate world struct\n");
		exit(1);
	}

	w->cells = (uint8_t *) calloc(length * length, 1);
	if (w->cells == NULL) {
		fprintf(stderr, "Failed to allocate world cells\n");
		free(w);
		exit(1);
	}
	w->length = length;

	return w;
}

void
world_free(struct world *w)
{
	if (w != NULL) {
		if (w->cells != NULL) {
			free(w->cells);
		}
		free(w);
	}
}

void
world_set_cell(struct world *w, struct cell c)
{
	int idx = idx_to_xy(w->length, c.x, c.y);
	w->cells[idx] = (uint8_t) c.state;
}

void
world_next(struct world *w)
{
	int head_count;
	uint8_t *nextw = (uint8_t *) calloc(w->length * w->length, 1);
	if (nextw == NULL) {
		fprintf(stderr, "Failed to allocate next world state\n");
		world_free(w);
		exit(1);
	}
	memcpy(nextw, w->cells, w->length * w->length);

	for (int idx = 0; idx < w->length * w->length; idx++) {
		enum states state = (enum states) w->cells[idx];
		int x = x_from_idx(w->length, idx, 0);
		int y = y_from_idx(w->length, idx, 0);

		switch (state) {
		case STATE_EMPTY:
			break;
		case STATE_HEAD:
			nextw[idx] = (uint8_t) STATE_TAIL;
			break;
		case STATE_TAIL:
			nextw[idx] = (uint8_t) STATE_CONDUCTOR;
			break;
		case STATE_CONDUCTOR:
			head_count = 0;
			for (int dy = -1; dy <= 1; dy++) {
				for (int dx = -1; dx <= 1; dx++) {
					if (dx == 0 && dy == 0)
						continue; // Skip self
					int nx = x + dx;
					int ny = y + dy;
					if (nx >= 0 && nx < w->length && ny >= 0
					    && ny < w->length) {
						int nidx = idx_to_xy(w->length,
						                     nx,
						                     ny);
						if (w->cells[nidx]
						    == STATE_HEAD) {
							head_count++;
						}
					}
				}
			}
			if (head_count == 1 || head_count == 2) {
				nextw[idx] = (uint8_t) STATE_HEAD;
			}
			break;
		}
	}
	free(w->cells);
	w->cells = nextw;
}
void
world_print(struct world *w)
{
	printf("\n");
	for (int y = 0; y < w->length; y++) {
		for (int x = 0; x < w->length; x++) {
			int idx = idx_to_xy(w->length, x, y);
			enum states state = (enum states) w->cells[idx];
			switch (state) {
			case STATE_EMPTY:
				printf(" . ");
				break;
			case STATE_HEAD:
				printf(" H ");
				break;
			case STATE_TAIL:
				printf(" t ");
				break;
			case STATE_CONDUCTOR:
				printf(" # ");
				break;
			}
		}
		printf("\n");
	}
	printf("\n");
}

int
main(void)
{
	int len = 20, shift = 5;
	struct cell glider[] = {
	    {0, 1, STATE_CONDUCTOR},
	    {1, 0, STATE_HEAD},
	    {2, 0, STATE_TAIL},
	    {3, 0, STATE_CONDUCTOR},
	    {4, 0, STATE_CONDUCTOR},
	    {5, 1, STATE_CONDUCTOR},
	    {1, 2, STATE_CONDUCTOR},
	    {2, 2, STATE_CONDUCTOR},
	    {3, 2, STATE_CONDUCTOR},
	    {4, 2, STATE_CONDUCTOR},
	};

	struct world *w = world_new(len);

	for (int i = 0; i < sizeof(glider) / sizeof(glider[0]); i++) {
		glider[i].x += shift;
		glider[i].y += shift;
		world_set_cell(w, glider[i]);
	}

	char exit = 'q', input;
	while (1) {
		fflush(stdin);
		input = getchar();
		if (input == exit) {
			break;
		}

		clrscr();
		world_print(w);
		world_next(w);
	}

	world_free(w);
	return 0;
}
