mkdir -p out; F="-std=c99 -Wall -Wextra"
gcc $F -O2 rec.c -o rec || exit 1
gcc $F -O0 rec.c -o rec0 || exit 1
for m in demo tests hanoitab fib; do ./rec $m > out/$m.txt; done
./rec hanoi 4 > out/hanoi4.txt
ulimit -s 8192
{ echo "| n | sum_rec -O0 | sum_tail -O0 | sum_tail -O2 |"; echo "|---|---|---|---|"
for n in 10000 100000 500000 1000000; do
  r() { "$@" >/dev/null 2>&1 && echo OK || echo "crash (segfault)"; }
  echo "| $n | $(r ./rec0 sum $n) | $(r ./rec0 tail $n) | $(r ./rec tail $n) |"
done; } > out/depth.txt 2>/dev/null
