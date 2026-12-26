F="-std=c99 -O2 -Wall -Wextra"
gcc $F mess.c -o mess && gcc $F reorder.c -o reorder || exit 1
python3 gen.py; mkdir -p out
./mess mess.txt > out/list.txt
./mess mess.txt demo | tail -4 > out/demo.txt
./mess x sizes > out/sizes.txt
(for n in 10 1000 10000; do ./mess gen$n.txt stats; done) > out/stats.txt
for t in empty missing qty0 neg long; do echo "--- $t ---"; ./mess t_$t.txt; done > out/tests.txt
(for n in 1000 10000 100000; do ./mess gen$n.txt time; done) > out/time.txt
./reorder > out/reorder.txt
