# Graph Analysis Suite (C++)

A comprehensive low-level tool for graph analysis and processing, developed for the Algorithms and Data Structures course at Gdansk University of Technology. This project focuses on efficient graph traversal, structural property analysis, and heuristic vertex coloring algorithms.

## 📊 Features & Implemented Parameters
The engine processes input graphs and determines the following structural parameters:
1. **Degree Sequence:** Calculated and sorted using a custom Mergesort implementation.
2. **Number of Connected Components:** Determined using **BFS (Breadth-First Search)**.
3. **Bipartiteness Testing:** Graph property verification using BFS-based two-coloring.
4. **Vertex Coloring (Heuristics):**
   - **Greedy Algorithm:** Standard vertex-order coloring.
   - **LF (Largest First) Method:** High-degree vertices colored first to minimize chromatic number.
5. **Graph Complement:** Calculation of the number of edges in the graph's complement.

*Note: Optional parameters from the original task (eccentricity, planarity, SLF coloring, and C4 subgraphs) are handled with a placeholder as per the specification.*

## 🛠️ Technical Implementation
- **Custom Data Structures:** Implemented a manual **Linked List-based Queue** for graph traversals and a **Mergesort** algorithm to avoid overhead from the STL library.
- **Memory Management:** Efficient use of dynamic memory (2D arrays for adjacency lists) with strict manual allocation and deallocation (`new` and `delete[]`).
- **Algorithm Complexity:** Focus on optimal time complexity for graph traversal and sorting in a resource-constrained environment.

## ⚙️ Compilation & Usage
Designed for Linux/Unix environments using the GCC compiler.

### Building
```bash
g++ main.cpp -o graph_tool