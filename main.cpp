#include <iostream>
#include <fstream>
#include <vector>
#include <string>

using namespace std;


string laLitereMici(string s) {
    for (int i = 0; i < (int)s.length(); i++) {
        if (s[i] >= 'A' && s[i] <= 'Z') {
            s[i] = s[i] + 32;
        }
    }
    return s;
}


class Bilet {
protected:
    int id, sala;
    string film, loc;
    float pretBaza;
    static int nrTotalBilete;

public:
    Bilet() {
        this->id = 0;
        this->film = "Necunoscut";
        this->sala = 1;
        this->loc = "A1";
        this->pretBaza = 20;
        nrTotalBilete++;
    }

    Bilet(int id, string film, int sala, string loc, float pretBaza) {
        this->id = id;
        this->film = film;
        if (sala > 0) this->sala = sala;
        else this->sala = 1;
        this->loc = loc;
        if (pretBaza > 0) this->pretBaza = pretBaza;
        else this->pretBaza = 20;
        nrTotalBilete++;
    }

    Bilet(const Bilet &b) {
        this->id = b.id;
        this->film = b.film + " (copie)";
        this->sala = b.sala;
        this->loc = b.loc;
        this->pretBaza = b.pretBaza;
        nrTotalBilete++;
    }

    virtual ~Bilet() {
        cout << "Bilet sters din memorie: ID " << id << " (" << film << ")\n";
    }

    static int getNrTotalBilete() {
        return nrTotalBilete;
    }

    int getId() { return this->id; }
    int getSala() { return this->sala; }
    string getFilm() { return this->film; }
    string getLoc() { return this->loc; }
    float getPretBaza() { return this->pretBaza; }

    void setFilm(string film) {
        if (film != "") this->film = film;
        else cout << "Eroare: Numele filmului nu poate fi gol!\n";
    }

    void setSala(int sala) {
        if (sala > 0) this->sala = sala;
        else cout << "Eroare: Sala trebuie sa fie pozitiva!\n";
    }

    void setLoc(string loc) {
        if (loc != "") this->loc = loc;
        else cout << "Eroare: Locul nu poate fi gol!\n";
    }

    void setPretBaza(float pret) {
        if (pret > 0) this->pretBaza = pret;
        else cout << "Eroare: Pretul trebuie sa fie pozitiv!\n";
    }

    void aplicaDiscount(float procent) {
        if (procent > 0 && procent < 100) {
            this->pretBaza = this->pretBaza - this->pretBaza * (procent / 100);
        } else {
            cout << "Eroare: Procent invalid!\n";
        }
    }

    void aplicaDiscount(float procent, string motiv) {
        if (procent > 0 && procent < 100) {
            this->pretBaza = this->pretBaza - this->pretBaza * (procent / 100);
            cout << "Discount de " << procent << "% aplicat (" << motiv << ").\n";
        } else {
            cout << "Eroare: Procent invalid!\n";
        }
    }

    virtual float calculeazaPretFinal() {
        return this->pretBaza;
    }

    virtual string getTip() {
        return "Bilet";
    }

    virtual void afiseaza() {
        cout << "[ID: " << id << "] " << film
             << " | Sala " << sala << ", Loc " << loc
             << " | Pret baza: " << pretBaza << " lei";
    }

    virtual void scrieInRaport(ofstream &g) {
        g << getTip() << " | ID: " << id << " | Film: " << film
          << " | Sala: " << sala << " | Loc: " << loc
          << " | Pret final: " << calculeazaPretFinal() << " lei";
    }
};

int Bilet::nrTotalBilete = 0;

class BiletStandard : public Bilet {
private:
    bool areReducereStudent;

public:
    BiletStandard() : Bilet() {
        this->areReducereStudent = false;
    }

    BiletStandard(int id, string film, int sala, string loc, float pretBaza, bool areReducereStudent)
        : Bilet(id, film, sala, loc, pretBaza) {
        this->areReducereStudent = areReducereStudent;
    }

    bool getAreReducereStudent() { return this->areReducereStudent; }
    void setAreReducereStudent(bool val) { this->areReducereStudent = val; }

    string getTip() override {
        return "Standard";
    }

    float calculeazaPretFinal() override {
        if (areReducereStudent)
            return this->pretBaza * 0.8; // reducere 20%
        return this->pretBaza;
    }

    void afiseaza() override {
        Bilet::afiseaza();
        cout << " | Tip: Standard | Student: ";
        if (areReducereStudent) cout << "DA (-20%)";
        else cout << "NU";
        cout << " | Pret FINAL: " << calculeazaPretFinal() << " lei\n";
    }

    void scrieInRaport(ofstream &g) override {
        Bilet::scrieInRaport(g);
        g << " | Student: ";
        if (areReducereStudent) g << "DA\n";
        else g << "NU\n";
    }

    ~BiletStandard() {
        cout << "  -> (BiletStandard distrus)\n";
    }
};


class BiletVIP : public Bilet {
private:
    bool includePopcorn;
    float taxaVIP;

public:
    BiletVIP() : Bilet() {
        this->includePopcorn = true;
        this->taxaVIP = 15;
    }

