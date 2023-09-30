#ifndef LOAD_HPP
#define LOAD_HPP

void Load(string file)
{
	ifstream flux;
	flux.open(file);
	if (!flux.good())
		cerr << "Erreur ouverture flux lecture : " << file << endl;

	string tmp;
	while (flux >> tmp)
	{
		if (tmp == "(cf)")
		{
			flux >> tmp;
			cf = stoi(tmp);
			n = (int *)malloc((cf + 1) * sizeof(int));	// n = 0 <-> inputs

			W_dims = (int *)malloc(cf * sizeof(int));
			b_dims = (int *)malloc(cf * sizeof(int));
			db_dims = (int *)malloc(cf * sizeof(int));
			dW_dims = (int *)malloc(cf * sizeof(int));
		}
		else if (tmp == "(n)")
		{
			for (int c = 0; c <= cf; ++c)
			{
				flux >> tmp;
				n[c] = stoi(tmp);
			}
			for (int c = 0; c < cf; ++c)
			{
				W_dims[c] = n[c+1] * n[c];
				b_dims[c] = n[c+1] * 1;
				db_dims[c] = n[c+1] * 1;
				dW_dims[c] = n[c+1] * n[c];
			}

			W = initialiserTabMat(cf, W_dims);
			b = initialiserTabMat(cf, b_dims);
			db = initialiserTabMat(cf, db_dims);
			dW = initialiserTabMat(cf, dW_dims);
		}


		else if (tmp == "(W)")
		{
			flux >> std::setprecision(std::numeric_limits<float>::digits10 + 1) >> tmp;
			for (int c = 0; c < cf; ++c)
			{
				for (int i = 0; i < W_dims[c]; ++i)
				{
					flux >> tmp;
					W[c][i] = stof(tmp);
				}
			}
		}

		else if (tmp == "(b)")
		{
			flux >> std::setprecision(std::numeric_limits<float>::digits10 + 1) >> tmp;
			for (int c = 0; c < cf; ++c)
			{
				for (int i = 0; i < b_dims[c]; ++i)
				{
					flux >> tmp;
					b[c][i] = stof(tmp);
				}
			}
		}
	}
	state = "loaded";
}

#endif