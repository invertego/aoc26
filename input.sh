#!/bin/sh
curl -o day$1.txt https://adventofcode.com/2026/day/$1/input -H "cookie: session=$AOC_COOKIE"
