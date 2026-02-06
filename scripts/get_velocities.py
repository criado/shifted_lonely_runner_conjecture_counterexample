# A script that generates inputs for the cpp

from itertools import combinations
from math import gcd
from sys import argv

_, n, maxs = argv
n= int(n)
maxs= int(maxs)
#n,maxs= 4,10

# it is guaranteed that prev is compatible with n and s
def print_vectors_with_sum(n,s,prev):
  if n==1:
    if gcd(*(prev+[s]))==1:
      print(*(prev+[s]))
    return
  
  lowbound= prev[-1]+1 if len(prev)!=0 else 1
  
  for i in range(lowbound, s+1):
    if (i+i+(n-1))*n//2 >s: 
      break
    print_vectors_with_sum(n-1, s-i, prev+[i])

for s in range(n*(n+1)//2, maxs+1):
  print_vectors_with_sum(n,s,[])
