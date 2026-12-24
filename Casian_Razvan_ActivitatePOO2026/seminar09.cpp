#include<iostream>
#include<string>
#include<vector>

using namespace std;

class ExceptieCustom : public exception
{
public:
	ExceptieCustom(const char* mesaj) :exception(mesaj) {}
};

//clasa template generica - recapitulare
template<typename T>
class Colectie {
private:
	vector<T> elemente;
public:
	void adauga(T element) {
		this->elemente.push_back(element);
	}

	T get(int index) {
		if (index >= 0 && index < (int)this->elemente.size()) {
			return this->elemente.at(index);
		}
		else {
			throw ExceptieCustom("Index invalid!");
		}
	}

	int dimensiune() {
		return this->elemente.size();
	}
};

class Carte {
private:
	const int id;
	string titlu;
	float pret;
public:
	Carte(int id = 0, string titlu = "N/A", float pret = 0) : id(id), titlu(titlu), pret(pret) {}

	void afisare() const {
		cout << endl << "Id: " << this->id << ", Titlu: " << this->titlu << ", Pret: " << this->pret;
	}

	float getPret() const {
		return this->pret;
	}
};

//functie template generica
template<typename T>
T maxim(T a, T b) {
	return a > b ? a : b;
}

void main() {
	Colectie<Carte> biblioteca;
	biblioteca.adauga(Carte(1, "Ion", 25));
	biblioteca.adauga(Carte(2, "Morometii", 35));
	biblioteca.adauga(Carte(3, "Enigma Otiliei", 40));

	cout << "Cartile din biblioteca:";
	for (int i = 0; i < biblioteca.dimensiune(); i++) {
		biblioteca.get(i).afisare();
	}

	try {
		biblioteca.get(10);
	}
	catch (ExceptieCustom& e) {
		cout << endl << "Eroare: " << e.what();
	}

	cout << endl << endl << "Pretul maxim: " << maxim(25.0f, 40.0f);
	cout << endl << "Maxim int: " << maxim(7, 3);
}
