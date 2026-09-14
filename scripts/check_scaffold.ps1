$ErrorActionPreference = "Stop"

$required = @(
    "AGENTS.md",
    "README.md",
    "docs/learning-roadmap.md",
    "docs/toolchain.md",
    "docs/profiling.md",
    "docs/math-background.md",
    "docs/capability-map.md",
    "docs/hackathon-playbook.md",
    "docs/references.md",
    "exercises/01_cuda_stencil/README.md",
    "exercises/01_cuda_stencil/CMakeLists.txt",
    "exercises/01_cuda_stencil/include/stencil.hpp",
    "exercises/01_cuda_stencil/src/main.cpp",
    "exercises/01_cuda_stencil/src/stencil_cpu.cpp",
    "exercises/01_cuda_stencil/src/stencil_cuda.cu",
    "exercises/02_poisson_sparse/README.md",
    "exercises/02_poisson_sparse/CMakeLists.txt",
    "exercises/02_poisson_sparse/include/poisson.hpp",
    "exercises/02_poisson_sparse/src/main.cpp",
    "exercises/02_poisson_sparse/src/build_laplacian.cpp",
    "exercises/02_poisson_sparse/src/poisson_solver.cu",
    "exercises/03_multigpu_benchmark/README.md",
    "exercises/03_multigpu_benchmark/CMakeLists.txt",
    "exercises/03_multigpu_benchmark/include/multigpu.hpp",
    "exercises/03_multigpu_benchmark/src/main.cpp",
    "exercises/03_multigpu_benchmark/src/single_gpu_baseline.cu",
    "exercises/03_multigpu_benchmark/src/multigpu_halo.cu",
    "exercises/04_openmp_cpu_baseline/README.md",
    "exercises/04_openmp_cpu_baseline/CMakeLists.txt",
    "exercises/04_openmp_cpu_baseline/src/reduction.cpp",
    "exercises/05_cuda_reduction/README.md",
    "exercises/05_cuda_reduction/CMakeLists.txt",
    "exercises/05_cuda_reduction/src/reduction_cuda.cu",
    "exercises/06_dense_linear_algebra/README.md",
    "exercises/06_dense_linear_algebra/CMakeLists.txt",
    "exercises/06_dense_linear_algebra/src/dense_cuda.cu",
    "exercises/07_cufft_spectral/README.md",
    "exercises/07_cufft_spectral/CMakeLists.txt",
    "exercises/07_cufft_spectral/src/spectral_cuda.cu",
    "exercises/08_cuda_stream_pipeline/README.md",
    "exercises/08_cuda_stream_pipeline/CMakeLists.txt",
    "exercises/08_cuda_stream_pipeline/src/pipeline.cu",
    "exercises/09_mpi_distributed_stencil/README.md",
    "exercises/09_mpi_distributed_stencil/CMakeLists.txt",
    "exercises/09_mpi_distributed_stencil/src/distributed_stencil.cpp",
    "exercises/10_production_miniapp/README.md",
    "exercises/10_production_miniapp/architecture.md",
    "exercises/10_production_miniapp/notes.md",
    "scripts/check_scaffold.sh"
)

$missing = @()
foreach ($path in $required) {
    if (-not (Test-Path $path)) {
        $missing += $path
    }
}

if ($missing.Count -gt 0) {
    Write-Host "缺少以下鷹架檔案："
    $missing | ForEach-Object { Write-Host " - $_" }
    exit 1
}

Write-Host "鷹架檢查通過。"
Write-Host "下一步：閱讀 docs/learning-roadmap.md，再開始 exercises/01_cuda_stencil。"
