#include <iostream>
#include <vector>
#include <fstream>

using namespace std;

int main()
{
	ifstream fi("ethereum_data.csv");

	vector<vector<float>> brut(2);
	string tmp;
	fi >> tmp;
	fi >> tmp;
	

	for (int n = 0; fi >> tmp; n++)
	{
		brut[0].push_back(stof(tmp)); // Stock open
		fi >> tmp;
		brut[1].push_back(stof(tmp)); // Stock volume
	}
	fi.close();



	ofstream fo("sorties.txt");

	float taux = 1.003f;
	bool rentable {false};

	for (unsigned int i = 29; i < size(brut.front()) - 60; ++i)
	{
		rentable = false;
		for (int j = 0; j < 60; ++j)
		{
			if (brut[0][i+j] > brut[0][i] * taux)
			{
				rentable = true;
				break;
			}
			if (brut[0][i+j] < brut[0][i] * (2-taux))
			{
				rentable = false;
				break;
			}
		}
		if (rentable)
			fo << '1';
		
		else
			fo << '0';

		if (i < size(brut.front()) - 61)
			fo << endl;
	}

	return (0);
}