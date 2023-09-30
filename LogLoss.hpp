#ifndef LOGLOSS_HPP
#define LOGLOSS_HPP

void LogLoss(float *y_d, bool showLL = false)
{
	if (state != "listo")
	{
		cout << "Erreur : réseau non prêt." << endl;
		return;
	}
	
	cudaMemset(LL_d, 0.f, sizeof(float));	// On part de LL = 0

	dim3 dimBlock(min(m, 32));	// min(m, 32)
	dim3 dimGrid((m + dimBlock.x - 1) / dimBlock.x);

	LogLossKernel<<<dimGrid, dimBlock>>>(LL_d, A_d[cf-1], y_d, m);


	if (showLL)
	{
		float * LL = new float;
		cudaMemcpy(LL, LL_d, sizeof(float), cudaMemcpyDeviceToHost);
		cout << "Logloss : " << *LL << endl;
		delete LL;
	}
}

#endif