#include <stdio.h>
#include <string.h>

const char lookup[] = "roygbv";

int dist(int x, int y)
{
	int d = (y + 6 - x % 6) % 6;
	return d ? d : 6;
}

int main()
{
	FILE* input = fopen("day2.txt", "r");

	for (char buf[2000]; 1 == fscanf(input, "%s", buf); ) {
		int n = (int)strlen(buf);
		int counts[6] = { 0 };
		int d1 = 0, d2 = 0;

		for (int i = 0; i < n; i++) {
			int x = (int)(strchr(lookup, buf[i]) - lookup);
			d1 += dist(d1, x);
			counts[x]++;
		}

		for (int i = 0; i < n; ) {
			int xmax = 0;
			int stepmax = 0;
			for (int x = 0; x < 6; x++) {
				if (!counts[x]) continue;
				int step = dist(d2, x);
				if (step > stepmax) {
					stepmax = step;
					xmax = x;
				}
			}
			i += counts[xmax];
			d2 += stepmax + 6 * (counts[xmax] - 1);
			counts[xmax] = 0;
		}

		printf("%d %d\n", d1, d2);
	}
}
