#ifndef START_HPP
#define START_HPP

void Start(cublasHandle_t &handle, int nbColonnesDATA)
{
	if (state == "listo")
	{
		cout << "Erreur : réseau déjà démarré" << endl;
		return;
	}
	else if (state != "loaded")
	{
		cout << "Erreur : réseau non chargé : " << endl;
		return;
	}

	m = nbColonnesDATA;

	Z_dims = (int *)malloc(cf * sizeof(int));
	A_dims = (int *)malloc(cf * sizeof(int));
	dZ_dims = (int *)malloc(cf * sizeof(int));
	b_allonge_dims = (int *)malloc(cf * sizeof(int));

	for (int c = 0; c < cf; ++c)
	{
		Z_dims[c] = n[c+1] * m;
		A_dims[c] = n[c+1] * m;
		dZ_dims[c] = n[c+1] * m;
		b_allonge_dims[c] = n[c+1] * m;
	}

	Z = initialiserTabMat(cf, Z_dims, false);
	A = initialiserTabMat(cf, A_dims, false);
	dZ = initialiserTabMat(cf, dZ_dims, false);
	b_allonge = initialiserTabMat(cf, b_allonge_dims, false);
	A1 = initialiserTabMat(cf, A_dims, true);

	GoVRAM(handle);
	state = "listo";
}

#endif