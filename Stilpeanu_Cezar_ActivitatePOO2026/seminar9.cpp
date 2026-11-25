#include <iostream>
#include <iomanip>
#include <fstream>

/*
int& ref1 = 50;       // ❌ Compile Error: Non-const lvalue ref cannot bind to rvalue 50
const int& ref2 = 50; // ✅ Valid: Creates temporary, lifetime extended, read-only
int&& ref3 = 50;      // ✅ Valid: Creates temporary, lifetime extended, modifiable (rv = 100;)
*/

// https://stackoverflow.com/a/13018191 - din obisnuinta pt atribute private

class CPrajitura {
private:
	const int m_id;
	static int contor;

	char* m_denumire;
	float m_pret;

	int m_cantitate;
	bool m_de_post;

	int m_nr_ingrediente;
	std::string* m_ingrediente;

public:
	friend class CStudent;

	// ==============constructors & destructor==============
	CPrajitura() : m_id(contor++) {
		m_denumire = new char[strlen("Tiramisu") + 1];
		strcpy_s(m_denumire, 9, "Tiramisu");

		m_pret = 15.f;
		m_cantitate = 250;

		m_de_post = true;

		m_nr_ingrediente = 3;
		m_ingrediente = new std::string[m_nr_ingrediente];

		m_ingrediente[0] = "piscoturi";
		m_ingrediente[1] = "vanilie";
		m_ingrediente[2] = "cafea";
	}

	CPrajitura(const char* denumire, float pret) : m_id(contor++) {
		m_denumire = new char[strlen(denumire) + 1];
		strcpy_s(m_denumire, strlen(denumire) + 1, denumire);

		m_pret = pret;
		m_cantitate = 250;

		m_de_post = true;

		m_nr_ingrediente = 3;
		m_ingrediente = new std::string[m_nr_ingrediente];

		m_ingrediente[0] = "piscoturi";
		m_ingrediente[1] = "vanilie";
		m_ingrediente[2] = "cafea";
	}

	CPrajitura(
		const char* denumire, float pret, int cantitate,
		bool de_post, int nr_ingrediente, const std::string* ingrediente
	) : m_id(contor++)
	{
		m_denumire = new char[strlen(denumire) + 1];
		strcpy_s(m_denumire, strlen(denumire) + 1, denumire);

		m_pret = pret;
		m_cantitate = cantitate;

		m_de_post = de_post;
		m_nr_ingrediente = nr_ingrediente;

		m_ingrediente = new std::string[m_nr_ingrediente];
		for (int i = 0; i < m_nr_ingrediente; i++)
			m_ingrediente[i] = ingrediente[i];
	}

	CPrajitura(const CPrajitura& p) : m_id(contor++) {
		this->m_denumire = new char[strlen(p.m_denumire) + 1];
		strcpy_s(this->m_denumire, strlen(p.m_denumire) + 1, p.m_denumire);

		this->m_pret = p.m_pret;
		this->m_cantitate = p.m_cantitate;

		this->m_de_post = p.m_de_post;

		this->m_nr_ingrediente = p.m_nr_ingrediente;
		this->m_ingrediente = new std::string[m_nr_ingrediente];

		for (int i = 0; i < this->m_nr_ingrediente; i++)
			this->m_ingrediente[i] = p.m_ingrediente[i];
	}

	CPrajitura(CPrajitura&& p) noexcept : m_id(p.m_id) {
		this->m_denumire = p.m_denumire;
		p.m_denumire = nullptr;

		this->m_pret = p.m_pret;
		this->m_cantitate = p.m_cantitate;

		this->m_de_post = p.m_de_post;
		this->m_nr_ingrediente = p.m_nr_ingrediente;

		this->m_ingrediente = p.m_ingrediente;

		p.m_ingrediente = nullptr;
		p.m_nr_ingrediente = 0;
	}

	~CPrajitura();
	// ==============constructors & destructor==============

	// ==============operator overloading==============

	CPrajitura& operator=(const CPrajitura& p) {
		if (this == &p)
			return *this; // returnam devreme ca sa nu indentez tot blocul de cod

		if (this->m_denumire != NULL)
			delete[] this->m_denumire;

		if (this->m_ingrediente != NULL)
			delete[] this->m_ingrediente;

		this->m_denumire = new char[strlen(p.m_denumire) + 1];
		strcpy_s(this->m_denumire, strlen(p.m_denumire) + 1, p.m_denumire);

		this->m_pret = p.m_pret;
		this->m_cantitate = p.m_cantitate;

		this->m_de_post = p.m_de_post;

		this->m_nr_ingrediente = p.m_nr_ingrediente;
		this->m_ingrediente = new std::string[m_nr_ingrediente];

		for (int i = 0; i < this->m_nr_ingrediente; i++)
			this->m_ingrediente[i] = p.m_ingrediente[i];

		return *this;
	}

