#ifndef OPERATIONS_HPP
#define OPERATIONS_HPP

// Function that performs matrix multiplication with CUBLAS using a reference to the handle
void matrix_mul(cublasHandle_t &handle, int m, int n, int k, float** d_A, float** d_B, float** d_C, int pa, int pb, int pc)
{
	float alpha = 1.0f;
	float beta = 0.0f;
	cublasOperation_t op = CUBLAS_OP_N;
	
	cublasSgemm(handle, op, op, m, n, k, &alpha, d_A[pa], m, d_B[pb], k, &beta, d_C[pc], m);
}


void matrix_add(cublasHandle_t &handle, int m, int n, float** d_A, float** d_B, float** d_C, int pa, int pb, int pc)
{
	float alpha = 1.0f;
	float beta = 1.0f;
	cublasOperation_t op = CUBLAS_OP_N;

	cublasSgeam(handle, op, op, m, n, &alpha, d_B[pb], m, &beta, d_A[pa], m, d_C[pc], m);
}
// C = A - B
void matrix_sub(cublasHandle_t &handle, int m, int n, float** d_A, float** d_B, float** d_C, int pa, int pb, int pc)
{
	float alpha = 1.0f;
	float beta = -1.0f;
	cublasOperation_t op = CUBLAS_OP_N;

	cublasSgeam(handle, op, op, m, n, &alpha, d_A[pa], m, &beta, d_B[pb], m, d_C[pc], m);
}


// Define the sigmoid function
__device__ float sigmoid(float x)
{
    return 1.0f / (1.0f + expf(-x));
}

// Apply the sigmoid function element-wise to a matrix
__global__ void sigmoid(float* A, int m, int n, float* S)
{
    // Get the row and column index of the current thread
    int row = blockIdx.y * blockDim.y + threadIdx.y;
    int col = blockIdx.x * blockDim.x + threadIdx.x;


    // Check if the thread is within the matrix bounds
    if (row < m && col < n)
    {
        // Compute the linear index of the matrix element
        int index = row * n + col;
        // Apply the sigmoid function to the matrix element

       	S[index] = sigmoid(A[index]);
    }
}

__global__ void hadamard_product(float* A, float* B, float* C, int nrows, int ncols)
{
    int i = blockIdx.x * blockDim.x + threadIdx.x;
    int j = blockIdx.y * blockDim.y + threadIdx.y;

    	//printf("coucou\n");
    if (i < nrows && j < ncols)
    {
        int index = i * ncols + j;
        C[index] = A[index] * B[index];
    }
}

__global__ void LogLossKernel(float *LL_d, float *A_d_final, float *y_d, int m)
{
    // Récupérer l'indice du thread CUDA
    int idx = blockIdx.x * blockDim.x + threadIdx.x;
    
    // Vérifier si l'indice est valide
    if (idx < m)
    {
		float result;

        if (A_d_final[idx] == 0.f)
        {
	        result = y_d[idx] * log(0.00001f) + (1 - y_d[idx]) * log(1 - 0.00001f);
        }

        else if (A_d_final[idx] == 1.f)
        {
            result = y_d[idx] * log(0.99999f) + (1 - y_d[idx]) * log(1 - 0.99999f);
        }

        else// Calculer le résultat partiel pour l'indice donné
        {
        	result = y_d[idx] * log(A_d_final[idx]) + (1 - y_d[idx]) * log(1 - A_d_final[idx]);
        }
        
        result = result * (-1.f/m);

       // result = roundf(fabs(y_d[idx] - A_d_final[idx]))*100.f/m;

        // Ajouter le résultat partiel à LL_d
        atomicAdd(LL_d, result);
	}
}



#endif