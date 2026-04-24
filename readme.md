# The Shifted Lonely Runner Conjecture is False
![Animation of the certificate for (1,2,3,4,5)](output/12345.gif)

This is the companion repository to the article 'Coloopless Zonotopes and Counterexamples to the Shifted Lonely Runner Conjecture' by Mónica Blanco, Francisco Santos and Francisco Criado, preprint arXiv:2603.24784, March 2026.


The Shifted Lonely Runner Conjecture (sLRC) states that for any starting positions of $n$ runners moving on a circular track of length $1$ at distinct constant speeds, there is always a time at which no runner lies in the interval $(-1/(n+1),1/(n+1))$. The animation above shows the smallest known counterexample.

All source code here was written by Francisco Criado with assistance from Claude Code and Codex.

# How to compile and run

```bash
g++ -std=c++20 -O2 -march=native -DNDEBUG -Icpp cpp/zono.cpp -o zono
```

Two optional compile flags exist:
- ``-DDEBUG_CHECKS`` does additional assertions for debugging purposes
- ``-DSTATS`` displays some performance stats, like runtime and recursion depth. Useful for processing large velocity vectors.
- ``-DFAST_RAT`` disables the checked ``__int128`` overflow guards in rational arithmetic for benchmarking. This is faster but unsafe if the arithmetic bounds are wrong.
- ``-DINT64_RAT`` switches the integer backend from ``__int128`` to ``int64_t``. This is smaller and may be faster, but it reduces the safe numeric range considerably.

Run the program as:

```bash
./zono <input_file> <output_file>
```

- The velocities are read from ``<input_file>``. Each line in the input is an integer space separated velocity vector.
- The results are appended to ``<output_file>``.
- Each output record currently has three lines:
  - the velocity vector
  - the corresponding starting positions, written as rational numbers in $[0,1)$
  - the loneliness gap ``l`` as a rational number

For instance:

```text
1 2 3 4 5
0/1 767/3760 1079/11280 323/3760 429/3760
15/94
```

This format is what most post-processing scripts expect. For convenience, $0$ is always written as $0/1$.

# Scripts

Several auxiliary scripts can be found in ``scripts``.

``verify_solution.py`` and ``display_solution.py`` read from standard input the three-line records printed by ``zono.cpp``: velocities, positions, and the loneliness gap. The first script checks whether the given data is an sLRC counterexample. The second displays the intervals of time during which the stationary runner is not lonely. Both are intended as independent checks that the reported outputs are indeed counterexamples.

``get_velocities.py`` and ``get_first_vectors.py`` print lists of velocity vectors satisfying some basic assumptions. The first script prints vectors with $n$ entries. The entries are coprime to each other and sum at most $maxs$. The second script prints vectors of the form $(1,2,\dots, n)$.

``bounds.py`` shows the starting region $X$ hinted at in the paper, together with the relevant Hermite normal forms. This region is guaranteed to be a fundamental domain, hence a minimal starting region. I did not try to prove that it is a fundamental domain up to symmetries.

``sort_output.py`` rewrites an output file in place, sorting the three-line records by decreasing ``l`` value.

``animate_solution.py`` generates an MP4 animation when given the three-line certificate via stdin.

``make_graph.py`` reads an output file and plots ``sum(v)`` on the x-axis against the loneliness gap ``l`` on the y-axis as violin plots. The optional flag ``--outlier-k`` marks the top and bottom ``k`` values for each sum as dots.

``make_consecutive_graph.py`` is a separate scatter plot for consecutive speed vectors. It plots ``len(v)`` against ``l``, keeps the reciprocal guide lines ``1/k``, and overlays the curves ``1/x``, ``1/(x+1)``, ``1/(x+2)``, and ``1/(x+3)``.

# How to reproduce the experiments

The experimental results in ``output`` are named according to how they were generated. In particular, the filenames encode the value of ``n`` and the maximum allowed sum of the components.

For instance, ``n6_s90.out`` contains all velocity vectors for $n=6$ with sum of components at most $90$, sorted by increasing loneliness gap.