	CPrajitura& operator=(CPrajitura&& p) noexcept {
		if (this == &p)
			return *this;

		if (this->m_denumire != NULL)
			delete[] this->m_denumire;

		if (this->m_ingrediente != NULL)
			delete[] this->m_ingrediente;

		this->m_denumire = p.m_denumire;
		p.m_denumire = nullptr;

		this->m_pret = p.m_pret;
		this->m_cantitate = p.m_cantitate;

		this->m_de_post = p.m_de_post;

		this->m_nr_ingrediente = p.m_nr_ingrediente;
		this->m_ingrediente = p.m_ingrediente;

		p.m_nr_ingrediente = 0;
		p.m_ingrediente = nullptr;

		return *this;
	}

	CPrajitura operator+(const CPrajitura& p) {
		CPrajitura result = *this;

		result.m_pret += p.m_pret;
		result.m_cantitate += p.m_cantitate;

		return result;
	}

	std::string& operator[](int i) {
		if (i >= 0 && i < m_nr_ingrediente)
			return m_ingrediente[i];
	}

	explicit operator float() {
		return m_pret;
	}

	explicit operator int() {
		return m_cantitate;
	}

	float operator()() {
		return costMediuGram();
	}

	float operator()(float tva) {
		return (m_pret + (tva * m_pret)) / (m_cantitate * 1.0f);
	}

	float operator()(int discount) {
		return (m_pret - (discount / 100.0f) * m_pret) / (m_cantitate * 1.0f);
	}

	bool operator==(CPrajitura p) {
		if (strcmp(m_denumire, p.m_denumire) != 0)
			return false;

		if (m_cantitate != p.m_cantitate)
			return false;

		if (m_de_post != p.m_de_post)
			return false;

		if (m_nr_ingrediente != p.m_nr_ingrediente)
			return false;

		return true;
	}

	CPrajitura& operator-= (const CPrajitura& p) {
		if (m_pret > p.m_pret)
			m_pret -= p.m_pret;
		else
			m_pret = 0;

		return *this;
	}

	CPrajitura operator+=(std::string ingredient) {
		std::string* temp = new std::string[m_nr_ingrediente + 1];

		for (int i = 0; i < m_nr_ingrediente; i++)
			temp[i] = m_ingrediente[i];

		temp[m_nr_ingrediente] = ingredient;

		delete[] m_ingrediente;
		m_ingrediente = temp;

		m_nr_ingrediente++;

		return *this;
	}

	friend std::ostream& operator<<(std::ostream& os, const CPrajitura& p) {
		os << p.m_id << ' ' <<
			p.m_denumire << ' ' <<
			p.m_pret << ' ' <<
			p.m_cantitate << ' ' <<
			(p.m_de_post ? "DA" : "NU") << ' ' <<
			p.m_nr_ingrediente << '\n';

		for (int i = 0; i < p.m_nr_ingrediente; ++i)
			os << p.m_ingrediente[i] << ' ';

		os << '\n';

		return os;
	}

	friend std::istream& operator>>(std::istream& is, CPrajitura& p) {
		char ddenumire[256];
		is >> ddenumire;

		if (p.m_denumire != NULL)
			delete[] p.m_denumire;

		p.m_denumire = new char[strlen(ddenumire) + 1];
		strcpy_s(p.m_denumire, strlen(ddenumire) + 1, ddenumire);

		is >> p.m_pret >> p.m_cantitate >> p.m_de_post >> p.m_nr_ingrediente;

		if (p.m_ingrediente != NULL)
			delete[] p.m_ingrediente;

		p.m_ingrediente = new std::string[p.m_nr_ingrediente];

		for (int i = 0; i < p.m_nr_ingrediente; i++)
			is >> p.m_ingrediente[i];

		return is;
	}

	friend std::ofstream& operator<<(std::ofstream& of, const CPrajitura& p) {
		of << p.m_id << ' ' <<
			p.m_denumire << ' ' <<
			p.m_pret << ' ' <<
			p.m_cantitate << ' ' <<
			p.m_de_post << ' ' <<
			p.m_nr_ingrediente << '\n';

		for (int i = 0; i < p.m_nr_ingrediente; ++i)
			of << p.m_ingrediente[i] << ' ';

		of << '\n';

		return of;
	}

