#include<iostream>
#include<string>

using namespace std;

class Librarie {
private:
	const int id;
	string denumire;
	int nrCarti;
	float* preturi;
public:
	static int nrLibrarii;
	Librarie() :id(++nrLibrarii) {
		this->denumire = "Librarie generala";
		this->nrCarti = 0;
		this->preturi = nullptr;
	}

	Librarie(int id, string denumire, int nrCarti, float* preturi) :id(id) {
		nrLibrarii++;
		this->denumire = denumire;
		this->nrCarti = nrCarti;
		this->preturi = new float[nrCarti];
		for (int i = 0; i < this->nrCarti; i++)
		{
			this->preturi[i] = preturi[i];
		}
		delete[] preturi;
	}

	void afisare() {
		cout << endl << "Id: " << this->id;
		cout << endl << "Denumire: " << this->denumire;
		cout << endl << "Nr. carti: " << this->nrCarti;
		if (this->nrCarti > 0) {
			cout << " cu urmatoarele preturi: ";
			for (int i = 0; i < this->nrCarti - 1; i++)
			{
				cout << this->preturi[i] << " lei, ";
			}
			cout << this->preturi[this->nrCarti - 1] << " lei.";
		}
	}
};

int Librarie::nrLibrarii = 0;

void main() {
	Librarie librarieGenerala;
	librarieGenerala.afisare();

	float* preturi = new float[] {29.9, 45, 19.5};
	Librarie* librarieCentrala = new Librarie(7, "LibrariaCentrala", 3, preturi);
	librarieCentrala->afisare();

	delete librarieCentrala;

	cout << endl << "Numar librarii: " << Librarie::nrLibrarii;
}
