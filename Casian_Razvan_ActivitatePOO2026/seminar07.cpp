#include<iostream>
#include<string>
#include<fstream>

using namespace std;

class ExceptieCustom : public exception
{
public:
	ExceptieCustom(const char* mesaj) :exception(mesaj) {}
};

class Carte {
private:
	int id;
	char* titlu;
	float pret;
public:
	Carte() {
		this->id = 0;
		this->titlu = new char[strlen("N/A") + 1];
		strcpy(this->titlu, "N/A");
		this->pret = 0;
	}

	Carte(int id, const char* titlu, float pret) {
		this->id = id;
		this->titlu = new char[strlen(titlu) + 1];
		strcpy(this->titlu, titlu);
		this->pret = pret;
	}

	Carte(const Carte& copie) {
		this->id = copie.id;
		this->titlu = new char[strlen(copie.titlu) + 1];
		strcpy(this->titlu, copie.titlu);
		this->pret = copie.pret;
	}

	Carte& operator=(const Carte& copie) {
		if (this != &copie) {
			if (this->titlu != nullptr) {
				delete[] this->titlu;
			}
			this->id = copie.id;
			this->titlu = new char[strlen(copie.titlu) + 1];
			strcpy(this->titlu, copie.titlu);
			this->pret = copie.pret;
		}
		return *this;
	}

	~Carte() {
		if (this->titlu != nullptr) {
			delete[] this->titlu;
		}
	}

	void afisare() {
		cout << endl << "Id: " << this->id << ", Titlu: " << this->titlu << ", Pret: " << this->pret;
	}

	void serializareBinara(ofstream& fout) {
		fout.write((char*)&this->id, sizeof(int));

		int lungime = strlen(this->titlu);
		fout.write((char*)&lungime, sizeof(int));
		fout.write(this->titlu, lungime);

		fout.write((char*)&this->pret, sizeof(float));
	}

	void deserializareBinara(ifstream& fin) {
		fin.read((char*)&this->id, sizeof(int));

		int lungime;
		fin.read((char*)&lungime, sizeof(int));

		if (this->titlu != nullptr) {
			delete[] this->titlu;
		}
		this->titlu = new char[lungime + 1];
		fin.read(this->titlu, lungime);
		this->titlu[lungime] = '\0';

		fin.read((char*)&this->pret, sizeof(float));
	}
};

void main() {
	Carte c1(1, "Ion", 25);
	Carte c2(2, "Morometii", 35);

	ofstream foutBinar("carti.bin", ios::binary);
	c1.serializareBinara(foutBinar);
	c2.serializareBinara(foutBinar);
	foutBinar.close();

	ifstream finBinar("carti.bin", ios::binary);
	Carte carteCitita;
	cout << endl << "Citite din fisier binar:";
	while (finBinar.peek() != EOF) {
		carteCitita.deserializareBinara(finBinar);
		if (!finBinar) break;
		carteCitita.afisare();
	}
	finBinar.close();
}
