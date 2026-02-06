import numpy as np
from math import lcm, inf

v= [2, 3, 4, 7, 8, 9, 10, 11, 12, 13, 16, 17]
v= [16, 8, 4, 2, 3, 7, 9, 10, 11, 12, 13, 17]
#v= [1,3,4,6]
#v= [1,2,3]

def get_bounds(v):
  n= len(v)
  d=lcm(*v)*(n+1)
  # 1. constructs the diagonal matrix where m[i][i]=d//v[i]
  # 2. projects the first row via (1..1) so that its first entry is 0, ie:
  #    m[0][i]:= -m[0][0] forall i=1..n-1
  #    m[0][0]:= 0
  # 3. Removes the first column
  # 4. Computes the hermite normal form
  # 5. Returns the diagonal elements as a vector of integers
  from sympy import Matrix
  from sympy.matrices.normalforms import hermite_normal_form
  import numpy as np

  n = len(v)

  diag_entries = [d // vi for vi in v]
  m = Matrix.diag(*diag_entries)

  first_val = diag_entries[0]
  for j in range(1, m.cols):
    m[0, j] = -first_val
  m[0, 0] = 0

  m = m[:, 1:]

  h= np.flip (hermite_normal_form (Matrix (np.flip (m)).T).T)

  return [d//int(h[i, i]) for i in range(n-1)]