    BiletVIP(int id, string film, int sala, string loc, float pretBaza, bool includePopcorn, float taxaVIP)
        : Bilet(id, film, sala, loc, pretBaza) {
        this->includePopcorn = includePopcorn;
        if (taxaVIP >= 0) this->taxaVIP = taxaVIP;
        else this->taxaVIP = 15;
    }

    bool getIncludePopcorn() { return this->includePopcorn; }
    void setIncludePopcorn(bool val) { this->includePopcorn = val; }

    float getTaxaVIP() { return this->taxaVIP; }
    void setTaxaVIP(float taxa) {
        if (taxa >= 0) this->taxaVIP = taxa;
        else cout << "Eroare: Taxa VIP nu poate fi negativa!\n";
    }

    string getTip() override {
        return "VIP";
    }

    float calculeazaPretFinal() override {
        float extra = this->taxaVIP;
        if (includePopcorn) extra = extra + 10;
        return this->pretBaza + extra;
    }

    void afiseaza() override {
        Bilet::afiseaza();
        cout << " | Tip: VIP | Popcorn: ";
        if (includePopcorn) cout << "DA (+10 lei)";
        else cout << "NU";
        cout << " | Taxa VIP: +" << taxaVIP << " lei"
             << " | Pret FINAL: " << calculeazaPretFinal() << " lei\n";
    }

    void scrieInRaport(ofstream &g) override {
        Bilet::scrieInRaport(g);
        g << " | Popcorn: ";
        if (includePopcorn) g << "DA";
        else g << "NU";
        g << " | Taxa VIP: " << taxaVIP << " lei\n";
    }

    ~BiletVIP() {
        cout << "  -> (BiletVIP distrus)\n";
    }
};


class Cinema {
private:
    string numeCinema;
    vector<Bilet*> bilete;

public:
    Cinema(string numeCinema) {
        this->numeCinema = numeCinema;
    }

    ~Cinema() {
        for (int i = 0; i < (int)bilete.size(); i++) {
            delete bilete[i];
        }
        bilete.clear();
        cout << "\nCinema inchis: " << numeCinema << ". Memoria a fost eliberata.\n";
    }

    void adaugaBilet(Bilet* b) {
        bilete.push_back(b);
    }

    void incarcaDinFisier(string numeFisier) {
        ifstream f(numeFisier);
        if (!f.is_open()) {
            cout << "ATENTIE: Fisierul '" << numeFisier << "' nu a fost gasit!\n";
            return;
        }

        string tip;
        while (f >> tip) {
            int id, sala;
            string film, loc;
            float pret;

            f >> id;
            f.ignore();
            getline(f, film);
            f >> sala >> loc >> pret;

            if (tip == "STANDARD") {
                int student;
                f >> student;
                adaugaBilet(new BiletStandard(id, film, sala, loc, pret, student == 1));
            } else if (tip == "VIP") {
                int popcorn;
                float taxa;
                f >> popcorn >> taxa;
                adaugaBilet(new BiletVIP(id, film, sala, loc, pret, popcorn == 1, taxa));
            }
        }
        f.close();
        cout << "Au fost incarcate " << bilete.size() << " bilete din '" << numeFisier << "'.\n";
    }

    void afiseazaToate() {
        if (bilete.empty()) {
            cout << "Nu exista bilete in sistem.\n";
            return;
        }
        cout << "\n--- Lista biletelor la " << numeCinema << " ---\n";
        for (int i = 0; i < (int)bilete.size(); i++) {
            bilete[i]->afiseaza();
        }
    }

    void cautaDupaFilm(string cuvant) {
        string cuvantMic = laLitereMici(cuvant);
        bool gasit = false;

        cout << "\n--- Rezultate cautare pentru \"" << cuvant << "\" ---\n";
        for (int i = 0; i < (int)bilete.size(); i++) {
            string titluMic = laLitereMici(bilete[i]->getFilm());
            if (titluMic.find(cuvantMic) != string::npos) {
                bilete[i]->afiseaza();
                gasit = true;
            }
        }
        if (!gasit) {
            cout << "Nu a fost gasit niciun bilet pentru \"" << cuvant << "\".\n";
        }
    }

    void modificaPret(int id, float pretNou) {
        for (int i = 0; i < (int)bilete.size(); i++) {
            if (bilete[i]->getId() == id) {
                bilete[i]->setPretBaza(pretNou);
                cout << "Pret actualizat pentru biletul cu ID " << id << ".\n";
                return;
            }
        }
        cout << "Eroare: Nu exista niciun bilet cu ID-ul " << id << ".\n";
    }

    void stergeBilet(int id) {
        for (int i = 0; i < (int)bilete.size(); i++) {
            if (bilete[i]->getId() == id) {
                delete bilete[i];
                bilete.erase(bilete.begin() + i);
                cout << "Biletul cu ID " << id << " a fost sters.\n";
                return;
            }
        }
        cout << "Eroare: Nu exista niciun bilet cu ID-ul " << id << ".\n";
    }

