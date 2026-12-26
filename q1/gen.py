import random
random.seed(7)
names={101:"Arun",102:"Bala",103:"Charu",104:"Divya",105:"Farhan"}
rate={'B':30,'L':60,'D':50}
def line(i,nm):
    m=random.choice('BLD'); return f"{i} {nm} {m} {random.randint(1,3)} {rate[m]}.00\n"
L=[line(i,names[i]) for i in [101,102,103,104,105]*2+[101,103]]
L.insert(4,"106 Gita L 2\n"); L.insert(9,"107 Hari X 1 40.00\n")
open('mess.txt','w').writelines(L)
for n in (10,1000,10000,100000):
    with open(f'gen{n}.txt','w') as f:
        for _ in range(n):
            i=random.randint(1,500); f.write(line(i,f"S{i}"))
open('t_empty.txt','w').close()
open('t_missing.txt','w').write("101 Arun L 2\n")
open('t_qty0.txt','w').write("101 Arun L 0 60.00\n")
open('t_neg.txt','w').write("101 Arun L 1 -60.00\n")
open('t_long.txt','w').write("101 "+"A"*40+" L 1 60.00\n")
