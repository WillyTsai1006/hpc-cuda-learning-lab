#!/usr/bin/env bash
set -euo pipefail

repo_root="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"

required=(
  "README.md"
  "docs/learning-roadmap.md"
  "docs/capability-map.md"
  "docs/hackathon-playbook.md"
  "docs/references.md"
  "exercises/01_cuda_stencil/README.md"
  "exercises/02_poisson_sparse/README.md"
  "exercises/03_multigpu_benchmark/README.md"
  "exercises/04_openmp_cpu_baseline/README.md"
  "exercises/05_cuda_reduction/README.md"
  "exercises/06_dense_linear_algebra/README.md"
  "exercises/07_cufft_spectral/README.md"
  "exercises/08_cuda_stream_pipeline/README.md"
  "exercises/09_mpi_distributed_stencil/README.md"
  "exercises/10_production_miniapp/README.md"
  "exercises/04_openmp_cpu_baseline/CMakeLists.txt"
  "exercises/04_openmp_cpu_baseline/src/reduction.cpp"
  "exercises/05_cuda_reduction/CMakeLists.txt"
  "exercises/05_cuda_reduction/src/reduction_cuda.cu"
  "exercises/06_dense_linear_algebra/CMakeLists.txt"
  "exercises/06_dense_linear_algebra/src/dense_cuda.cu"
  "exercises/07_cufft_spectral/CMakeLists.txt"
  "exercises/07_cufft_spectral/src/spectral_cuda.cu"
  "exercises/08_cuda_stream_pipeline/CMakeLists.txt"
  "exercises/08_cuda_stream_pipeline/src/pipeline.cu"
  "exercises/09_mpi_distributed_stencil/CMakeLists.txt"
  "exercises/09_mpi_distributed_stencil/src/distributed_stencil.cpp"
  "exercises/10_production_miniapp/architecture.md"
  "exercises/10_production_miniapp/notes.md"
)

missing=0
for path in "${required[@]}"; do
  if [[ ! -f "$repo_root/$path" ]]; then
    printf '缺少鷹架檔案：%s\n' "$path"
    missing=1
  fi
done

if [[ "$missing" -ne 0 ]]; then
  exit 1
fi

printf '鷹架檢查通過。\n'
printf '下一步：閱讀 docs/learning-roadmap.md。\n'
