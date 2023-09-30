#ifndef BACKWARD_PROPAGATION_HPP
#define BACKWARD_PROPAGATION_HPP

void BackwardPropagation(cublasHandle_t &handle, float* data_d, float *y_d)
{
	if (state != "listo")
	{
		cout << "Erreur : réseau non prêt." << endl;
		return;
	}

    dim3 dimBlock(32, 32);
    dim3 dimGrid;

	float alpha = 1.f;
	float beta = 0.f;


	// dZ[cf] = A[cf] - y
	matrix_sub(handle, n[cf], m, A_d, &y_d, dZ_d, cf-1, 0, cf-1);

	// dW[cf] = (1/m)dZ[cf] . A[cf-1]{T}
	alpha = 1.f / m;
	cublasSgemm(handle, CUBLAS_OP_N, CUBLAS_OP_T, n[(cf-1)+1], n[(cf-1)], m, &alpha, dZ_d[(cf-1)], n[(cf-1)+1], A_d[(cf-1)-1], n[(cf-1)], &beta, dW_d[(cf-1)], n[(cf-1)+1]);

		// db[cf] = (1/m)dZ[cf] . [1...1]
		cublasSgemm(handle, CUBLAS_OP_N, CUBLAS_OP_N, n[(cf-1)+1], 1, m, &alpha, dZ_d[(cf-1)], n[(cf-1)+1], A1_d[(cf-1)], m, &beta, db_d[(cf-1)], n[(cf-1)+1]);



	for (int c = cf-2; c >= 0; --c)
	{
		// dZ[c] = W[c+1]{T} . dZ[c+1]			

		alpha = 1.f;
		//cublasSgemm(handle, CUBLAS_OP_N, CUBLAS_OP_N, n[c+1], m, n[c+2], &alpha, W_d[c+1], n[c+1], dZ_d[c+1], n[c+2], &beta, dZ_d[c], n[c+1]);
		cublasSgemm(handle, CUBLAS_OP_T, CUBLAS_OP_N, n[c+1], m, n[c+2], &alpha, W_d[c+1], n[c+2], dZ_d[c+1], n[c+2], &beta, dZ_d[c], n[c+1]);


		// dZ[c] = dZ[c] x A[c]
		dimGrid = dim3((n[c+1] + dimBlock.x - 1) / dimBlock.x, (m + dimBlock.y - 1) / dimBlock.y);
		hadamard_product<<<dimGrid, dimBlock>>>(dZ_d[c], A_d[c], dZ_d[c], n[c+1], m);

		// A[c] = 1 - A[c]
		matrix_sub(handle, n[c+1], m, A1_d, A_d, A_d, c, c, c);

		// dZ[c] = dZ[c] x A[c]
		hadamard_product<<<dimGrid, dimBlock>>>(dZ_d[c], A_d[c], dZ_d[c], n[c+1], m);

		// dW[c] = (1/m)dZ[c] . A[c-1]{T}
		alpha = 1.f / m;
		if (c > 0)
  			cublasSgemm(handle, CUBLAS_OP_N, CUBLAS_OP_T, n[c+1], n[c], m, &alpha, dZ_d[c], n[c+1], A_d[c-1], n[c], &beta, dW_d[c], n[c+1]);
  		else
  			cublasSgemm(handle, CUBLAS_OP_N, CUBLAS_OP_T, n[c+1], n[c], m, &alpha, dZ_d[c], n[c+1], data_d, n[c], &beta, dW_d[c], n[c+1]);

  		// db[c] = (1/m)dZ[c] . [1...1]
  		cublasSgemm(handle, CUBLAS_OP_N, CUBLAS_OP_N, n[c+1], 1, m, &alpha, dZ_d[c], n[c+1], A1_d[c], m, &beta, db_d[c], n[c+1]);
  		//print(db_d[c], n[c+1]);
	}
}

#endif