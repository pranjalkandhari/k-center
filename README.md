# Algorithm Engineering for k-Center on Sparse Dynamic Graphs

Master's thesis by Pranjal Kandhari, Algorithmics group, Department of Computer and Information Science, University of Konstanz (February 2026).

Advisor: Prof. Dr. Sabine Storandt · Reviewer: Prof. Dr. Michael Grossniklaus

**[Read the thesis (PDF)](writing_thesis/main.pdf)**

## Overview

Given a weighted graph and an integer $k$, the $k$-center problem asks for $k$ nodes (centers) that minimize the largest shortest-path distance from any node to its nearest center. It has applications in facility location, clustering and network design. Approximating it within a factor of $2 - \varepsilon$ is NP-hard.

This thesis studies the problem on sparse graphs that change over time through **node updates**: nodes are inserted or deleted together with their incident edges. Earlier work on dynamic graphs considers edge updates on a fixed set of nodes. The repository contains C++ implementations of static, incremental, decremental and fully dynamic algorithms, and an experimental comparison on OpenStreetMap road networks with an average degree of about 2.15.

## Example center placements

Blue dots are nodes, green lines are edges and red dots are the selected centers. These screenshots come from the preceding master's project and show the static MDRI algorithm, one of the baselines in this thesis.

**Road network 1** ($k = 20$, 500 nodes, 540 edges)

![Road network 1 with 20 centers](screenshots/SS1.png)

**Road network 2** ($k = 10$, 1,000 nodes, 1,084 edges)

![Road network 2 with 10 centers](screenshots/SS2.png)

**Road network 3** ($k = 100$, 2,000 nodes, 2,190 edges)

![Road network 3 with 100 centers](screenshots/SS3.png)

## Algorithms

The name in the last column is the one to use in `ALGORITHM_LIST` (see [Running the experiments](#running-the-experiments)).

| Algorithm | Setting | Idea | Name in code |
|---|---|---|---|
| MDRI | Static | Binary search over $r$ for a maximal distance-$r$ independent set with at most $k$ nodes | `mdri` |
| α-Approximate Gonzalez | Static | Repeatedly picks a node that is approximately farthest from the current centers | `alpha_approximate_gonzalez_algorithm` |
| Dynamic MDRI | Incremental | Maintains independent sets for a range of radii, using one Dijkstra run per insertion | `dynamic_mdri` |
| Decremental | Decremental | Repairs only the affected cluster for each radius | `decremental_2_approx` |
| Decremental Heuristic | Decremental | Removes the deleted node from each set without repairing it | `decremental_algorithm` |
| Fully Dynamic | Both | Algorithm of Cruciani et al., with Dijkstra for shortest paths | `fully_dynamic` |
| Fully Dynamic BFS | Both | The same algorithm with BFS, which ignores edge weights | `fully_dynamic_bfs` |
| Fully Dynamic Heuristic | Both | Reruns α-Approximate Gonzalez only when the maximum distance changes | `dynamic_alpha_gon` |

The incremental and decremental algorithms are heuristics. The classic Gonzalez algorithm is also implemented, but it is not part of the dynamic comparison.

## Results

Averages from Table 1 of the thesis. Distances are in meters, times are per update, and lower is better for both.

| Algorithm | Incremental: max distance | Incremental: time (ms) | Decremental: max distance | Decremental: time (ms) |
|---|---:|---:|---:|---:|
| MDRI (static) | **1265.28** | 38.10 | **1272.34** | 37.83 |
| α-Approximate Gonzalez (static) | 1516.90 | 4.62 | 1516.53 | 4.63 |
| Dynamic MDRI | 1384.95 | **1.06** | – | – |
| Decremental | – | – | 1947.47 | 59.85 |
| Decremental Heuristic | – | – | 1770.04 | **0.51** |
| Fully Dynamic | 1560.47 | 129.55 | 1560.26 | 130.15 |
| Fully Dynamic BFS | 1852.10 | 96.58 | 1851.38 | 97.28 |
| Fully Dynamic Heuristic | 1543.89 | 1.84 | 1557.26 | 3.04 |

- **Insertions only:** Dynamic MDRI is the best choice for most uses. It is about 36 times faster than rerunning MDRI, and its maximum distance is about 9% larger.
- **Deletions only:** Decremental Heuristic is the fastest. If a guarantee is needed, rerunning static α-Approximate Gonzalez is the fastest option.
- **Insertions and deletions:** Fully Dynamic Heuristic is the fastest fully dynamic algorithm. If a guarantee is needed, static α-Approximate Gonzalez is again the fastest option.

![Update time against maximum graph size, incremental setting](data_analysis/plots/max_size_all_files/time_ms_vs_max_size_incremental_setting.png)

![Update time against maximum graph size, decremental setting](data_analysis/plots/max_size_all_files/time_ms_vs_max_size_decremental_setting.png)

More plots are in [`data_analysis/plots`](data_analysis/plots), and Chapters 6 and 7 of the thesis discuss them in detail.

## Running the experiments

You need a C++17 compiler that provides `<bits/stdc++.h>`, such as GCC.

1. Put one or more road network `.txt` files in `data/road_networks/`. They are not included in this repository; the [format description](data/road_networks/README.md) explains the layout.
2. Choose the algorithms and values of $k$ by editing `ALGORITHM_LIST` and `K_VALUE_LIST` at the top of `run_dynamic_k_centers.cpp`. By default only `dynamic_alpha_gon` is enabled.
3. Build and run from the repository root:

```bash
mkdir -p data/road_networks/sequenceable_graphs
g++ -O2 -std=c++17 run_dynamic_k_centers.cpp -o run_dynamic_k_centers
./run_dynamic_k_centers
```

For each graph, the program reorders the nodes so that the graph stays connected, then inserts or deletes them one at a time. After each update it appends the running time, maximum and average distance, and chosen centers to `output.csv`. Instances already in that file are skipped, so delete it to start again.

## Repository structure

| Path | Contents |
|---|---|
| `run_dynamic_k_centers.cpp` | Main experiment runner |
| `algorithms_for_static_graphs/` | MDRI, Gonzalez and α-Approximate Gonzalez |
| `algorithms_for_dynamic_graphs/` | Incremental, decremental and fully dynamic algorithms |
| `utils/` | Graph input, preprocessing, node updates, metrics and CSV output |
| `data/road_networks/` | Input format description; place input graphs here |
| `data_analysis/` | Python scripts for the plots and summary table, and the generated plots |
| `visualization_app/` | Flask and Leaflet app for viewing centers on a map |
| `video_generator/` | Tools for rendering a sequence of updates as a video |
| `writing_thesis/` | LaTeX source and PDF of the thesis |

## Main references

- A. Abboud, V. Cohen-Addad, E. Lee, P. Manurangsi. *On the Fine-Grained Complexity of Approximating k-Center in Sparse Graphs.* SOSA 2023.
- E. Cruciani, S. Forster, G. Goranci, Y. Nazari, A. Skarlatos. *Dynamic Algorithms for k-Center on Graphs.* SODA 2024.
- T. F. Gonzalez. *Clustering to Minimize the Maximum Intercluster Distance.* Theoretical Computer Science, 1985.
