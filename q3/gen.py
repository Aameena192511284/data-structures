import random
random.seed(11)
with open('edits.txt','w') as f:
    for i in range(1,10001):
        f.write(f"{random.randint(100,999)}\n")
        if random.random()<0.05: f.write(f"U {random.randint(1,12)}\n")
