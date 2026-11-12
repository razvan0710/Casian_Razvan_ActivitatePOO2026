#include<iostream>
#include<string>

using namespace std;

enum Tip { FIZICA = 1, ONLINE = 2 };

class Librarie {
private:
	const int id;
	Tip tip;
	string denumire;
	int nrCarti;
	float* preturi;
public:
	static int nrLibrarii;
	Librarie() :id(++nrLibrarii) {
		this->denumire = "Librarie generala";
		this->tip = FIZICA;
		this->nrCarti = 0;
		this->preturi = nullptr;
	}

	Librarie(int id, string denumire, int nrCarti, float* preturi, Tip tip) :id(id) {
		nrLibrarii++;
		this->denumire = denumire;
		this->tip = tip;
		this->nrCarti = nrCarti;
		this->preturi = new float[nrCarti];
		for (int i = 0; i < this->nrCarti; i++)
		{
			this->preturi[i] = preturi[i];
		}
		delete[] preturi;
	}

	Librarie(const Librarie& copie) :id(++nrLibrarii) {
		this->denumire = copie.denumire;
		this->nrCarti = copie.nrCarti;
		this->tip = copie.tip;

		if (copie.preturi != nullptr) {
			this->preturi = new float[this->nrCarti];
			for (int i = 0; i < this->nrCarti; i++)
			{
				this->preturi[i] = copie.preturi[i];
			}
		}
		else {
			this->preturi = nullptr;
		}
	}

	void operator=(const Librarie& copie) {
		this->denumire = copie.denumire;
		this->nrCarti = copie.nrCarti;
		this->tip = copie.tip;

		if (this->preturi != nullptr) {
			delete[] this->preturi;
			this->preturi = nullptr;
		}

		if (copie.preturi != nullptr) {
			this->preturi = new float[this->nrCarti];
			for (int i = 0; i < this->nrCarti; i++)
			{
				this->preturi[i] = copie.preturi[i];
			}
		}
		else {
			this->preturi = nullptr;
		}
	}

	//get si set pentru nrCarti
	int getNrCarti() {
		return this->nrCarti;
	}

	void setNrCarti(int valoareNoua) {
		if (valoareNoua >= 0) {
			this->nrCarti = valoareNoua;
		}
		else {
			throw exception();
		}
	}

	//get si set pentru preturi
	float* getPreturi() {
		float* vPreturi = new float[this->nrCarti];
		for (int i = 0; i < this->nrCarti; i++)
		{
			vPreturi[i] = this->preturi[i];
		}
		return vPreturi;
	}

	void setPreturi(float* vPreturi, int dim) {
		setNrCarti(dim);

		if (this->preturi != nullptr) {
			delete[] this->preturi;
			this->preturi = nullptr;
		}

		if (vPreturi != nullptr) {
			this->preturi = new float[this->nrCarti];
			for (int i = 0; i < this->nrCarti; i++)
			{
				this->preturi[i] = vPreturi[i];
			}

			delete[] vPreturi;
		}
		else {
			this->preturi = nullptr;
		}
	}

	void afisare() {
		cout << endl << "Id: " << this->id;
		cout << endl << "Denumire: " << this->denumire;
		cout << endl << "Tip: ";
		if (this->tip == 1) {
			cout << "FIZICA";
		}
		else {
			cout << "ONLINE";
		}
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

	bool operator<(const Librarie& l) {
		return this->nrCarti < l.nrCarti;
	}

	~Librarie() {
		cout << endl << "S-a apelat destructorul!";
		if (this->preturi != nullptr) {
			delete[] this->preturi;
		}
	}
};

int Librarie::nrLibrarii = 0;

void main() {
	Librarie librarieGenerala;
	librarieGenerala.afisare();

	float* preturi = new float[] {29.9, 45, 19.5};
	Librarie* librarieCentrala = new Librarie(7, "LibrariaCentrala", 3, preturi, FIZICA);
	librarieCentrala->afisare();

	Librarie* librarieUnirii = new Librarie(*librarieCentrala);
	librarieUnirii->afisare();

	librarieGenerala = *librarieUnirii;
	librarieGenerala.afisare();

	try {
		librarieGenerala.setNrCarti(2);
	}
	catch (...) {
		cout << endl << "Valoare negativa!";
	}
	cout << endl << "Noul numar de carti este: " << librarieGenerala.getNrCarti() << endl;

	if (librarieGenerala < *librarieCentrala) {
		cout << endl << "Libraria Generala are mai putine carti decat Libraria Centrala!";
	}
	else {
		cout << endl << "Libraria Centrala are mai putine carti decat Libraria Generala!";
	}

	delete librarieCentrala;
	delete librarieUnirii;

	cout << endl << "Numar librarii: " << Librarie::nrLibrarii;
}