	friend std::ifstream& operator>>(std::ifstream& in, CPrajitura& p) {
		char ddenumire[256];
		in >> ddenumire;

		if (p.m_denumire != NULL)
			delete[] p.m_denumire;


		p.m_denumire = new char[strlen(ddenumire) + 1];
		strcpy_s(p.m_denumire, strlen(ddenumire) + 1, ddenumire);

		in >> p.m_pret >> p.m_cantitate >> p.m_de_post >> p.m_nr_ingrediente;

		if (p.m_ingrediente != NULL)
			delete[] p.m_ingrediente;

		p.m_ingrediente = new std::string[p.m_nr_ingrediente];

		for (int i = 0; i < p.m_nr_ingrediente; i++)
			in >> p.m_ingrediente[i];

		return in;
	}

	friend bool writeToBinary(std::fstream& bin, const CPrajitura& p) {
		bin.write((char*)&p.m_id, sizeof(int));

		int den_len = strlen(p.m_denumire);
		bin.write((char*)&den_len, sizeof(int));

		bin.write(p.m_denumire, den_len + 1);

		bin.write((char*)&p.m_pret, sizeof(float));
		bin.write((char*)&p.m_cantitate, sizeof(int));

		bin.write((char*)&p.m_de_post, sizeof(bool));
		bin.write((char*)&p.m_nr_ingrediente, sizeof(int));

		for (int i = 0; i < p.m_nr_ingrediente; i++) {
			int ing_len = p.m_ingrediente[i].length();
			bin.write((char*)&ing_len, sizeof(int));

			char ing[64];
			strcpy_s(ing, ing_len + 1, p.m_ingrediente[i].c_str());
			bin.write((char*)&ing, ing_len + 1);
		}

		bin.seekg(0, bin.end);
		long size_written = bin.tellg();

		long size_to_write = sizeof(int) + sizeof(int) + (strlen(p.m_denumire) + 1) + sizeof(float) + sizeof(int) + sizeof(bool) + sizeof(int);
		for (int i = 0; i < p.m_nr_ingrediente; i++)
			size_to_write += sizeof(int) + (p.m_ingrediente[i].length() + 1);

		return bin.good() && (size_to_write == size_written);
	}
	
	friend void readFromBinary(std::fstream& rbin, CPrajitura& p) {
		rbin.seekg(0, rbin.end);
		long size = rbin.tellg();
		rbin.seekg(sizeof(int), 0); // sarim peste ID

		if (p.m_denumire != NULL)
			delete[] p.m_denumire;

		if (p.m_ingrediente != NULL)
			delete[] p.m_ingrediente;

		int den_len;
		rbin.read((char*)&den_len, sizeof(int));

		p.m_denumire = new char[den_len + 1];
		rbin.read(p.m_denumire, den_len + 1);

		rbin.read((char*)&p.m_pret, sizeof(float));
		rbin.read((char*)&p.m_cantitate, sizeof(int));

		rbin.read((char*)&p.m_de_post, sizeof(bool));
		rbin.read((char*)&p.m_nr_ingrediente, sizeof(int));

		p.m_ingrediente = new std::string[p.m_nr_ingrediente];
		
		for (int i = 0; i < p.m_nr_ingrediente; i++) {
			int ing_len;
			rbin.read((char*)&ing_len, sizeof(int));

			char ing[64];
			rbin.read((char*)&ing, ing_len + 1);

			p.m_ingrediente[i] = ing;
		}
	}
	// ==============operator overloading==============

	// ==============methods==============
	float costMediuGram() {
		if (m_cantitate == 0)
			return 0;

		return m_pret / (m_cantitate * 1.0f);
	}

	void modificaDenumire(const char* denumire) {
		if (m_denumire != NULL)
			delete[] m_denumire;

		m_denumire = new char[strlen(denumire) + 1];
		strcpy_s(m_denumire, strlen(denumire) + 1, denumire);
	}
	// ==============methods==============

	// ==============getters==============
	static int getContor() {
		return contor;
	}

	int getID() const {
		return m_id;
	}

	int getCantitate() const {
		return m_cantitate;
	}

	int getNrIngrediente() const {
		return m_nr_ingrediente;
	}

	float getPret() const {
		return m_pret;
	}

	const char* getDenumire() const { return m_denumire; }
	// ==============getters==============

	// ==============setters==============
	void setCantitate(int cantitate) {
		m_cantitate = cantitate;
	}
	// ==============setters==============
};

CPrajitura::~CPrajitura() {
	if (this->m_denumire != NULL)
		delete[] this->m_denumire;

	if (this->m_ingrediente != NULL)
		delete[] this->m_ingrediente;
}

