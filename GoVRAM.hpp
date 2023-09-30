#ifndef GOVRAM_HPP
#define GOVRAM_HPP

void GoVRAM(cublasHandle_t &handle)
{
	if (state != "loaded")
	{
		cout << "Erreur : réseau non chargé" << endl;
		return;
	}

	W_d 	= toVRAM(W, W_dims, cf);
	b_d 	= toVRAM(b, b_dims, cf);
	Z_d 	= toVRAM(Z, Z_dims, cf);
	A_d 	= toVRAM(A, A_dims, cf);
	dZ_d	= toVRAM(dZ, dZ_dims, cf);
	db_d	= toVRAM(db, db_dims, cf);
	dW_d	= toVRAM(dW, dW_dims, cf);

	b_allonge_d	= toVRAM(b_allonge, b_allonge_dims, cf);
	A1_d	= toVRAM(A1, A_dims, cf);

	cudaMalloc(&LL_d, sizeof(float));

	float *tmpLigne;
	cudaMalloc(&tmpLigne, m * sizeof(float));

	float *tmp = new float[m];
	for (int i = 0; i < m; ++i)
		tmp[i] = 1.0f;

	cudaMemcpy(tmpLigne, tmp, sizeof(float) * m, cudaMemcpyHostToDevice);
	delete[] tmp;

	float alpha = 1.0f;
	float beta = 0.0f;

	for (int c = 0; c < cf; ++c)
		cublasSgemm(handle, CUBLAS_OP_N, CUBLAS_OP_N, n[c+1], m, 1, &alpha, b_d[c], n[c+1], tmpLigne, 1, &beta, b_allonge_d[c], n[c+1]);

	cudaDeviceSynchronize();
}

#endif