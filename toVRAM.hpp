#ifndef TOVRAM
#define TOVRAM


// ------------- Mettre une matrice en VRAM ---------------------------------
// ------------- [RETURN VALUE] : pointeur vers la matrice en VRAM ----------
float *toVRAM(float *mat, int taille_matrice)
{
	float *mat_d;

	if (cudaMalloc(&mat_d, taille_matrice * sizeof(float)) != cudaSuccess)
	{
		cerr << "Erreur cudaMalloc toVRAM" << endl; 
		return NULL;
	}

	if (cudaMemcpy(mat_d, mat, taille_matrice * sizeof(float), cudaMemcpyHostToDevice) != cudaSuccess)
	{
		cerr << "Erreur cudaMemcpy toVRAM" << endl; 
		return NULL;
	}

	return mat_d;
}

float **toVRAM(float **matrices, int *tailles_matrices, unsigned int nombre_matrices)
{
	float **matrices_d = new float*[nombre_matrices];

	if (!matrices_d)
	{
		cerr << "Erreur new toVRAM" << endl; 
		return NULL;
	}

	for (unsigned int i = 0; i < nombre_matrices; ++i)
	{
		matrices_d[i] = toVRAM(matrices[i], tailles_matrices[i]);
		if (!(matrices_d[i]))
			cerr << "Error toVRAM" << endl;
	}
	return matrices_d;
}

#endif