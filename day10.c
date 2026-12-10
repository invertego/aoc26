#include <assert.h>
#include <limits.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define WMAX 128
#define HMAX 64
#define RMAX 12

#define G(i, j) grid[i][j]
char grid[HMAX][WMAX];
int w, h;

#define COORD(i, j) (coord_t){ i, j }

typedef struct {
	char i, j;
} coord_t;

const int di[] = { 0, 1,  0, -1 };
const int dj[] = { 1, 0, -1,  0 };

typedef unsigned long long key_t;

coord_t dopen[HMAX * WMAX];
int ndopen;
int dmap[HMAX][WMAX];

void dfs(coord_t start)
{
	ndopen = 0;
	dopen[ndopen++] = start;
	dmap[start.i][start.j] = 0;

	while (ndopen > 0) {
		coord_t u = dopen[--ndopen];
		int dist = dmap[u.i][u.j];
		for (int d = 0; d < 4; d++) {
			coord_t v = COORD(u.i + di[d], u.j + dj[d]);
			if (dmap[v.i][v.j] < 0 && G(v.i, v.j) != '#') {
				dopen[ndopen++] = v;
				dmap[v.i][v.j] = dist + 1;
			}
		}
	}
}

#define NBUCKETS (1 << 2)
#define NELEMS (1 << 15)

typedef struct {
	key_t key;
	coord_t state[RMAX];
} elem_t;

typedef struct {
	elem_t elems[NELEMS];
	int n;
	int pri;
} bucket_t;

bucket_t buckets[NBUCKETS];
int nelems;

void qclear()
{
	nelems = 0;
	for (int i = 0; i < NBUCKETS; i++) {
		buckets[i].n = 0;
	}
}

int qsize()
{
	return nelems;
}

void qinsert(key_t key, const coord_t* state, int n, int pri)
{
	bucket_t* match = NULL, * empty = NULL;
	for (int i = 0; i < NBUCKETS; i++) {
		bucket_t* b = &buckets[i];
		if (b->pri == pri) {
			match = b;
			break;
		}
		if (!empty && b->n == 0) {
			empty = b;
		}
	}
	if (!match) {
		if (!empty) abort();
		match = empty;
		match->pri = pri;
	}

	bucket_t* b = match;
	if (b->n == NELEMS) abort();
	elem_t* e = &b->elems[b->n++];
	e->key = key;
	memcpy(e->state, state, sizeof(state[0]) * n);
	nelems++;
}

key_t qremovemin(coord_t* state, int n)
{
	bucket_t* min = NULL;
	for (int i = 0; i < NBUCKETS; i++) {
		bucket_t* b = &buckets[i];
		if (b->n > 0 && (!min || b->pri < min->pri)) {
			min = b;
		}
	}
	if (!min) abort();

	bucket_t* b = min;
	elem_t* e = &b->elems[--b->n];
	memcpy(state, e->state, sizeof(state[0]) * n);
	nelems--;
	return e->key;
}

#define NHASH (1 << 18)

typedef struct {
	key_t key;
	int value;
} hash_t;
hash_t hashes[NHASH];
int nhashes;

void tclear()
{
	memset(hashes, 0, sizeof(hashes));
	nhashes = 0;
}

int tsize()
{
	return nhashes;
}

void tassign(key_t key, int value)
{
	for (int i = 0; i < NHASH; i++) {
		int idx = (key + i) & (NHASH - 1);
		hash_t* h = &hashes[idx];
		if (h->key != key) {
			if (h->key != 0) continue;
			h->key = key;
			nhashes++;
		}
		h->value = value;
		return;
	}
	abort();
}

int tlookup(key_t key)
{
	for (int i = 0; i < NHASH; i++) {
		int idx = (key + i) & (NHASH - 1);
		hash_t* h = &hashes[idx];
		if (h->key == key) return h->value;
		if (h->key == 0) break;
	}
	return INT_MAX;
}

key_t key(const coord_t* state, int n, const coord_t* starts, const coord_t* ends)
{
	key_t k = 1;
	for (int i = 0; i < n; i++) {
		k = k * (ends[i].i - starts[i].i + 1) + (state[i].i - starts[i].i);
		k = k * (ends[i].j - starts[i].j + 1) + (state[i].j - starts[i].j);
	}
	return k;
}

int heuristic(const coord_t* state, int n, const coord_t* ends)
{
	int max = 0;
	for (int i = 0; i < n; i++) {
		coord_t u = state[i];
		int dist = dmap[u.i][u.j];
		assert(dist >= 0);
		if (dist > max) max = dist;
	}
	return max;
}

int bfs(const coord_t* starts, int nstarts, const coord_t* ends)
{
	const int n = nstarts;
	const key_t skey = key(starts, n, starts, ends);
	const key_t ekey = key(ends, n, starts, ends);
	
	qclear();
	tclear();
	qinsert(skey, starts, n, heuristic(starts, n, ends));
	tassign(skey, 0);

	while (qsize() > 0) {
		coord_t u[RMAX];
		key_t ukey = qremovemin(u, n);
		int udist = tlookup(ukey);
		for (int d = 0; d < 4; d++) {
			coord_t v[RMAX];
			for (int i = 0; i < n; i++) {
				coord_t uc = u[i];
				coord_t vc = COORD(uc.i + di[d], uc.j + dj[d]);
				char c = G(vc.i, vc.j);
				v[i] = c == '#' ? uc : vc;
			}
			key_t vkey = key(v, n, starts, ends);
			int vdist = tlookup(vkey);
			if (udist + 1 < vdist) {
				vdist = udist + 1;
				if (vkey == ekey) return vdist;
				qinsert(vkey, v, n, vdist + heuristic(v, n, ends));
				tassign(vkey, vdist);
			}
		}
	}
	abort();
}

void solve(long long* prods)
{
	coord_t starts[RMAX], ends[RMAX];
	int nstarts = 0, nends = 0;

	for (int j = 0; j < w; j++) {
		for (int i = 0; i < h; i++) {
			if (G(i, j) == '@') {
				starts[nstarts++] = COORD(i, j);
			}
			if (G(i, j) == 'S') {
				ends[nends++] = COORD(i, j);
			}
		}
	}

	int sum = 0;
	memset(dmap, -1, sizeof(dmap));
	for (int i = 0; i < nstarts; i++) {
		dfs(ends[i]);
		sum += dmap[starts[i].i][starts[i].j];
	}

	prods[0] *= sum;
	prods[1] *= bfs(starts, nstarts, ends);
}

int main()
{
	FILE* input = fopen("day10.txt", "r");
	long long prods[2] = { 1, 1 };

	for (char line[100]; fgets(line, sizeof(line), input); ) {
		int len = (int)strcspn(line, "\n");
		if (len == 0) {
			solve(prods);
			w = h = 0;
		}
		else {
			w = len;
			memcpy(&G(h, 0), line, w);
			h++;
		}
	}
	solve(prods);

	printf("%lld %lld\n", prods[0], prods[1]);
}
