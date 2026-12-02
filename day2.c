#include <stdio.h>
#include <string.h>

const char lookup[] = "roygbv";

int index(char c)
{
	return (int)(strchr(lookup, c) - lookup);
}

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
			int x = index(buf[i]);
			d1 += dist(d1, x);
			counts[x]++;
		}

		for (int i = 0; i < 6; i++) {
			int x = index("rvbgyo"[i]);
			if (!counts[x]) continue;
			d2 += dist(d2, x) + 6 * (counts[x] - 1);
		}

		printf("%d %d\n", d1, d2);
	}
}
