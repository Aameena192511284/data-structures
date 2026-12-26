F="-std=c99 -O2 -Wall -Wextra"; mkdir -p out; python3 gen.py
make -s -B && ./editor > out/replay.txt
gcc $F -c bad.c 2>&1 | head -8 > out/bad.txt
gcc $F -g -fsanitize=address main.c stack.c -o asan && { ./asan >/dev/null 2>out/asan_clean.txt; echo "exit status $?" >> out/asan_clean.txt; }
gcc $F -g -fsanitize=address -DNO_DESTROY main.c stack.c -o leak && { ./leak >/dev/null 2>out/asan_leak.txt; echo "exit status $?" >> out/asan_leak.txt; }
gcc $F growth.c -o growth && ./growth > out/growth.txt
gcc $F main.c stack_list.c -o editor_list && ./editor_list > out/replay_list.txt
diff out/replay.txt out/replay_list.txt && echo "diff: no differences" > out/diff.txt
rm -f *.o asan leak
