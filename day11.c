#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

typedef struct {
	long long lo, hi;
	long long count;
} range_t;

typedef struct {
	long long x, y;
	char arith, comp;
} instr_t;

int cmpll(const void* va, const void* vb)
{
	const long long* a = va, * b = vb;
	return (*a < *b) ? -1 : (*a == *b) ? 0 : 1;
}

void apply(range_t* range, char arith, long long x)
{
	if (arith == '+') {
		range->lo += x;
		range->hi += x;
	} else {
		long long tmp = range->lo;
		range->lo = x - range->hi;
		range->hi = x - tmp;
	}
}

bool eval(range_t* range, char comp, long long y)
{
	if (comp) {
		if (comp == '<') {
			if (!(range->hi < y)) range->hi = y - 1;
		}
		else {
			if (!(range->lo > y)) range->lo = y + 1;
		}
	}
	return range->lo <= range->hi;
}

long long solve1(instr_t* instrs, int ninstrs)
{
	long long acc = 2026;
	for (int i = 0; i < ninstrs; i++) {
		instr_t instr = instrs[i];
		if (instr.comp) {
			if (instr.comp == '<') {
				if (!(acc < instr.y)) continue;
			}
			else {
				if (!(acc > instr.y)) continue;
			}
		}
		if (instr.arith == '+') {
			acc += instr.x;
		}
		else {
			acc = instr.x - acc;
		}
	}
	return acc;
}

long long solve2(instr_t* instrs, int ninstrs)
{
	range_t ranges[200];
	int nranges = 0;
	range_t nextranges[200];
	int nnextranges = 0;
	long long bounds[400];
	int nbounds = 0;

	ranges[nranges++] = (range_t){ -(1LL << 48), 1LL << 48, 1 };

	for (int i = 0; i < ninstrs; i++) {
		instr_t instr = instrs[i];
		nnextranges = 0;
		for (int ri = 0; ri < nranges; ri++) {
			range_t nextrange = ranges[ri];
			if (eval(&nextrange, instr.comp, instr.y)) {
				apply(&nextrange, instr.arith, instr.x);
				nextranges[nnextranges++] = nextrange;
			}
			if (instr.comp) {
				char comp = instr.comp;
				long long y = instr.y;
				if (comp == '<') {
					comp = '>';
					y--;
				} else {
					comp = '<';
					y++;
				}
				nextrange = ranges[ri];
				if (eval(&nextrange, comp, y)) {
					nextranges[nnextranges++] = nextrange;
				}
			}
		}

		nbounds = 0;
		for (int ri = 0; ri < nnextranges; ri++) {
			range_t range = nextranges[ri];
			bounds[nbounds++] = range.lo;
			bounds[nbounds++] = range.hi + 1;
		}
		qsort(bounds, nbounds, sizeof(bounds[0]), cmpll);

		nranges = 0;
		for (int bi = 0; bi + 1 < nbounds; bi++) {
			if (bounds[bi] == bounds[bi + 1]) continue;
			range_t range = { bounds[bi], bounds[bi + 1] - 1, 0};
			for (int ri = 0; ri < nnextranges; ri++) {
				range_t rangenext = nextranges[ri];
				if (range.lo >= rangenext.lo && range.hi <= rangenext.hi) {
					range.count += rangenext.count;
				}
			}
			if (range.count > 0) {
				if (nranges > 0 &&
					ranges[nranges - 1].hi + 1 == range.lo &&
					ranges[nranges - 1].count == range.count) {

					ranges[nranges - 1].hi = range.hi;
				} else {
					ranges[nranges++] = range;
				}
			}
		}
	}

	long long count = 0;
	for (int ri = 0; ri < nranges; ri++) {
		range_t range = ranges[ri];
		if (range.lo <= 2026 && 2026 <= range.hi) count = range.count;
		//printf("%lld %lld %lld\n", range.lo, range.hi, range.count);
	}
	return count;
}

int main()
{
	FILE* input = fopen("day11.txt", "r");
	instr_t instrs[200];
	int ninstrs = 0;

	for (char line[100]; fgets(line, sizeof(line), input); ) {
		long long x = 0, y = 0;
		char arith = 0, comp = 0;
		int res = sscanf(line, "acc = acc %c %lld if acc %c %lld", &arith, &x, &comp, &y);
		if (!res) {
			res = sscanf(line, "acc = %lld %c acc if acc %c %lld", &x, &arith, &comp, &y);
		}
		if (res != 2 && res != 4) abort();
		instrs[ninstrs++] = (instr_t){ x, y, arith, comp };
	}

	printf("%lld\n", solve1(instrs, ninstrs));
	printf("%lld\n", solve2(instrs, ninstrs));
}
