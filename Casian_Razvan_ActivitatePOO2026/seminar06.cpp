#include<iostream>
#include<string>
#include<fstream>

using namespace std;

class ExceptieCustom : public exception
{
public:
	ExceptieCustom(const char* mesaj) :exception(mesaj) {}
};

class Autor {
private:
	string nume;
	string tara;
public:
	Autor(string nume = "N/A", string tara = "RO") : nume(nume), tara(tara) {}

	string getNume() const {
		return this->nume;
	}

	string getTara() const {
		return this->tara;
	}

	void setNume(string nume) {
		this->nume = nume;
	}

	void setTara(string tara) {
		this->tara = tara;
	}
};

class Publicatie {
protected:
	const int id;
	string titlu;
	float pret;
public:
	static const float PRET_MINIM;
	Publicatie() :id(0), titlu("Carte generala"), pret(30) {}

	Publicatie(int idP, string titluP, float pretP) :id(idP), titlu(titluP), pret(pretP) {
		if (pret < PRET_MINIM) {
			throw ExceptieCustom("Pretul este prea mic!");
		}
	}

	virtual void afisare() {
		cout << endl << "Id: " << this->id;
		cout << endl << "Titlu: " << this->titlu;
		cout << endl << "Pret: " << this->pret;
	}

	~Publicatie() {}

	virtual float getProcentReducere() = 0;
};

const float Publicatie::PRET_MINIM = 1;

class Carte : public Publicatie {
private:
	float procentReducere;
	Autor autor;
public:
	Carte() : Publicatie(), procentReducere(10), autor() {}

	Carte(int id, string titlu, float pret, float procentReducere, string numeAutor, string taraAutor)
		: Publicatie(id, titlu, pret), procentReducere(procentReducere), autor(numeAutor, taraAutor) {}

	void afisare() override {
		this->Publicatie::afisare();
		cout << endl << "Procent reducere: " << this->procentReducere;
		cout << endl << "Nume autor: " << this->autor.getNume();
		cout << endl << "Tara autor: " << this->autor.getTara();
	}

	float getProcentReducere() {
		return this->procentReducere;
	}

	Carte& operator=(const Carte& altul) {
		if (this != &altul) {
			this->titlu = altul.titlu;
			this->pret = altul.pret;
			this->procentReducere = altul.procentReducere;
			this->autor.setNume(altul.autor.getNume());
			this->autor.setTara(altul.autor.getTara());
		}
		return *this;
	}

	friend ofstream& operator<<(ofstream& fout, const Carte& c) {
		fout << c.id << " " << c.titlu << " " << c.pret
			<< " " << c.procentReducere << " " << c.autor.getNume()
			<< " " << c.autor.getTara() << endl;
		return fout;
	}

	friend ifstream& operator>>(ifstream& fin, Carte& c) {
		int id;
		string titlu;
		float pret;
		float procentReducere;
		string numeAutor;
		string taraAutor;

		if (fin >> id >> titlu >> pret >> procentReducere >> numeAutor >> taraAutor) {
			Carte copieCarte(id, titlu, pret, procentReducere, numeAutor, taraAutor);
			c = copieCarte;
		}
		return fin;
	}
};

template<typename T, typename Q>
class MathInterface {
public:
	virtual T adunare(T a, Q b) = 0;
	virtual T inmultire(T a, T b) = 0;
};

template<typename T, typename Q>
class MathOperation : public MathInterface<T, Q> {
public:
	T adunare(T a, Q b) {
		return a + b;
	}

	T inmultire(T a, T b) {
		return a * b;
	}
};

void main() {
	Carte carte(1, "Ion", 25, 10, "Rebreanu", "RO");

	ofstream fout("carti.txt");
	fout << carte;
	fout.close();

	Carte carteCitita;
	ifstream fin("carti.txt");
	fin >> carteCitita;
	fin.close();

	cout << endl << "Citita din fisier text:";
	carteCitita.afisare();

	MathInterface<int, int>* operationInt = new MathOperation<int, int>();
	cout << endl << operationInt->adunare(1, 2);
	delete operationInt;

	MathInterface<double, double>* operationDouble = new MathOperation<double, double>();
	cout << endl << operationDouble->inmultire(1.50, 4.50);
	delete operationDouble;
}
