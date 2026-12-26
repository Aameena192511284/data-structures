F="-std=c99 -O2 -Wall -Wextra"; mkdir -p out
for i in array list; do
  gcc $F driver.c queue_$i.c -o drv_$i
  ./drv_$i ops.txt > out/$i.txt
  ./drv_$i edge.txt > out/edge_$i.txt
  ./drv_$i axioms > out/axioms_$i.txt
  ./drv_$i time > out/time_$i.txt
  for c in 1 2; do gcc $F -DN=$c driver.c queue_$i.c -o d && ./d small.txt > out/cap${c}_$i.txt; done
  gcc $F -DN=1000 driver.c queue_$i.c -o d && ./d bytes > out/bytes_$i.txt
done
rm -f d
for f in edge cap1 cap2; do diff out/${f}_array.txt out/${f}_list.txt >/dev/null && echo "$f identical"; done > out/same.txt
diff out/array.txt out/list.txt >/dev/null && echo "script identical" >> out/same.txt
