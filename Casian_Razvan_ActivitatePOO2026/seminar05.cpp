#include<iostream>
#include<string>

using namespace std;

class ExceptieCustom : public exception
{
public:
	ExceptieCustom(const char* mesaj) :exception(mesaj) {}
};

class Publicatie {
protected:
	const int id;
	string titlu;
	float pret;
public:
	static const float PRET_MINIM;
	Publicatie() :id(0), titlu("Carte generala"), pret(30) {
	}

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

	~Publicatie() {
	}

	virtual float getProcentReducere() = 0;
};

const float Publicatie::PRET_MINIM = 1;

class Carte : public Publicatie {
private:
	float procentReducere;
public:
	Carte() :Publicatie(), procentReducere(10) {}

	Carte(int id, string titlu, float pret, float procentReducere) :Publicatie(id, titlu, pret), procentReducere(procentReducere) {}

	void afisare() {
		this->Publicatie::afisare();
		cout << endl << "Procent reducere: " << this->procentReducere;
	}

	float getProcentReducere() {
		return this->procentReducere;
	}
};

class MathInterface {
public:
	virtual int adunare(int a, int b) = 0;
	virtual int scadere(int a, int b) = 0;
	virtual int inmultire(int a, int b) = 0;
	virtual int impartire(int a, int b) = 0;
};

class MathOperation : public MathInterface {
public:
	int adunare(int a, int b) {
		return a + b;
	}

	int scadere(int a, int b) {
		return a - b;
	}

	int inmultire(int a, int b) {
		return a * b;
	}

	int impartire(int a, int b) {
		if (b != 0) {
			return a / b;
		}
		else {
			throw ExceptieCustom("Nu putem avea impartire la 0!");
		}
	}
};

void main() {
	Publicatie* vectorPublicatii[3];

	vectorPublicatii[0] = new Carte(1, "Ion", 25, 10);
	vectorPublicatii[1] = new Carte(2, "Enigma Otiliei", 40, 8);
	vectorPublicatii[2] = new Carte(3, "Morometii", 35, 12);

	for (int i = 0; i < 3; i++) {
		vectorPublicatii[i]->afisare();
		delete vectorPublicatii[i];
	}

	MathInterface* operation = new MathOperation();
	cout << endl << operation->adunare(1, 2);
	delete operation;
}
