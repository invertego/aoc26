#include <stdio.h>
#include <stdlib.h>

int ids[500];
int n = 0;
int counts[1000];

int compare(const void* va, const void* vb)
{
	const int* a = va, * b = vb;
	return counts[*a] - counts[*b];
}

int main()
{
	FILE* input = fopen("day1.txt", "r");
	for (int x; 1 == fscanf(input, "%d", &x); ) {
		if (!counts[x]++) ids[n++] = x;
	}

	qsort(ids, n, sizeof(ids[0]), compare);

	int prodMax = 1, prodMin = 1;
	for (int i = 0; i < 3; i++) {
		prodMax *= ids[n - 1 - i];
		prodMin *= ids[i];
	}
	printf("%d %d\n", prodMax, prodMin);
}
