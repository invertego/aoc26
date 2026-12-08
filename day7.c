#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAXVARS 1000
char vars[MAXVARS][8];
int nvars;

#define NX   (MAXVARS + 0)
#define NY   (MAXVARS + 1)
#define COLS (MAXVARS + 2)
double rows[1000][COLS];
int nrows;

int lookup(const char* name)
{
	for (int i = 0; i < nvars; i++) {
		if (!strcmp(vars[i], name))
			return i;
	}
	strcpy(vars[nvars], name);
	return nvars++;
}

void solve(const char* target)
{
	int ntarget = lookup(target);
	for (int i = 0; i < nrows; i++) {
		double* r = rows[i];
		bool nonzero = false;
		for (int n = 0; n < nvars; n++) {
			if (n != ntarget && r[n] != 0) {
				nonzero = true;
				break;
			}
		}
		if (!nonzero) {
			printf("%d,%d\n", (int)(r[NX] / r[ntarget]), (int)(r[NY] / r[ntarget]));
			break;
		}
	}
}

int main()
{
	FILE* input = fopen("day7.txt", "r");

	for (char line[100]; fgets(line, sizeof(line), input); ) {
		char sx, sy;
		int x, y;
		char n[3][8];
		double* r = rows[nrows++];
		if (3 == sscanf(line, "%s is at %d,%d", n[0], &x, &y)) {
			r[lookup(n[0])] = 1;
			r[NX] = x;
			r[NY] = y;
		} else if (6 == sscanf(line, "%s is %c%d,%c%d from %s", n[0], &sx, &x, &sy, &y, n[1])) {
			if (sx == '-') x *= -1;
			if (sy == '-') y *= -1;
			r[lookup(n[0])] = 1;
			r[lookup(n[1])] = -1;
			r[NX] = x;
			r[NY] = y;
		} else if (3 == sscanf(line, "%s is between %s and %s", n[0], n[1], n[2])) {
			r[lookup(n[0])] = 2;
			r[lookup(n[1])] = -1;
			r[lookup(n[2])] = -1;
			r[NX] = 0;
			r[NY] = 0;
		} else {
			abort();
		}
	}

	for (int n = 0; n < nvars; n++) {
		double* f = NULL;
		for (int i = 0; i < nrows; i++) {
			double* r = rows[i];
			if (r[n] != 0) {
				bool nonzero = false;
				for (int n2 = 0; n2 < nvars; n2++) {
					if (n == n2) { break; }
					if (r[n2] != 0) {
						nonzero = true;
						break;
					}
				}
				if (!nonzero) {
					f = r;
					break;
				}
			}
		}
		if (f) {
			for (int i = 0; i < nrows; i++) {
				double* r = rows[i];
				if (r != f && r[n] != 0) {
					double m = -r[n] / f[n];
					for (int k = 0; k < COLS; k++) {
						r[k] = r[k] + f[k] * m;
					}
				}
			}
		}
	}

#if 0
	FILE* matrix = fopen("matrix.txt", "w");
	for (int i = 0; i < nrows; i++) {
		for (int j = 0; j < nvars; j++) {
			fprintf(matrix, "%6.2f ", rows[i][j]);
		}
		fprintf(matrix, "%10.2f ", rows[i][NX]);
		fprintf(matrix, "%10.2f ", rows[i][NY]);
		fprintf(matrix, "\n");
	}
	fclose(matrix);
#endif

	solve("SHOVEL");
	solve("X");
}
