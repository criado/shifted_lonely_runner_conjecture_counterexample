# What is this

This is the companion repository to the article 'Wide Zonotopes and the Lonely Runner Conjecture' by Mónica Blanco, Franciso Santos and Francisco Criado.

The code here is all written by Francisco Criado unless noted to be AI-generated.

# How to compile and run

```bash
g++ -std=c++20 -O2 -march=native -DNDEBUG -Icpp cpp/zono.cpp -o zono
```

```bash
zono <file> [--allow_boundary|--allow-boundary] <a> <b> [--l=lnum/lden]
```

- The velocities are read from ``<file>``. Each line in the input is an integer space separated velocity vector
- ``solutions_found.txt`` is the output file. If it does not exist, the program creates it. Otherwise it will append to the file. The output format is two lines per output: the first one is the space separated integer velocity vector. The second one is the space separated starting positions, as rationals in the format 'num/denum'.
- allow-boundary is set if the loneliness certificates are open sets. This is, we are in the strong SLRC setting.
- a,b are for parallelization. This will run the lines in the file that are equal to $a$ modulo $b$. This allows for super simple parallelism. If you don't know, just set $a=0,b=1$.
- l is the loneliness gap, by default $1/(n+1)$. In the paper this is denoted by $\gamma$.

# Scripts

Several auxiliary scripts can be found in ``scripts``.

``verify_solution.py`` and ``display_solution.py`` receive from standard input the velocities and positions the way they are printed by ``zono.cpp``. They receive the loneliness gap as an argument in the third line. The first script just checks if the given data is a sLRC counterexample. The second one displays the intervals of time at which the stationary runner is not lonely.

``get_velocities.py`` and ``get_first_vectors.py`` print lists of velocity vectors satisfying some basic assumptions. The first script prints vectors with $n$ entries. The entries are coprime to each other and sum at most $maxs$. The second script prints vectors of the form $(1,2,\dots, n)$.

``bounds.py`` shows the starting region $X$ that we hint at in the paper. This is guaranteed to be a fundamental domain, hence a minimal such starting region. It is interesting but I didn't want to prove that it is indeed a feasible domain, as I'm not an algebra person.

# How to reproduce the experiments 
The experimental results in ``outputs`` have name describing how they were generated. They describe the values for ``get_velocities.py`` (number of entries and maximum sum), as well as the values of the loneliness gap (here described as $l$) and the boundary flag if necessary.

# Declaration of AI use
The main application has AI-generated code, particularly in input/output and safe rational arithmetic. Most of the human generated code is in ``zono.cpp``, ``bounds.hpp``, ``center.hpp``, and ``greed.hpp``.

The scripts are all written by me except for ``display_solution.py``, which is mostly AI.