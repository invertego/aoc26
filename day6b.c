#include <limits.h>
#include <stdio.h>

#define N 2027
int dist[N][N];

int main()
{
	FILE* input = fopen("day6.txt", "r");

	for (int x = 0; x < N; x++)
		for (int y = 0; y < N; y++)
			dist[x][y] = INT_MAX / 2;

	for (int x, y; 2 == fscanf(input, "%d-%d", &x, &y); ) {
		do {
			dist[x][x] = dist[y][y] = 0;
			dist[x][y] = dist[y][x] = 1;
		} while (1 == fscanf(input, ",%d", &y));
	}

	for (int k = 0; k < N; k++) {
		for (int i = 0; i < N; i++) {
			for (int j = 0; j < N; j++) {
				if (dist[i][j] > dist[i][k] + dist[k][j])
					dist[i][j] = dist[i][k] + dist[k][j];
			}
		}
	}

	int mini = 0;
	int minsum = INT_MAX;
	for (int i = 0; i < N; i++) {
		int sum = 0;
		for (int j = 0; j < N; j++) {
			if (dist[i][j] < N) sum += dist[i][j];
		}
		if (sum && sum < minsum) {
			mini = i;
			minsum = sum;
		}
	}

	printf("%d\n", mini);
}
