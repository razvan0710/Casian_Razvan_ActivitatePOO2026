#include<iostream>
#include<string>
#include<vector>
#include<list>
#include<set>
#include<map>
#include<stack>

using namespace std;

class Carte {
private:
	int id;
	string titlu;
	float pret;
public:
	Carte(int id = 0, string titlu = "N/A", float pret = 0) : id(id), titlu(titlu), pret(pret) {}

	void afisare() const {
		cout << endl << "Id: " << this->id << ", Titlu: " << this->titlu << ", Pret: " << this->pret;
	}

	bool operator<(const Carte& c) const {
		return this->pret < c.pret;
	}
};

void main() {
	Carte c1(1, "Ion", 25);
	Carte c2(2, "Morometii", 35);
	Carte c3(3, "Enigma Otiliei", 40);

	cout << "\n======= vector ======\n";
	vector<int> v;
	v.push_back(10);
	v.push_back(20);
	v.push_back(30);

	for (unsigned int i = 0; i < v.size(); i++) {
		cout << v.at(i) << " ";
	}
	cout << endl;

	v.pop_back();

	for (vector<int>::iterator it = v.begin(); it != v.end(); it++) {
		cout << *it << " ";
	}
	cout << endl;

	cout << "\n======= list ======\n";
	list<double> l;
	l.push_back(10.5);
	l.push_back(20.5);
	l.push_front(30.5);

	for (list<double>::iterator it = l.begin(); it != l.end(); it++) {
		cout << *it << " ";
	}
	cout << endl;

	cout << "\n======= set ======\n";
	set<Carte> s;
	s.insert(c2);
	s.insert(c1);
	s.insert(c3);

	for (Carte c : s) {
		c.afisare();
	}
	cout << endl;

	cout << "\n======= map ======\n";
	map<int, string> m;
	m.insert(make_pair(504, "Popescu"));
	m.insert(pair<int, string>(310, "Ionescu"));

	cout << endl << m[504] << endl;

	cout << "\n======= stack ======\n";
	stack<int> st;
	st.push(10);
	st.push(20);
	st.push(30);

	while (!st.empty()) {
		cout << st.top() << endl;
		st.pop();
	}
}
