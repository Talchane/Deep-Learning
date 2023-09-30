#ifndef UTILS_HPP
#define UTILS_HPP

// --------------- Afficher une matrice du tableau de matrices ----------------
__global__ void print_array(float *array, int taille_matrice)
{
    int index = threadIdx.x + blockIdx.x * blockDim.x;

    if (index < taille_matrice)
    {
        printf("array[%d] = %f\n", index, array[index]);
    }
}

__global__ void check_corrupted(float *array, int taille_matrice)
{
	int index = threadIdx.x + blockIdx.x * blockDim.x;

    if (index < taille_matrice)
    {
    	if (isinf(array[index]) || isnan(array[index]))
	    {
	    	printf("Valeur invalide : %f | index = %d\n", array[index], index);
	    }
    }
}

void print(float *matrice, int taille_matrice)
{
	print_array<<<1, taille_matrice>>>(matrice, taille_matrice);
	cudaDeviceSynchronize();
	cout << endl;
}

void print_tableau_matrices(float ** array, int * format, int n)
{
	for (int i = 0; i < n; ++i)
	{
		print_array<<<1, format[i]>>>(array[i], format[i]);
		cudaDeviceSynchronize();
		cout << endl;
	}
}

float **initialiserTabMat(unsigned int nbMat, int* nbElems, bool fill_1 = false)
{
	float **M = (float **)malloc(nbMat * sizeof(float *));

	for (int i = 0; i < nbMat; ++i)
	{
		M[i] = (float *)malloc(nbElems[i] * sizeof(float));

		// ------------ Remplissage aléatoire ----------------
		if (fill_1)
			for (int j = 0; j < nbElems[i]; ++j)
				M[i][j] = 1.0f;
		else
			for (int j = 0; j < nbElems[i]; ++j)
				M[i][j] = (rand() % 201 - 100) / 100.f;
	}
	return M;
}

#endif