#ifndef INITIALISER_HPP
#define INITIALISER_HPP

void Initialiser(int *formatReseau, int nbCouches, int nbLignesDATA)
{
	if (state != "null")
	{
		cout << "Erreur : réseau déjà initialisé" << endl;
		return;
	}

	cf = nbCouches;

	n = (int *)malloc((cf + 1) * sizeof(int));	// n = 0 <-> inputs

	n[0] = nbLignesDATA;

	for (int i = 0; i < nbCouches; ++i)
		n[i + 1] = formatReseau[i];

	W_dims = (int *)malloc(cf * sizeof(int));
	b_dims = (int *)malloc(cf * sizeof(int));
	db_dims = (int *)malloc(cf * sizeof(int));
	dW_dims = (int *)malloc(cf * sizeof(int));


	for (int c = 0; c < cf; ++c)
	{
		W_dims[c] = n[c+1] * n[c];
		b_dims[c] = n[c+1] * 1;
		db_dims[c] = n[c+1] * 1;
		dW_dims[c] = n[c+1] * n[c];
	}

	W = initialiserTabMat(cf, W_dims, false);
	b = initialiserTabMat(cf, b_dims, false);
	db = initialiserTabMat(cf, db_dims, false);
	dW = initialiserTabMat(cf, dW_dims, false);

	state = "loaded";
}

#endif