int calculeazaCantitateTotala(CPrajitura* prajituri, int nr_prajituri) {
	int cantitate = 0;

	for (int p = 0; p < nr_prajituri; p++)
		cantitate += prajituri[p].getCantitate();

	return cantitate;
}

float calculeazaPretPerIngrediente(CPrajitura p) {
	if (p.getNrIngrediente() != 0)
		return p.getPret() / p.getNrIngrediente();

	return 0;
}

int CPrajitura::contor = 100;

class CStudent {
private:
	std::string m_nume;
	CPrajitura m_prajitura; // a apelat deja constructorul implicit

public:
	CStudent() : m_nume("popescu ion") {};

	CStudent(std::string nume, CPrajitura prajitura) {
		m_nume = nume;
		m_prajitura = prajitura;
	}

	const std::string& getNume() const { return m_nume; }
	const CPrajitura& getPrajitura() const { return m_prajitura; }

	void setNume(const std::string& nume) { m_nume = nume; }

	void setPrajitura(const CPrajitura& prajitura) { m_prajitura = prajitura; }
	void setPrajitura(CPrajitura&& prajitura) { m_prajitura = std::move(prajitura); }

	float calculeazaNrTotalCalorii(float calorii_per_gram) {
		float nr_total = calorii_per_gram * (m_prajitura.getCantitate() * 1.0f);
		return nr_total;
	}

	void afiseazaMasa() {
		std::cout << "studentul " << m_nume << " mananca " << m_prajitura.getDenumire() << '\n';
	}

	friend std::ostream& operator<<(std::ostream& os, const CStudent& s) {
		os << s.m_nume << '\n' << s.m_prajitura << '\n';
		return os;
	}
};

class CPrajituraFaraZahar : public CPrajitura {
private:
	float m_kcal;
	bool m_raw_vegan;

public:
	CPrajituraFaraZahar() : CPrajitura("Prajitura fara zahar", 10) {
		m_kcal = 150;
		m_raw_vegan = true;
	}

	CPrajituraFaraZahar(float kcal, bool raw_vegan) : CPrajitura() {
		m_kcal = kcal;
		m_raw_vegan = raw_vegan;
	}

	CPrajituraFaraZahar(
		float kcal,
		bool raw_vegan,
		const char* denumire,
		float pret,
		int cantitate,
		bool de_post,
		int nr_ingrediente,
		const std::string* ingrediente
	) : CPrajitura(denumire, pret, cantitate, de_post, nr_ingrediente, ingrediente)
	{
		m_kcal = kcal;
		m_raw_vegan = raw_vegan;
	}

	CPrajituraFaraZahar(const CPrajituraFaraZahar& pfz) : CPrajitura(pfz) {
		m_kcal = pfz.m_kcal;
		m_raw_vegan = pfz.m_raw_vegan;
	}

	CPrajituraFaraZahar operator=(const CPrajituraFaraZahar& pfz) {
		if (this == &pfz)
			return *this;

		(CPrajitura)*this = (CPrajitura)pfz;

		m_kcal = pfz.m_kcal;
		m_raw_vegan = pfz.m_raw_vegan;

		return *this;
	}

	CPrajituraFaraZahar operator=(const CPrajitura& p) {
		(CPrajitura)*this = (CPrajitura)p;

		m_kcal = 0;
		m_raw_vegan = 0;

		return *this;
	}

	friend std::ostream& operator<<(std::ostream& os, const CPrajituraFaraZahar& pfz) {
		os << (CPrajitura)pfz;

		os << pfz.m_kcal << ' ' << pfz.m_raw_vegan << '\n';

		return os;
	}

	friend std::istream& operator>>(std::istream& is, CPrajituraFaraZahar& pfz) {
		CPrajitura temp;
		is >> temp;

		pfz = temp;
		is >> pfz.m_kcal >> pfz.m_raw_vegan;

		return is;
	}

	~CPrajituraFaraZahar() {}
};

int main() {
	//std::ofstream out("prajituri.out", std::ios::ate);
	//CPrajitura p;
	//out << p;

	//std::ifstream in("prajituri.in", std::ios::app);
	//CPrajitura p1;
	//in >> p1;

	//std::cout << p1;

	//std::fstream bin("prajituri.dat", std::ios::out | std::ios::binary | std::ios::trunc);
	//bool write_status = writeToBinary(bin, p);
	//std::cout << write_status << '\n';

	std::fstream rbin("prajituri.dat", std::ios::in | std::ios::binary);
	rbin.seekg(rbin.beg);

	CPrajitura copy_of_p;
	readFromBinary(rbin, copy_of_p);

	std::cout << copy_of_p;
}