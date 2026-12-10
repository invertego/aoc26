#include <assert.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define NMAX 256

typedef struct
{
	int i, j;
} coord_t;

#define R 1
#define L 2
#define D 4
#define U 8

const int chartomask[128] = {
	['-'] = R | L,
	['F'] = R | D,
	['7'] = L | D,
	['L'] = R | U,
	['J'] = L | U,
	['|'] = D | U,
};

const int chartocost[128] = {
	['|'] = 2,
	['-'] = 3,
	['F'] = 5,
	['7'] = 7,
	['L'] = 11,
	['J'] = 13,
	['.'] = 0,
	['#'] = 0,
};

const char traces[] = { '-', 'F', '7', 'L', 'J', '|' };

char masktochar[16];

void initlookup()
{
	for (int c = 0; c < 128; c++) {
		int m = chartomask[c];
		if (m) masktochar[m] = c;
	}
}

const int di[] = { 0,  0, 1, -1, };
const int dj[] = { 1, -1, 0,  0, };

#define G(i, j) grid[i + 1][j + 1]
char grid[NMAX][NMAX];
int n;
int ntraces;
bool visit[NMAX][NMAX];
coord_t open[NMAX * NMAX];
int nopen;

int flipdir(int d)
{
	return d ^ 1;
}

int dirtomask(int d)
{
	return 1 << d;
}

int masktodir(int m)
{
	for (int d = 0; d < 4; d++) {
		if (m & dirtomask(d)) {
			return d;
		}
	}
	abort();
}

int popcount(int m)
{
	int n = 0;
	while (m > 0) {
		n += m & 1;
		m >>= 1;
	}
	return n;
}

void connections(int i, int j, int* pmust, int* pmay)
{
	int must = 0, may = 0;
	for (int d = 0; d < 4; d++) {
		char c = G(i + di[d], j + dj[d]);
		int outgoing = dirtomask(d);
		int incoming = dirtomask(flipdir(d));
		if (c == '.') {
			may |= outgoing;
		}
		else if (c == '#') {
			// nothing
		}
		else if (incoming & chartomask[c]) {
			may |= outgoing;
			must |= outgoing;
		}
	}
	*pmust = must;
	*pmay = may;
}

int fix()
{
	int count = 0;
	for (int i = 0; i < n; i++) {
		for (int j = 0; j < n; j++) {
			if (G(i, j) != '.') continue;
			int must = 0, may = 0;
			connections(i, j, &must, &may);
			if (popcount(must) == 2) {
				G(i, j) = masktochar[must];
				count++;
			}
			else if (popcount(may) == 2) {
				G(i, j) = masktochar[may];
				count++;
			}
		}
	}
	return count;
}

coord_t plotstack[NMAX * NMAX];
int nplotstack;

void plot(int i, int j, char c)
{
	plotstack[nplotstack++] = (coord_t){ i, j };
	G(i, j) = c;
}

void unplot()
{
	coord_t c = plotstack[--nplotstack];
	G(c.i, c.j) = '.';
}

bool findcycle(int i, int j)
{
	int m = chartomask[G(i, j)];
	assert(m);
	int indir = masktodir(m);
	int travel = 0;
	memset(visit, 0, sizeof(visit));
	do {
		char c = G(i, j);
		if (c == '.') return false;
		m = chartomask[c];
		assert(m);
		visit[i][j] = true;
		int outdir = masktodir(m & ~dirtomask(indir));
		i += di[outdir];
		j += dj[outdir];
		indir = flipdir(outdir);
		travel++;
	} while (!visit[i][j]);

	return travel < ntraces;
}

bool fixadjacent(int i, int j)
{
	nopen = 0;
	for (int d = 0; d < 4; d++) {
		open[nopen++] = (coord_t){ i + di[d], j + dj[d] };
	}

	while (nopen > 0) {
		coord_t coord = open[--nopen];
		i = coord.i;
		j = coord.j;
		char c = G(i, j);
		if (c == '#' || c == '\0') continue;

		int must = 0, may = 0;
		connections(i, j, &must, &may);
		if (popcount(must) > 2 || popcount(may) < 2) {
			return false;
		}
		
		if (c == '.') {
			int trace = 0;
			if (popcount(must) == 2) {
				trace = must;
			}
			else if (popcount(may) == 2) {
				trace = may;
			}

			if (trace) {
				plot(i, j, masktochar[trace]);
				if (findcycle(i, j)) {
					return false;
				}

				for (int d = 0; d < 4; d++) {
					open[nopen++] = (coord_t){ i + di[d], j + dj[d] };
				}
			}
		}
	}

	return true;
}

bool nextdot(int* pi, int* pj)
{
	int i = *pi, j = *pj;
	for (; i < n; i++) {
		for (; j < n; j++) {
			if (G(i, j) == '.') {
				*pi = i;
				*pj = j;
				return true;
			}
		}
		j = 0;
	}
	return false;
}

bool solve(int i, int j)
{
	if (!nextdot(&i, &j)) {
		return true;
	}

	int must = 0, may = 0;
	connections(i, j, &must, &may);
	for (int t = 0; t < sizeof(traces); t++) {
		char trace = traces[t];
		int m = chartomask[trace];
		// must is a subset of m and m is a subset of may
		if ((m & must) == must && (m & may) == m) {
			int initplotstack = nplotstack;
			plot(i, j, trace);
			if (!findcycle(i, j)) {
				if (fixadjacent(i, j)) {
					if (solve(i, j + 1)) {
						return true;
					}
				}
			}
			while (nplotstack > initplotstack) {
				unplot();
			}
		}
	}

	return false;
}

long long cost()
{
	long long sum = 0;
	for (int i = 0; i < n; i++) {
		for (int j = 0; j < n; j++) {
			char c = G(i, j);
			long long factor = 1 + i + j * 1000;
			sum += chartocost[c] * factor;
		}
	}
	return sum;
}

int main()
{
	initlookup();

	FILE* input = fopen("day9.txt", "r");
	while (1 == fscanf(input, "%s", &G(n, 0))) n++;

	for (int i = 0; i < n; i++) {
		for (int j = 0; j < n; j++) {
			if (G(i, j) != '#') ntraces++;
		}
	}

	while (fix());
	printf("%lld\n", cost());

	solve(0, 0);
	printf("%lld\n", cost());
}
