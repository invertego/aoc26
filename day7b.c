#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
	char name[8];
	bool f;
	int x, y;
} Coord;

Coord coords[1000];
int ncoords;

typedef struct {
	enum { Assign, Relative, Between } op;
	Coord* coords[3];
	int x, y;
} Rule;

Rule rules[1000];
int nrules;

Coord* lookup(const char* name)
{
	for (int i = 0; i < ncoords; i++) {
		if (!strcmp(coords[i].name, name))
			return &coords[i];
	}
	Coord* coord = &coords[ncoords++];
	strcpy(coord->name, name);
	return coord;
}

int main()
{
	FILE* input = fopen("day7.txt", "r");

	for (char line[100]; fgets(line, sizeof(line), input); ) {
		char sx, sy;
		char name[3][8];
		Rule* r = &rules[nrules++];
		if (3 == sscanf(line, "%s is at %d,%d",
			name[0], &r->x, &r->y)) {

			r->op = Assign;
			r->coords[0] = lookup(name[0]);
		} else if (6 == sscanf(line, "%s is %c%d,%c%d from %s",
			name[0], &sx, &r->x, &sy, &r->y, name[1])) {

			r->op = Relative;
			r->coords[0] = lookup(name[0]);
			r->coords[1] = lookup(name[1]);
			if (sx == '-') r->x *= -1;
			if (sy == '-') r->y *= -1;
		} else if (3 == sscanf(line, "%s is between %s and %s",
			name[0], name[1], name[2])) {

			r->op = Between;
			r->coords[0] = lookup(name[0]);
			r->coords[1] = lookup(name[1]);
			r->coords[2] = lookup(name[2]);
		} else {
			abort();
		}
	}

	Coord* shovel = lookup("SHOVEL");
	while (!shovel->f) {
		for (int i = 0; i < nrules; i++) {
			Rule* rule = &rules[i];
			Coord** c = rule->coords;
			if (rule->op == Assign) {
				if (!c[0]->f) {
					c[0]->x = rule->x;
					c[0]->y = rule->y;
					c[0]->f = true;
				}
			} else if (rule->op == Relative) {
				if (!c[0]->f && c[1]->f) {
					c[0]->x = c[1]->x + rule->x;
					c[0]->y = c[1]->y + rule->y;
					c[0]->f = true;
				} else if (c[0]->f && !c[1]->f) {
					c[1]->x = c[0]->x - rule->x;
					c[1]->y = c[0]->y - rule->y;
					c[1]->f = true;
				}
			} else if (rule->op == Between) {
				if (!c[0]->f && c[1]->f && c[2]->f) {
					c[0]->x = (c[1]->x + c[2]->x) / 2;
					c[0]->y = (c[1]->y + c[2]->y) / 2;
					c[0]->f = true;
				} else if (c[0]->f && !c[1]->f && c[2]->f) {
					c[1]->x = c[0]->x * 2 - c[2]->x;
					c[1]->y = c[0]->y * 2 - c[2]->y;
					c[1]->f = true;
				} else if (c[0]->f && c[1]->f && !c[2]->f) {
					c[2]->x = c[0]->x * 2 - c[1]->x;
					c[2]->y = c[0]->y * 2 - c[1]->y;
					c[2]->f = true;
				}
			}
		}
	}

	printf("%d,%d\n", shovel->x, shovel->y);
}
