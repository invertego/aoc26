#include <stdbool.h>
#include <stdio.h>
#include <string.h>

typedef enum { Push, Mul, Div, Rep, Oct, Bksp } Op;

typedef struct {
	Op op;
	int a, b;
} Button;

Button buttons[10];
int nbuttons;

bool set[10000];
int open[10000];
int nopen;

int execute(int value, Button button)
{
	int old = value;
	int mul;
	switch (button.op) {
	case Push:
		value = value * 10 + button.a;
		break;
	case Mul:
		value *= button.a;
		break;
	case Div:
		value /= button.a;
		break;
	case Rep:
		if (value == 0 && button.a == 0) {
			value = button.b;
		} else {
			value = 0;
			mul = 1;
			while (old / mul) {
				int d = (old / mul) % 10;
				if (d == button.a) d = button.b;
				value += d * mul;
				mul *= 10;
			}
		}
		break;
	case Oct:
		value = 0;
		mul = 1;
		for (int shift = 0; old >> shift; shift += 3) {
			value += ((old >> shift) & 7) * mul;
			mul *= 10;
		}
		break;
	case Bksp:
		value /= 10;
		break;
	}
	return value < 10000 ? value : old;
}

int main()
{
	FILE* input = fopen("day5.txt", "r");
	int sum1 = 0, sum2 = 0;

	for (char label[5]; 1 == fscanf(input, "[%[^]]] ", label); ) {
		Button button;
		if (0 == strcmp(label, "bksp")) {
			button.op = Bksp;
		} else if (0 == strcmp(label, "oct")) {
			button.op = Oct;
		} else if (2 == sscanf(label, "%d->%d", &button.a, &button.b)) {
			button.op = Rep;
		} else if (1 == sscanf(label, "/%d", &button.a)) {
			button.op = Div;
		} else if (1 == sscanf(label, "*%d", &button.a)) {
			button.op = Mul;
		} else if (1 == sscanf(label, "%d", &button.a)) {
			button.op = Push;
		}
		buttons[nbuttons++] = button;
	}

	for (int i = 0; i < nbuttons; i++) {
		int ivalue = execute(0, buttons[i]);
		for (int j = 0; j < nbuttons; j++) {
			int jvalue = execute(ivalue, buttons[j]);
			for (int k = 0; k < nbuttons; k++) {
				int kvalue = execute(jvalue, buttons[k]);
				if (!set[kvalue]) {
					set[kvalue] = true;
					sum1 += kvalue;
				}
			}
		}
	}

	memset(set, false, sizeof(set));
	open[nopen++] = 0;
	while (nopen) {
		int value = open[--nopen];
		for (int i = 0; i < nbuttons; i++) {
			int jvalue = execute(value, buttons[i]);
			if (!set[jvalue]) {
				set[jvalue] = true;
				sum2 += jvalue;
				open[nopen++] = jvalue;
			}
		}
	}

	printf("%d %d\n", sum1, sum2);
}
