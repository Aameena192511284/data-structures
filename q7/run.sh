mkdir -p out; gcc -std=c99 -O2 -Wall -Wextra perf.c -o perf || exit 1
for m in frags counts sortt ratio compare space; do ./perf $m > out/$m.txt; done
python3 plot.py
