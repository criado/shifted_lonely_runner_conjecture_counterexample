# A script to convince oneself that something is a counterexample to the SLRC

from fractions import Fraction

v= list(map(int,input().split()))
pos= list(map(Fraction, input().split()))
n= len(v)
l= Fraction(input())
assert(l<=Fraction(1,n+1))

t=Fraction(0)

while t<=Fraction(1):

  runner= [i for i in range(n) if pos[i]<l or pos[i]>=1-l][0]
  print(f"t={t}: runner {v[runner]} covers")

  if pos[runner]<l:
    dt= (l-pos[runner])/v[runner]
  else:
    dt= (1-pos[runner]+l)/v[runner]
  
  t+=dt
  pos = [(pos[i]+v[i]*dt)%1 for i in range(n)]

print("this is a SLRC counterexample!")
