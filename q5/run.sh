mkdir -p out; gcc -std=c99 -O2 -Wall -Wextra cinema.c -o cinema || exit 1
for m in basic address shifts order sparse; do ./cinema $m > out/$m.txt; done
