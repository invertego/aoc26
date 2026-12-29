CFLAGS := -std=c23 -Wall -Wno-char-subscripts
#CFLAGS += -fsanitize=address
#CFLAGS += -fsanitize=undefined
LDLIBS :=

ifeq ($(d),1)
CFLAGS += -Og -g
ifeq ($(OS),Windows_NT)
CFLAGS += -gcodeview -Wl,-pdb=
endif
else
CFLAGS += -O3
endif

ifeq ($(OS),Windows_NT)
CFLAGS += -D_CRT_SECURE_NO_WARNINGS -Dstrtok_r=strtok_s
else
CFLAGS += -D_POSIX_C_SOURCE=200809L
LDLIBS += -lm
endif

all: day1 day2 day3 day4 day5 day6 day7 day8 day9 day10 day11 day12
day1: day1.c
day2: day2.c
day3: day3.c
day4: day4.c
day5: day5.c
day6: day6.c
day7: day7.c
day8: day8.c
day9: day9.c
day10: day10.c
day11: day11.c
day12: day12.c

clean:
	rm -f *.exp *.ilk *.lib *.pdb day1 day2 day3 day4 day5 day6 day7 day8 day9 day10 day11 day12
