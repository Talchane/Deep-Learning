#ifndef RDN_HPP
#define RDN_HPP


class RDN
{
public:
	RDN() : state("null") {}

	#include "Initialiser.hpp"
	#include "ForwardPropagation.hpp"
	#include "BackwardPropagation.hpp"
	#include "GoVRAM.hpp"
	#include "LogLoss.hpp"

	void Update( cublasHandle_t &handle, float a )
	{
		float alpha = -a;
		float beta = 1.f;

		for (int c = 0; c < cf; ++c)
		{
			// W
			cublasSgeam( handle, CUBLAS_OP_N, CUBLAS_OP_N, n[c+1], n[c], &alpha, dW_d[c], n[c+1], &beta, W_d[c], n[c+1], W_d[c], n[c+1] );
			
			// b
			cublasSgeam( handle, CUBLAS_OP_N, CUBLAS_OP_N, n[c+1], n[c], &alpha, db_d[c], n[c+1], &beta, b_d[c], n[c+1], b_d[c], n[c+1] );
		}
	}

	void Entrainer(cublasHandle_t &handle, float* data_d, float *sorties_d, float LR, unsigned int nb, bool showLL = false)
	{
		if (state != "listo")
		{
			cout << "Erreur : réseau non prêt" << endl;
			return;
		}
		for (int i = 0; i < nb; ++i)
		{
			ForwardPropagation(handle, data_d);
			BackwardPropagation(handle, data_d, sorties_d);
			LogLoss(sorties_d, showLL);
			Update(handle, LR);
			//checkCorrupted();
		}
	}

	float *Predire(cublasHandle_t &handle, float *data_d)
	{
		if (state != "listo")
		{
			cout << "Erreur : réseau non prêt" << endl;
			return NULL;
		}
		ForwardPropagation(handle, data_d);
		float *resultat = (float *)malloc(sizeof(float) * m);
		cudaMemcpy(resultat, A_d[cf-1], sizeof(float) * m, cudaMemcpyDeviceToHost);
		return resultat;
	}


	#include "Save.hpp"
	#include "Load.hpp"
	#include "Start.hpp"

private:
	void checkCorrupted()
	{
		for (int c = 0; c < cf; ++c)
		{
			cout << "Check W[" << c << ']' << endl;
			check_corrupted<<<1, W_dims[c]>>>(W_d[c], W_dims[c]);
			cudaDeviceSynchronize();

			cout << "Check A[" << c << ']' << endl;
			check_corrupted<<<1, A_dims[c]>>>(A_d[c], A_dims[c]);
			cudaDeviceSynchronize();

			cout << "Check b[" << c << ']' << endl;
			check_corrupted<<<1, b_dims[c]>>>(b_d[c], b_dims[c]);
			cudaDeviceSynchronize();

			cout << "Check Z[" << c << ']' << endl;
			check_corrupted<<<1, Z_dims[c]>>>(Z_d[c], Z_dims[c]);
			cudaDeviceSynchronize();

			cout << "Check dZ[" << c << ']' << endl;
			check_corrupted<<<1, dZ_dims[c]>>>(dZ_d[c], dZ_dims[c]);
			cudaDeviceSynchronize();

			cout << "Check db[" << c << ']' << endl;
			check_corrupted<<<1, db_dims[c]>>>(db_d[c], db_dims[c]);
			cudaDeviceSynchronize();

			cout << "Check dW[" << c << ']' << endl;
			check_corrupted<<<1, dW_dims[c]>>>(dW_d[c], dW_dims[c]);
			cudaDeviceSynchronize();
		}
		cout << endl << "Fin Check" << endl << endl;
	}

public:
	void actuRAM()
	{
		for (int c = 0; c < cf; ++c)
		{
			cudaMemcpy(W[c], W_d[c], W_dims[c] * sizeof(float), cudaMemcpyDeviceToHost);
			cudaMemcpy(b[c], b_d[c], b_dims[c] * sizeof(float), cudaMemcpyDeviceToHost);
			cudaMemcpy(Z[c], Z_d[c], Z_dims[c] * sizeof(float), cudaMemcpyDeviceToHost);
			cudaMemcpy(A[c], A_d[c], A_dims[c] * sizeof(float), cudaMemcpyDeviceToHost);
			cudaMemcpy(dZ[c], dZ_d[c], dZ_dims[c] * sizeof(float), cudaMemcpyDeviceToHost);
			cudaMemcpy(db[c], db_d[c], db_dims[c] * sizeof(float), cudaMemcpyDeviceToHost);
			cudaMemcpy(dW[c], dW_d[c], dW_dims[c] * sizeof(float), cudaMemcpyDeviceToHost);
		}
	}

	int cf;
	int *n;
	int m;

	int *W_dims, *b_dims, *Z_dims, *A_dims, *dZ_dims, *db_dims, *dW_dims, *b_allonge_dims;

	string state;


// ------------- GPU variables ----------------

	float	**W_d,
			**b_d,
			**Z_d,
			**A_d,
			**dZ_d,
			**db_d,
			**dW_d ;

	float	**b_allonge_d;
	float	**A1_d;

	float *LL_d;

private:

// ------------- CPU variables ----------------

	float	**W,
			**b,
			**Z,
			**A,
			**dZ,
			**db,
			**dW ;

	float	**b_allonge;
	float	**A1;
};

#endif