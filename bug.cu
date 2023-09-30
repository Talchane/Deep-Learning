
#include <stdio.h>

__device__ float sigmoid(float x)
{
    return 1.0f / (1.0f + expf(-x));
}

__global__ void sigmoid()
{
    float x = 1.f/0.f;

   	printf("Sigmo = %f\n", sigmoid(x));
}

int main(int argc, char const *argv[])
{
	
	float* a = (float *)malloc(sizeof(float));
	*a = 10000000000000000000000000.f;

	float* a_d;

	cudaMalloc(&a_d, sizeof(float));
	cudaMemcpy(a_d, a, sizeof(float), cudaMemcpyHostToDevice);

	sigmoid<<<1, 1>>>();

	return 0;
}