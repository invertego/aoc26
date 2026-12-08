#include <math.h>
#include <stdio.h>
#include <string.h>

#define N 30000000
char buf[N + 10000];

int main()
{
	FILE* input = fopen("day8.txt", "r");
	int pstart, plength;
	fscanf(input, "Seed: %s\n", buf);
	fscanf(input, "Password start: %d\n", &pstart);
	fscanf(input, "Password length: %d\n", &plength);

	int seedlen = (int)strlen(buf);
	int len = seedlen;
	for (int n = 0; len < N; n++) {
		for (int i = n * 2; i >= n; i--) {
			buf[len++] = buf[i];
		}
	}

	printf("%.*s\n", plength, buf + pstart - 1);

	double x = 100000000000000.0 + pstart - seedlen - 1;
	double y = floor(sqrt(0.25 + 2.0 * x) - 0.5);
	double z = y * (y + 1) / 2;
	int n = (int)y;
	int o = (int)(x - z);
	for (int i = 0; i < plength; i++) {
		putchar(buf[2 * n - o - i]);
	}
	printf("\n");
}
