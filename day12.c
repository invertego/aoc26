#include <stdbool.h>
#include <stdio.h>
#include <string.h>

#define NMAX 32

typedef struct {
	int i, j, d;
} coord_t;

enum { D, U, R, L };

const int di[] = { 1, -1, 0,  0 };
const int dj[] = { 0,  0, 1, -1 };

char rooms[128][2][NMAX][NMAX];
int n;

long long cache[128][10][4][4];

long long solve(char room, int level, int dstart, int dend)
{
	long long result = cache[room][level][dstart][dend];
	if (result) return result;
	result = -1;

	long long dist[NMAX][NMAX][4] = { 0 };
	coord_t open[NMAX * 2] = { 0 };
	int nopen = 0;

	coord_t start = { n / 2, n / 2 };
	switch (dstart) {
	case D: start.i = 0; break;
	case U: start.i = n - 1; break;
	case R: start.j = 0; break;
	case L: start.j = n - 1; break;
	}
	open[nopen++] = (coord_t){ start.i, start.j, dstart };
	dist[start.i][start.j][dstart] = 1;

	while (nopen) {
		coord_t u = open[--nopen];
		long long udist = dist[u.i][u.j][u.d];
		for (int d = 0; d < 4; d++) {
			if (d == (u.d ^ 1)) continue;
			coord_t v = { u.i + di[d], u.j + dj[d], d };
			bool inbounds = v.i >= 0 && v.j >= 0 && v.i < n && v.j < n;
			bool atend = !inbounds && v.d == dend;
			char vroom = inbounds ? rooms[room][level == 0][v.i][v.j] : '#';
			if (vroom != '#' || atend) {
				long long uvdist = 1;
				if (level > 0) {
					char uroom = rooms[room][level == 0][u.i][u.j];
					uvdist = solve(uroom, level - 1, u.d, v.d);
				}
				if (uvdist > 0) {
					if (atend) {
						result = udist + uvdist - 1;
						goto done;
					}
					if (!dist[v.i][v.j][v.d]) {
						dist[v.i][v.j][v.d] = udist + uvdist;
						open[nopen++] = v;
					}
				}
			}
		}
	}

done:
	//printf("r:%c l:%d s:%d e:%d d:%lld\n", room, level, dstart, dend, result)
	cache[room][level][dstart][dend] = result;
	return result;
}

int main()
{
	FILE* input = fopen("day12.txt", "r");

	char line[NMAX];
	char name = 0;
	int m = 0, r = 0;
	while (fgets(line, sizeof(line), input)) {
		int len = (int)strcspn(line, "\n");
		if (1 == sscanf(line, "Room \"%c\":", &name)) {
			m = r = 0;
		}
		else if (len == 0) {
			if (r > 0) {
				r = 0;
				m++;
			}
		}
		else {
			n = len;
			memcpy(rooms[name][m][r], line, n);
			r++;
		}
	}

	long long dist = solve('T', 8 + 1, R, R) - 1;
	printf("dist %lld\n", dist);
}
