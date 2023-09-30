#ifndef SAVE_HPP
#define SAVE_HPP

void Save(string file, string commit = "-/-\\-/-\\-/-\\-/- Réseau généré par Guacamole -/-\\-/-\\-/-\\-/-")
{
	if (state != "listo")
	{
		cout << "Erreur : réseau non prêt." << endl;
		return;
	}
	
	actuRAM();

	ofstream flux;
	flux.open(file);

	flux << commit << endl << endl;

	flux << "# Nombre de couches (cf)" << endl;
	flux << cf << endl;

	flux << "# Format du réseau avec n[0] = nombre de lignes des datas (n)" << endl;
	for (int c = 0; c <= cf; ++c)
	{
		flux << n[c];
		if (c < cf)
			flux << ' ';
	}
	flux << endl << endl;


	flux << "# ---------------- Matrices des Poids (W) ----------------" << endl;
	for (int c = 0; c < cf; ++c)
	{
		for (int i = 0; i < W_dims[c]; ++i)
		{
			flux << std::setprecision(std::numeric_limits<float>::digits10 + 1) << W[c][i];
			if (i < W_dims[c] - 1)
				flux << ' ';
		}
		flux << endl;
	}
	flux << endl;

	flux << "# ---------------- Matrices des Biais (b) ----------------" << endl;
	for (int c = 0; c < cf; ++c)
	{
		for (int i = 0; i < b_dims[c]; ++i)
		{
			flux << std::setprecision(std::numeric_limits<float>::digits10 + 1) << b[c][i];
			if (i < b_dims[c] - 1)
				flux << ' ';
		}
		flux << endl;
	}
}

#endif