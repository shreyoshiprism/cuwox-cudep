#include <time.h>
#include <cuda.h>
#include <cuda_runtime.h>
#include <stdio.h>

struct timespec tstart_load;

__attribute__((constructor)) void init_timer() {
    clock_gettime(CLOCK_MONOTONIC, &tstart_load);
    printf("[cuDEP]: Loadtime evaluation timer initialized\n");
}

void evaluation_load_time_finish(void *userData) {
    struct timespec tend_load;
    clock_gettime(CLOCK_MONOTONIC, &tend_load);
    printf("[cuDEP]: Loadtime evaluation time: %f milliseconds\n",
           ((double)tend_load.tv_sec * 1000 + 1.0e-6*tend_load.tv_nsec) -
           ((double)tstart_load.tv_sec * 1000 + 1.0e-6*tstart_load.tv_nsec));
}

cudaError_t handle_cudaLaunchKernel(const void* func, dim3 gridDim, dim3 blockDim, void** args, size_t sharedMem, cudaStream_t stream) {
    evaluation_load_time_finish(NULL);
    exit(0);
}

cudaError_t cudaLaunchKernel ( const void* func, dim3 gridDim, dim3 blockDim, void** args, size_t sharedMem, cudaStream_t stream ) {
    return handle_cudaLaunchKernel(func, gridDim, blockDim, args, sharedMem, stream);
}

#if CUDART_VERSION >= 13000
/* CUDA 13: <<<>>> launches go through __cudaLaunchKernel(_ptsz) instead. */
extern "C" cudaError_t __cudaLaunchKernel(cudaKernel_t k, dim3 g, dim3 b, void **a, size_t s, cudaStream_t st) {
    evaluation_load_time_finish(NULL);
    exit(0);
}
extern "C" cudaError_t __cudaLaunchKernel_ptsz(cudaKernel_t k, dim3 g, dim3 b, void **a, size_t s, cudaStream_t st) {
    evaluation_load_time_finish(NULL);
    exit(0);
}
#endif

/* Driver-API programs */
extern "C" CUresult cuLaunchKernel(CUfunction f, unsigned int gx, unsigned int gy, unsigned int gz, unsigned int bx, unsigned int by, unsigned int bz, unsigned int sm, CUstream st, void **p, void **e) {
    evaluation_load_time_finish(NULL);
    exit(0);
}
