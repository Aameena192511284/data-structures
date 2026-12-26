mkdir -p out; gcc -std=c99 -O2 -Wall -Wextra campus.c -o campus || exit 1
for m in limits wrap structures shifts time graph; do ./campus $m > out/$m.txt; done
