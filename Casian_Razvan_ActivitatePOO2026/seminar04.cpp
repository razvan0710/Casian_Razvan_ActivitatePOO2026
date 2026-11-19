#include<iostream>
#include<string>

using namespace std;

enum Tip { FIZICA = 1, ONLINE = 2 };

class Librarie {
private:
	const int id;
	Tip tip;
	string denumire;
	float vanzariTotale;
	int nrCarti;
	float* preturi;
public:
	static int nrLibrarii;
	Librarie() :id(++nrLibrarii) {
		this->denumire = "Librarie generala";
		this->vanzariTotale = 0;
		this->tip = FIZICA;
		this->nrCarti = 0;
		this->preturi = nullptr;
	}

	Librarie(int id, string denumire, float vanzariTotale, int nrCarti, float* preturi, Tip tip) :id(id) {
		nrLibrarii++;
		this->denumire = denumire;
		this->vanzariTotale = vanzariTotale;
		this->tip = tip;
		this->nrCarti = nrCarti;
		this->preturi = new float[nrCarti];
		for (int i = 0; i < this->nrCarti; i++)
		{
			this->preturi[i] = preturi[i];
		}
		delete[] preturi;
	}

	~Librarie() {
		if (this->preturi != nullptr) {
			delete[] this->preturi;
		}
	}

	//operatorul +=
	void operator+=(float vanzariDeAdunat) {
		this->vanzariTotale += vanzariDeAdunat;
	}

	//operatorul negatie
	bool operator!() {
		return this->vanzariTotale > 0;
	}

	//operatorul functie
	float operator()(float valoareDeAdaugat) {
		return this->vanzariTotale + valoareDeAdaugat;
	}

	//operatorul index
	float& operator[](int index) {
		if (index >= 0 && index < this->nrCarti) {
			return this->preturi[index];
		}
		else {
			throw exception();
		}
	}

	bool operator<(const Librarie& l) {
		return this->nrCarti < l.nrCarti;
	}

	//operator de afisare
	friend void operator<<(ostream& out, Librarie l) {
		out << endl << "Operator de afisare: ";
		out << endl << "Id: " << l.id;
		out << endl << "Denumire: " << l.denumire;
		out << endl << "Vanzari totale: " << l.vanzariTotale;
		out << endl << "Tip: ";
		if (l.tip == FIZICA) out << "FIZICA";
		if (l.tip == ONLINE) out << "ONLINE";
		out << endl << "Nr carti: " << l.nrCarti;
		if (l.preturi != nullptr) {
			out << endl << "Preturi: ";
			for (int i = 0; i < l.nrCarti - 1; i++) {
				out << l.preturi[i] << " lei, ";
			}
			out << l.preturi[l.nrCarti - 1] << " lei.";
		}
	}

	//postincrementare ob++
	Librarie operator++(int) {
		Librarie copie = *this;
		this->vanzariTotale++;
		return copie;
	}

	//preincrementare ++ob
	Librarie operator++() {
		this->vanzariTotale++;
		return *this;
	}

	//cast explicit
	explicit operator int() {
		return this->nrCarti;
	}

	Librarie(const Librarie& copie) :id(++nrLibrarii) {
		this->denumire = copie.denumire;
		this->nrCarti = copie.nrCarti;
		this->vanzariTotale = copie.vanzariTotale;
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
};

int Librarie::nrLibrarii = 0;

void main() {
	Librarie librarieGenerala;

	if (!librarieGenerala) {
		cout << endl << "Vanzarile totale sunt pozitive!";
	}
	else {
		cout << endl << "Nu exista vanzari!";
	}

	cout << endl << librarieGenerala(100);

	cout << librarieGenerala;

	float* preturi = new float[3] {29.9, 45, 19.5};
	Librarie* librarieCentrala = new Librarie(7, "LibrariaCentrala", 97000, 3, preturi, FIZICA);
	(*librarieCentrala) += 100;

	if (librarieGenerala < *librarieCentrala) {
		cout << endl << "Libraria Generala are mai putine carti decat Libraria Centrala!";
	}
	else {
		cout << endl << "Libraria Centrala are mai putine carti decat Libraria Generala!";
	}

	(*librarieCentrala)[0] = 35;
	cout << endl << (*librarieCentrala)[0];

	cout << *librarieCentrala;

	Librarie librarie1 = librarieGenerala++;
	cout << librarie1;
	cout << librarieGenerala;

	Librarie librarie2 = ++librarieGenerala;
	cout << librarie2;
	cout << librarieGenerala;

	cout << endl << "Cast librarie -> int: " << int(*librarieCentrala);

	delete librarieCentrala;

	cout << endl << "Numar librarii: " << Librarie::nrLibrarii;
}
