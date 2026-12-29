#include <assert.h>
#include <math.h>
#include <stdbool.h>
#include <stdio.h>

#define MAXDIM 50
#define MAXVERTS (MAXDIM * MAXDIM)

struct {
	int n;
	int i, j;
	int links[4];
} verts[MAXVERTS];

int grid[MAXDIM][MAXDIM];

bool connected(int x, int y)
{
	for (int i = 0; i < 4; i++)
		if (verts[x].links[i] == y)
			return true;
	return false;
}

void insert(int x, int y)
{
	for (int i = 0; i < 4; i++)
		if (verts[x].links[i] == 0) {
			verts[x].links[i] = y;
			verts[x].n++;
			break;
		}
}

void erase(int x, int y) {
	for (int i = 0; i < 4; i++)
		if (verts[x].links[i] == y) {
			verts[x].links[i] = 0;
			verts[x].n--;
			break;
		}
}

void connect(int x, int y)
{
	if (!connected(x, y)) {
		insert(x, y);
		insert(y, x);
	}
}

void disconnect(int x, int y)
{
	erase(x, y);
	erase(y, x);
}

const int di[] = { 0, 1, 0, -1 };
const int dj[] = { 1, 0, -1, 0 };

int ploti = 1, plotj = 1;
int maxi = 0, maxj = 0;

void plot(int x, int d)
{
	//printf("plot %d: %d %d\n", x, ploti, plotj);
	grid[ploti][plotj] = x;
	verts[x].i = ploti;
	verts[x].j = plotj;
	if (ploti > maxi) maxi = ploti;
	if (plotj > maxj) maxj = plotj;
	ploti += di[d];
	plotj += dj[d];
}

void plotinner(int x, int d)
{
	d = (d + 1) % 4;
	int i = ploti + di[d];
	int j = plotj + dj[d];
	//printf("plotinner %d: %d %d\n", x, i, j);
	grid[i][j] = x;
	verts[x].i = i;
	verts[x].j = j;
}

int main()
{
	FILE* input = fopen("day6.txt", "r");

	for (int x, y; 2 == fscanf(input, "%d-%d", &x, &y); ) {
		do {
			connect(x, y);
			connect(y, x);
		} while (1 == fscanf(input, ",%d", &y));
	}

	int curr = 0;
	for (int x = 0; x < MAXVERTS; x++)
		if (verts[x].n == 2) {
			curr = x;
			break;
		}

	int next = verts[curr].links[0];
	while (verts[curr].n != 0) {
		int pending[MAXDIM * 4][2] = { 0 };
		int npending = 0;
		for (int d = 0; d < 4; d++) {
			do {
				plot(curr, d);
				disconnect(curr, next);
				curr = next;
				next = 0;
				for (int i = 0; i < 4; i++) {
					int adj = verts[curr].links[i];
					if (verts[adj].n == 4) {
						plotinner(adj, d);
						pending[npending][0] = curr;
						pending[npending][1] = adj;
						npending++;
					} else if (verts[adj].n != 0) {
						next = adj;
					}
				}
				assert(next || verts[curr].n < 2);
			} while (verts[curr].n == 2);
		}
		while (npending--)
			disconnect(pending[npending][0], pending[npending][1]);

		ploti++;
		plotj++;
		curr = grid[ploti][plotj];
		assert(curr);

		next = 0;
		for (int i = 0; i < 4; i++) {
			int adj = verts[curr].links[i];
			if (verts[adj].j == plotj + 1) {
				next = adj;
				break;
			}
		}
		assert(next || verts[curr].n == 0);
	}

	/*for (int i = 1; i <= maxi; i++) {
		for (int j = 1; j <= maxj; j++)
			printf("%5d", grid[i][j]);
		printf("\n");
	}*/

	printf("%d\n", grid[(1 + maxi) / 2][(1 + maxj) / 2]);

	if (maxi > 3) {
		int deltai = verts[2].i - verts[1].i;
		int deltaj = verts[2].j - verts[1].j;
		int i = verts[2026].i - verts[1].i;
		int j = verts[2026].j - verts[1].j;
		if (abs(deltai) != 18) {
			int temp;
			temp = deltai, deltai = deltaj, deltaj = temp;
			temp = i, i = j, j = temp;
		}
		if (deltai > 0) i *= -1;
		if (deltaj < 0) j *= -1;
		i += 47;
		j += 30;

		printf("%d,%d\n", i, j);
	}
}
