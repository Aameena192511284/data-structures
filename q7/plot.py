import matplotlib; matplotlib.use('Agg')
import matplotlib.pyplot as plt
r=[[float(x) for x in l.strip('|\n ').split('|')] for l in open('out/sortt.txt').read().split('\n')[2:] if l]
n,i,s=zip(*r)
plt.figure(figsize=(7,4)); plt.plot(n,i,'o-',label='insertion sort'); plt.plot(n,s,'s-',label='selection sort')
plt.xlabel('n'); plt.ylabel('mean time (ms)'); plt.title('Sorting time on random input'); plt.legend(); plt.grid(True)
plt.tight_layout(); plt.savefig('out/plot.png',dpi=150)
