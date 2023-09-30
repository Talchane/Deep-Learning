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

	ofstream fo("data.txt");

	for (unsigned int i = 29; i < size(brut.front()) - 60; ++i)
	{
		for (int j = 0; j < 30; ++j)
		{
			fo << brut[0][i-j] << ' '; 
			fo << brut[1][i-j];
			if (j < 29)
				fo << ' ';
		}
		if (i < size(brut.front()) - 61)
			fo << endl;
	}

	return (0);
}