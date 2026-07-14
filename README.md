# Super Aligner 🚀

A blazing-fast, OOM-free 3D molecular aligner and High-Throughput Virtual Screening (HTVS) engine written in modern C++. Designed for structural drug discovery, `Super Aligner` can process ultra-giant chemical libraries (like ZINC or BindingDB) in seconds without loading everything into RAM, natively generating structural alignments, calculating shape/electrostatic overlaps, and producing SMILES strings without relying on heavy external dependencies (like RDKit).

## ✨ Key Features
- **OOM-Free Streaming Architecture:** Reads SD files in batches. Analyzes libraries of any size (50k to billions of molecules) maintaining a memory footprint of just ~50 MB.
- **Hyper-Fast Parallelization:** Highly optimized with OpenMP to use 100% of available CPU cores.
- **Native Graph-Based SMILES Generator:** Built-in Depth-First Search (DFS) algorithm that outputs Kekulé-formatted SMILES on the fly for the best hits, avoiding the need for external cheminformatics toolkits.
- **Top N Filtering (Min-Heap):** Extracts only the top `N` best-scoring molecules from massive libraries, exporting aligned 3D conformations directly into a folder.
- **Advanced Scoring:** Normalizes Shape Overlap, ESP Tanimoto, PC Score, and RMSD to a `[0.0, 1.0]` range, returning a unified `Combined_Score` ready for Machine Learning pipelines.
- **On-the-fly Flexibility:** Support for flexible bond rotations during alignment (`--flex-bonds`).

## ⚙️ Prerequisites
- **C++ Compiler:** GCC or Clang with C++17 support.
- **CMake:** Version 3.10 or higher.
- **Eigen3:** Linear algebra library for 3D transformations.
- **OpenMP:** Required for multi-threading acceleration.

## 🛠️ Build Instructions
```bash
# Clone the repository
git clone https://github.com/yourusername/super_aligner.git
cd super_aligner

# Create build directory
mkdir build && cd build

# Configure and compile with max optimizations
cmake ..
make -j$(nproc)

./build/super_aligner \
    --ref target.mol2 \
    --query massive_library.sdf \
    --max 300 \
    --dir best_poses_output \
    --out_scores final_results.csv \
    --flex-bonds true
```
Flag	Description	Default
--ref	Path to the reference molecule (supports .mol2 or .sdf)	Required
--query	Path to the screening library to be tested (.sdf)	Required
--max	Keeps only the Top N scoring molecules. Set to 0 for raw streaming mode.	0
--dir	Directory where the .sdf files of the Top N aligned hits will be saved.	.
--out_scores	Path to the output .csv containing the final metrics and SMILES.	scores.csv
--flex-bonds	Enable conformer generation through rotatable bonds (true/false).	false



