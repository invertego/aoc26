#include <stdio.h>

#define BOUNDS(i) ((i) >= 0 && (i) < (n))
#define A(i, j) a[i][j]
char a[150][150];
int n;

int main()
{
	FILE* input = fopen("day3.txt", "r");
	while (1 == fscanf(input, "%s", &A(n, 0))) n++;
	
	int count1 = 0, count2 = 0;
	for (int i0 = 0; i0 + 1 < n; i0++) {
		for (int j0 = 0; j0 + 1 < n; j0++) {
			if (A(i0, j0) != '#') continue;
			for (int i1 = i0; i1 < n; i1++) {
				for (int j1 = j0 + 1; j1 < n; j1++) {
					if (A(i1, j1) != '#') continue;
					int di = i1 - i0, dj = j1 - j0;
					int i2 = i0 + dj, j2 = j0 - di;
					int i3 = i2 + di, j3 = j2 + dj;
					if (BOUNDS(i2) && BOUNDS(j2) &&
						BOUNDS(i3) && BOUNDS(j3) &&
						A(i2, j2) == '#' &&
						A(i3, j3) == '#') {
							//printf("(%d %d) (%d %d) (%d %d) (%d %d)\n",
								//i0, j0, i1, j1, i2, j3, i3, j3);
							if (i0 == i1) count1++;
							count2++;
					}
				}
			}
		}
	}

	printf("%d %d\n", count1, count2);
}
