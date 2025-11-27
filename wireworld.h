#ifndef WIREWORLD_H
#define WIREWORLD_H

#include <stdint.h>

enum states {
	STATE_EMPTY,
	STATE_HEAD,
	STATE_TAIL,
	STATE_CONDUCTOR,
};

struct cell {
	int x;
	int y;
	enum states state;
};

struct world {
	int length;
	uint8_t *cells;
};

struct world *world_new(int length);
void world_set_cell(struct world *w, struct cell c);
void world_next(struct world *w);
void world_free(struct world *w);
void world_print(struct world *w);

#endif