    void afiseazaStatistici() {
        if (bilete.empty()) {
            cout << "Nu exista bilete pentru statistici.\n";
            return;
        }

        float suma = 0;
        Bilet* celMaiScump = bilete[0];

        for (int i = 0; i < (int)bilete.size(); i++) {
            float pret = bilete[i]->calculeazaPretFinal();
            suma = suma + pret;
            if (pret > celMaiScump->calculeazaPretFinal()) {
                celMaiScump = bilete[i];
            }
        }

        cout << "\n--- STATISTICI CINEMA ---\n";
        cout << "Numar bilete active: " << bilete.size() << "\n";
        cout << "Total obiecte Bilet create vreodata (static): " << Bilet::getNrTotalBilete() << "\n";
        cout << "Incasari totale estimate: " << suma << " lei\n";
        cout << "Pret mediu per bilet: " << suma / bilete.size() << " lei\n";
        cout << "Cel mai scump bilet: ";
        celMaiScump->afiseaza();
    }

    void salveazaRaport(string numeFisier) {
        ofstream g(numeFisier);
        if (!g.is_open()) {
            cout << "Eroare la crearea fisierului '" << numeFisier << "'!\n";
            return;
        }
        cout << "Scriu in fisierul: " << numeFisier << " (" << bilete.size() << " bilete)...\n";
        g << "=== RAPORT " << numeCinema << " ===\n";
        g << "Numar bilete: " << bilete.size() << "\n\n";
        float total = 0;
        for (int i = 0; i < (int)bilete.size(); i++) {
            bilete[i]->scrieInRaport(g);
            total = total + bilete[i]->calculeazaPretFinal();
        }
        g << "\nTotal incasari: " << total << " lei\n";
        g.close();
        cout << "Raport salvat cu succes in '" << numeFisier << "'!\n";
    }
};


int main() {
    Cinema cinema("Cinema City Suceava");
    cinema.incarcaDinFisier("date.in.txt");

    int optiune;
    do {
        cout << "\n========== MENIU CINEMA ==========\n";
        cout << "1. Afiseaza toate biletele\n";
        cout << "2. Adauga bilet nou\n";
        cout << "3. Cauta bilet dupa numele filmului\n";
        cout << "4. Modifica pretul de baza al unui bilet\n";
        cout << "5. Sterge un bilet dupa ID\n";
        cout << "6. Afiseaza statistici\n";
        cout << "7. Salveaza raport in raport.out.txt\n";
        cout << "0. Iesire\n";
        cout << "Alege optiunea: ";

        if (!(cin >> optiune)) {
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "Optiune invalida! Introdu un numar intre 0 si 7.\n";
            optiune = -1;
            continue;
        }

        switch (optiune) {
            case 1:
                cinema.afiseazaToate();
                break;

            case 2: {
                int tip, id, sala;
                string film, loc;
                float pret;

                cout << "Tip bilet (1 = Standard, 2 = VIP): ";
                cin >> tip;
                if (tip != 1 && tip != 2) {
                    cout << "Tip invalid!\n";
                    break;
                }

                cout << "ID bilet: "; cin >> id;
                cin.ignore();
                cout << "Nume film: "; getline(cin, film);
                cout << "Sala: "; cin >> sala;
                cout << "Loc (ex: B5): "; cin >> loc;
                cout << "Pret de baza: "; cin >> pret;

                if (tip == 1) {
                    int stud;
                    cout << "Are reducere student? (1 = DA, 0 = NU): "; cin >> stud;
                    cinema.adaugaBilet(new BiletStandard(id, film, sala, loc, pret, stud == 1));
                } else {
                    int pop;
                    float taxa;
                    cout << "Include popcorn? (1 = DA, 0 = NU): "; cin >> pop;
                    cout << "Taxa VIP (lei): "; cin >> taxa;
                    cinema.adaugaBilet(new BiletVIP(id, film, sala, loc, pret, pop == 1, taxa));
                }
                cout << "Bilet adaugat!\n";
                break;
            }

            case 3: {
                string cautat;
                cin.ignore();
                cout << "Introdu numele (sau o parte din numele) filmului: ";
                getline(cin, cautat);
                cinema.cautaDupaFilm(cautat);
                break;
            }

            case 4: {
                int id;
                float pretNou;
                cout << "ID bilet de modificat: "; cin >> id;
                cout << "Pret nou de baza: "; cin >> pretNou;
                cinema.modificaPret(id, pretNou);
                break;
            }

            case 5: {
                int id;
                cout << "ID bilet de sters: "; cin >> id;
                cinema.stergeBilet(id);
                break;
            }

            case 6:
                cinema.afiseazaStatistici();
                break;

            case 7:
                cinema.salveazaRaport("raport.out.txt");
                break;

            case 0:
                cout << "La revedere!\n";
                break;
            default:
                cout << "Optiune inexistenta! Alege intre 0 si 7.\n";
        }
    } while (optiune != 0);

    return 0;
}
