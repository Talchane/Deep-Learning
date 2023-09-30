#ifndef FORWARDPROPAGATION_HPP
#define FORWARDPROPAGATION_HPP

void ForwardPropagation(cublasHandle_t &handle, float* data_d)
{
	if (state != "listo")
	{
		cout << "Erreur : réseau non prêt." << endl;
		return;
	}
	// Define the block and grid dimensions
    dim3 blockDim(32, 32);
	dim3 gridDim((m + blockDim.x - 1) / blockDim.x, (n[1] + blockDim.y - 1) / blockDim.y);


	matrix_mul(handle, n[1], m, n[0], W_d, &data_d, Z_d, 0, 0, 0);
	matrix_add(handle, n[1], m, Z_d, b_allonge_d, Z_d, 0, 0, 0);
	sigmoid<<<gridDim, blockDim>>>(Z_d[0], n[1], m, A_d[0]);

	for (int c = 1; c < cf; ++c)
	{
			matrix_mul(handle, n[c+1], m, n[c], W_d, A_d, Z_d, c, c-1, c);
		matrix_add(handle, n[c+1], m, Z_d, b_allonge_d, Z_d, c, c, c);

		gridDim = dim3((m + blockDim.x - 1) / blockDim.x, (n[c+1] + blockDim.y - 1) / blockDim.y);
		sigmoid<<<gridDim, blockDim>>>(Z_d[c], n[c+1], m, A_d[c]);
	}
}

#endif