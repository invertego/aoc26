#include <stdbool.h>
#include <stdio.h>
#include <string.h>

char line[10 + 1];
char text[20000 + 1];

int solve(const char* buf)
{
	int sum = 0;
	size_t len = strlen(buf);
	for (int n = 1; n <= len; n++) {
		bool fail = false;
		for (int i = 0; i < n; i++) {
			char c = '?';
			for (int j = i; j < len; j += n) {
				if (buf[j] == '?') {
					// no-op
				} else if (c == '?') {
					c = buf[j];
				} else if (c != buf[j]) {
					fail = true;
					goto done;
				}
			}
		}
	done:
		if (!fail) {
			sum += n;
			break;
		}
	}
	return sum;
}

int main()
{
	FILE* input = fopen("day4.txt", "r");
	int sum1 = 0, sum2 = 0;
	while (1 == fscanf(input, "%s", line)) {
		sum1 += solve(line);
		strcat(text, line);
	}
	sum2 = solve(text);
	printf("%d %d\n", sum1, sum2);
}
