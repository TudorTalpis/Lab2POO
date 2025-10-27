#include <iostream>
#include <string>
#include <iomanip>
#include <algorithm>
#include <limits>
#include <map>
using namespace std;

// Function prototype for clearInputBuffer
void clearInputBuffer();

string toLowerCase(string s) {
    transform(s.begin(), s.end(), s.begin(), ::tolower);
    return s;
}

class Product {
private:
    string nume;
    float pret;
    int cantitate;

public:
    Product() : nume(""), pret(0.0f), cantitate(0) {}

    Product(string n, float p, int c) : nume(n), pret(p), cantitate(c) {}

    Product(const Product& other) {
        nume = other.nume;
        pret = other.pret;
        cantitate = other.cantitate;
    }

    ~Product() {}

    string getNume() const { return nume; }
    float getPret() const { return pret; }
    int getCantitate() const { return cantitate; }

    void setCantitate(int c) { cantitate = c; }
    void setPret(float p) { pret = p; }

    void afiseaza() const {
        cout << nume << " - " << fixed << setprecision(2)
             << pret << " LEI (Stoc: " << cantitate << ")\n";
    }
};

struct CartItem {
    int productIndex;
    int cantitate;
};

class Cart {
private:
    CartItem* items;
    int numarItems;
    int capacitate;

public:
    Cart() : numarItems(0), capacitate(50) {
        items = new CartItem[capacitate];
    }

    Cart(const Cart& other) : numarItems(other.numarItems), capacitate(other.capacitate) {
        items = new CartItem[capacitate];
        for(int i = 0; i < numarItems; i++) {
            items[i] = other.items[i];
        }
    }

    ~Cart() {
        delete[] items;
    }

    bool adauga(int productIndex, int cantitate) {
        for(int i = 0; i < numarItems; i++) {
            if(items[i].productIndex == productIndex) {
                items[i].cantitate += cantitate;
                return true;
            }
        }

        if(numarItems >= capacitate) {
            return false;
        }

        items[numarItems].productIndex = productIndex;
        items[numarItems].cantitate = cantitate;
        numarItems++;
        return true;
    }

    void goleste() {
        numarItems = 0;
    }

    int getNumarItems() const { return numarItems; }
    CartItem getItem(int index) const { return items[index]; }
};

class Promotion {
protected:
    string nume;

public:
    Promotion(string n) : nume(n) {}
    virtual ~Promotion() {}

    virtual float aplicaPromotie(float pretInitial) = 0;
    virtual void afiseazaDetalii() = 0;
    string getNume() const { return nume; }
};

class ReducereProcentuala : public Promotion {
private:
    float procent;
    string* produseEligibile;
    int numarProduse;

public:
    ReducereProcentuala(string n, float p, string produse[], int nr)
        : Promotion(n), procent(p), numarProduse(nr) {
        produseEligibile = new string[numarProduse];
        for(int i = 0; i < numarProduse; i++) {
            produseEligibile[i] = produse[i];
        }
    }

    ~ReducereProcentuala() {
        delete[] produseEligibile;
    }

    bool esteEligibil(string numeProdus) {
        for(int i = 0; i < numarProduse; i++) {
            if(produseEligibile[i] == numeProdus) return true;
        }
        return false;
    }

    float aplicaPromotie(float pretInitial) override {
        return pretInitial * (1 - procent / 100.0f);
    }

    void afiseazaDetalii() override {
        cout << nume << " - Reducere " << procent << "%\n";
        cout << "  Produse eligibile: ";
        for(int i = 0; i < numarProduse; i++) {
            cout << produseEligibile[i];
            if(i < numarProduse - 1) cout << ", ";
        }
        cout << "\n";
    }

    float getProcent() const { return procent; }
};

class BOGO : public Promotion {
private:
    string* produseEligibile;
    int numarProduse;

public:
    BOGO(string n, string produse[], int nr)
        : Promotion(n), numarProduse(nr) {
        produseEligibile = new string[numarProduse];
        for(int i = 0; i < numarProduse; i++) {
            produseEligibile[i] = produse[i];
        }
    }

    ~BOGO() {
        delete[] produseEligibile;
    }

    bool esteEligibil(string numeProdus) {
        for(int i = 0; i < numarProduse; i++) {
            if(produseEligibile[i] == numeProdus) return true;
        }
        return false;
    }

    float aplicaPromotie(float pretInitial) override {
        return pretInitial * 0.5f;
    }

    void afiseazaDetalii() override {
        cout << nume << " - Cumperi 1, primesti 1 GRATIS!\n";
        cout << "  Produse eligibile: ";
        for(int i = 0; i < numarProduse; i++) {
            cout << produseEligibile[i];
            if(i < numarProduse - 1) cout << ", ";
        }
        cout << "\n";
    }
};

class PachetPromotional : public Promotion {
private:
    string produs1, produs2;
    float pretPachet;

public:
    PachetPromotional(string n, string p1, string p2, float pret)
        : Promotion(n), produs1(p1), produs2(p2), pretPachet(pret) {}

    ~PachetPromotional() {}

    bool contine(string numeProdus) {
        return (produs1 == numeProdus || produs2 == numeProdus);
    }

    float aplicaPromotie(float pretInitial) override {
        return pretPachet;
    }

    void afiseazaDetalii() override {
        cout << nume << ": " << produs1 << " + " << produs2
             << " = " << fixed << setprecision(2) << pretPachet << " LEI\n";
    }

    string getProdus1() const { return produs1; }
    string getProdus2() const { return produs2; }
    float getPretPachet() const { return pretPachet; }
};

class Voucher : public Promotion {
private:
    string cod;
    float reducere;
    bool folosit;

public:
    Voucher(string n, string c, float r)
        : Promotion(n), cod(c), reducere(r), folosit(false) {}

    ~Voucher() {}

    bool valideaza(string codIntroduc) {
        return (cod == codIntroduc && !folosit);
    }

    void marcheazaFolosit() { folosit = true; }

    float aplicaPromotie(float pretInitial) override {
        if(!folosit) {
            return pretInitial - reducere;
        }
        return pretInitial;
    }

    void afiseazaDetalii() override {
        cout << "Voucher: " << cod << " - Reducere " << fixed << setprecision(2)
             << reducere << " LEI " << (folosit ? "(FOLOSIT)" : "(DISPONIBIL)") << "\n";
    }

    string getCod() const { return cod; }
    float getReducere() const { return reducere; }
};

class TransportGratuit : public Promotion {
private:
    float pragMinim;

public:
    TransportGratuit(string n, float prag)
        : Promotion(n), pragMinim(prag) {}

    ~TransportGratuit() {}

    bool esteEligibil(float total) {
        return total >= pragMinim;
    }

    float aplicaPromotie(float pretInitial) override {
        return 0.0f;
    }

    void afiseazaDetalii() override {
        cout << nume << " - Pentru comenzi peste " << fixed << setprecision(2)
             << pragMinim << " LEI\n";
    }

    float getPragMinim() const { return pragMinim; }
};

class Store {
private:
    Product* produse;
    int numarProduse;
    Promotion** promotii;
    int numarPromotii;
    PachetPromotional** pachete;
    int numarPachete;
    Voucher** vouchere;
    int numarVouchere;
    Cart* cos;

public:
    Store() : numarProduse(0), numarPromotii(0), numarPachete(0), numarVouchere(0) {
        produse = nullptr;
        promotii = nullptr;
        pachete = nullptr;
        vouchere = nullptr;
        cos = new Cart();
    }

    Store(int nrProduse) : numarProduse(nrProduse) {
        produse = new Product[numarProduse];
        promotii = new Promotion*[20];
        numarPromotii = 0;
        pachete = new PachetPromotional*[10];
        numarPachete = 0;
        vouchere = new Voucher*[10];
        numarVouchere = 0;
        cos = new Cart();
    }

    ~Store() {
        delete[] produse;
        for(int i = 0; i < numarPromotii; i++) {
            delete promotii[i];
        }
        delete[] promotii;
        delete[] pachete;
        delete[] vouchere;
        delete cos;
    }

    void adaugaProdus(int index, string nume, float pret, int cantitate) {
        if(index >= 0 && index < numarProduse) {
            produse[index] = Product(nume, pret, cantitate);
        }
    }

    void adaugaPromotie(Promotion* p) {
        promotii[numarPromotii++] = p;

        PachetPromotional* pachet = dynamic_cast<PachetPromotional*>(p);
        if(pachet) {
            pachete[numarPachete++] = pachet;
        }

        Voucher* voucher = dynamic_cast<Voucher*>(p);
        if(voucher) {
            vouchere[numarVouchere++] = voucher;
        }
    }

    void afiseazaProduse() {
        cout << "\n=== PRODUSE DISPONIBILE ===\n";
        for(int i = 0; i < numarProduse; i++) {
            cout << (i + 1) << ". ";
            produse[i].afiseaza();
        }
    }

    void afiseazaPromotii() {
        cout << "\n=== PROMOTII ACTIVE ===\n";
        for(int i = 0; i < numarPromotii; i++) {
            promotii[i]->afiseazaDetalii();
        }
    }

    int gasesteProdusIndex(string input) {
        bool esteNumar = true;
        for(char c : input) {
            if(!isdigit(c)) {
                esteNumar = false;
                break;
            }
        }

        if(esteNumar && !input.empty()) {
            try {
                int nr = stoi(input);
                if(nr >= 1 && nr <= numarProduse) {
                    return nr - 1;
                }
            } catch(...) {
                esteNumar = false;
            }
        }

        for(int i = 0; i < numarProduse; i++) {
            if(produse[i].getNume() == input) {
                return i;
            }
        }
        return -1;
    }

    void adaugaInCos(string numeProdus, int cantitate) {
        int index = gasesteProdusIndex(numeProdus);
        if(index == -1) {
            cout << "Produs negasit!\n";
            return;
        }

        if(produse[index].getCantitate() < cantitate) {
            cout << "Stoc insuficient! Disponibil: " << produse[index].getCantitate() << "\n";
            return;
        }

        int cantitateInCos = 0;
        for(int i = 0; i < cos->getNumarItems(); i++) {
            CartItem item = cos->getItem(i);
            if(item.productIndex == index) {
                cantitateInCos = item.cantitate;
                break;
            }
        }

        if(cantitateInCos + cantitate > produse[index].getCantitate()) {
            cout << "Cantitate totala prea mare! In cos: " << cantitateInCos
                 << ", Disponibil: " << produse[index].getCantitate() << "\n";
            return;
        }

        if(cos->adauga(index, cantitate)) {
            cout << "Produs adaugat in cos: " << numeProdus << " x " << cantitate << "\n";
        } else {
            cout << "Cosul este plin!\n";
        }
    }

    void afiseazaCos() {
        if(cos->getNumarItems() == 0) {
            cout << "\nCosul este gol!\n";
            return;
        }

        cout << "\n=== COS DE CUMPARATURI ===\n";
        float total = 0;
        for(int i = 0; i < cos->getNumarItems(); i++) {
            CartItem item = cos->getItem(i);
            Product& p = produse[item.productIndex];
            float subtotal = p.getPret() * item.cantitate;
            total += subtotal;
            cout << (i + 1) << ". " << p.getNume()
                 << " - " << fixed << setprecision(2) << p.getPret() << " LEI x "
                 << item.cantitate << " = " << subtotal << " LEI\n";
        }
        cout << "TOTAL: " << fixed << setprecision(2) << total << " LEI\n";
    }

    float calculeazaPretCuPromotii(string numeProdus, int cantitate, bool afiseaza = true) {
        float pret = 0;
        for(int i = 0; i < numarProduse; i++) {
            if(produse[i].getNume() == numeProdus) {
                pret = produse[i].getPret() * cantitate;
                break;
            }
        }

        if(pret == 0) return 0;

        for(int i = 0; i < numarPromotii; i++) {
            ReducereProcentuala* red = dynamic_cast<ReducereProcentuala*>(promotii[i]);
            if(red && red->esteEligibil(numeProdus)) {
                float pretNou = red->aplicaPromotie(pret);
                if(afiseaza) {
                    cout << "Aplicata: " << red->getNume() << " ("
                         << fixed << setprecision(2) << pret << " -> " << pretNou << " LEI)\n";
                }
                pret = pretNou;
            }
        }

        for(int i = 0; i < numarPromotii; i++) {
            BOGO* bogo = dynamic_cast<BOGO*>(promotii[i]);
            if(bogo && bogo->esteEligibil(numeProdus) && cantitate >= 2) {
                float unit = pret / cantitate;
                int free = cantitate / 2;
                float pretNou = pret - (unit * free);
                if(afiseaza) {
                    cout << "Aplicata: " << bogo->getNume() << " ("
                         << fixed << setprecision(2) << pret << " -> " << pretNou << " LEI)\n";
                }
                pret = pretNou;
            }
        }

        return pret;
    }

    void aplicaVoucher(string cod, float& total) {
        for(int i = 0; i < numarVouchere; i++) {
            if(vouchere[i]->valideaza(cod)) {
                float totalNou = vouchere[i]->aplicaPromotie(total);
                cout << "Voucher aplicat! (" << fixed << setprecision(2)
                     << total << " -> " << totalNou << " LEI)\n";
                vouchere[i]->marcheazaFolosit();
                total = totalNou;
                return;
            }
        }
        cout << "Voucher invalid sau deja folosit!\n";
    }

    void verificaTransportGratuit(float total) {
        for(int i = 0; i < numarPromotii; i++) {
            TransportGratuit* tg = dynamic_cast<TransportGratuit*>(promotii[i]);
            if(tg && tg->esteEligibil(total)) {
                cout << tg->getNume() << " - Cost transport: 0 LEI\n";
                return;
            }
        }
        cout << "Transport: 20 LEI\n";
    }

    void cumparaCos() {
        if(cos->getNumarItems() == 0) {
            cout << "\nCosul este gol!\n";
            return;
        }

        for(int i = 0; i < cos->getNumarItems(); i++) {
            CartItem item = cos->getItem(i);
            if(item.cantitate > produse[item.productIndex].getCantitate()) {
                cout << "Stoc insuficient pentru " << produse[item.productIndex].getNume() << "\n";
                return;
            }
        }

        cout << "\n=== FACTURA ===\n";
        float total = 0;

        map<int, int> remaining;
        for(int i = 0; i < cos->getNumarItems(); i++) {
            CartItem item = cos->getItem(i);
            remaining[item.productIndex] = item.cantitate;
        }

        for(int k = 0; k < numarPachete; k++) {
            PachetPromotional* pachet = pachete[k];
            int idx1 = gasesteProdusIndex(pachet->getProdus1());
            int idx2 = gasesteProdusIndex(pachet->getProdus2());
            if(idx1 != -1 && idx2 != -1) {
                auto it1 = remaining.find(idx1);
                auto it2 = remaining.find(idx2);
                if(it1 != remaining.end() && it2 != remaining.end() && it1->second > 0 && it2->second > 0) {
                    int perechi = min(it1->second, it2->second);
                    float pretPachet = pachet->getPretPachet() * perechi;
                    total += pretPachet;
                    cout << "\nAplicata pachet: " << pachet->getNume() << " x " << perechi << " (" << fixed << setprecision(2) << pretPachet << " LEI)\n";
                    cout << produse[idx1].getNume() << " x " << perechi << " + " << produse[idx2].getNume() << " x " << perechi << "\n";
                    it1->second -= perechi;
                    it2->second -= perechi;
                }
            }
        }

        for(const auto& rem : remaining) {
            if(rem.second > 0) {
                int idx = rem.first;
                Product& p = produse[idx];
                cout << "\n" << p.getNume() << " x " << rem.second << "\n";
                float pret = calculeazaPretCuPromotii(p.getNume(), rem.second);
                total += pret;
            }
        }

        cout << "\nDoriti sa aplicati un voucher? (da/nu): ";
        string raspuns;
        cin >> raspuns;
        clearInputBuffer();
        if(toLowerCase(raspuns) == "da") {
            cout << "Introduceti codul: ";
            string cod;
            getline(cin, cod);
            aplicaVoucher(cod, total);
        }

        cout << "\n================================\n";
        cout << "TOTAL: " << fixed << setprecision(2) << total << " LEI\n";
        verificaTransportGratuit(total);
        cout << "================================\n";

        for(int i = 0; i < cos->getNumarItems(); i++) {
            CartItem item = cos->getItem(i);
            Product& p = produse[item.productIndex];
            p.setCantitate(p.getCantitate() - item.cantitate);
        }

        cos->goleste();
        cout << "\nAchizitie finalizata cu succes!\n";
    }
};

void clearInputBuffer() {
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

int main() {
    cout << "=======================================\n";
    cout << "   MAGAZIN ONLINE CU PROMOTII\n";
    cout << "=======================================\n\n";

    Store* magazin = new Store(10);

    magazin->adaugaProdus(0, "Markere", 2500.00, 5);
    magazin->adaugaProdus(1, "Caiet", 45.50, 25);
    magazin->adaugaProdus(2, "Mapa Documente", 120.00, 15);
    magazin->adaugaProdus(3, "Perforator", 800.00, 8);
    magazin->adaugaProdus(4, "Capsator", 150.00, 20);
    magazin->adaugaProdus(5, "Rigla", 200.00, 12);
    magazin->adaugaProdus(6, "Pioneze", 350.00, 6);
    magazin->adaugaProdus(7, "Banda adeziva", 180.00, 10);
    magazin->adaugaProdus(8, "Lupa", 300.00, 18);
    magazin->adaugaProdus(9, "Dosar hartii", 75.00, 30);

    string produseReducere[] = {"Caiet", "Capsator", "Rigla", "Banda adeziva", "Dosar hartii"};
    magazin->adaugaPromotie(new ReducereProcentuala("Lichidare stoc", 20, produseReducere, 5));

    string produseBOGO[] = {"Markere", "Perforator", "Pioneze", "Lupa", "Mapa Documente"};
    magazin->adaugaPromotie(new BOGO("Oferta Speciala", produseBOGO, 5));

    magazin->adaugaPromotie(new PachetPromotional("Pachet Student", "Caiet", "Markere", 2500));
    magazin->adaugaPromotie(new PachetPromotional("Pachet Birou", "Capsator", "Perforator", 900));
    magazin->adaugaPromotie(new PachetPromotional("Pachet Organizare", "Mapa Documente", "Dosar hartii", 180));
    magazin->adaugaPromotie(new PachetPromotional("Pachet Desen", "Rigla", "Markere", 2600));
    magazin->adaugaPromotie(new PachetPromotional("Pachet Complet", "Lupa", "Banda adeziva", 450));

    magazin->adaugaPromotie(new Voucher("Voucher Student", "STUDENT2024", 50));
    magazin->adaugaPromotie(new Voucher("Voucher Birou", "BIROU100", 100));
    magazin->adaugaPromotie(new Voucher("Voucher Promo", "PROMO50", 50));
    magazin->adaugaPromotie(new Voucher("Voucher Discount", "DISCOUNT30", 30));
    magazin->adaugaPromotie(new Voucher("Voucher Save", "SAVE20", 20));

    magazin->adaugaPromotie(new TransportGratuit("Transport Gratuit", 500));

    cout << "Magazinul a fost initializat cu succes!\n";

    while(true) {
        cout << "\n=======================================\n";
        cout << "             MENIU PRINCIPAL\n";
        cout << "=======================================\n";
        cout << "1. Vizualizeaza produse\n";
        cout << "2. Vizualizeaza promotii\n";
        cout << "3. Adauga in cos\n";
        cout << "4. Vizualizeaza cos\n";
        cout << "5. Cumpara cos\n";
        cout << "6. Iesire\n";
        cout << "=======================================\n";
        cout << "Alegeti optiunea: ";

        int optiune;
        while (!(cin >> optiune)) {
            cout << "Optiune invalida! Va rugam introduceti un numar intre 1 si 6: ";
            clearInputBuffer();
        }
        if(optiune < 1 || optiune > 6) {
            cout << "Optiune invalida! Va rugam alegeti 1-6.\n";
            continue;
        }

        switch(optiune) {
            case 1:
                magazin->afiseazaProduse();
                break;
            case 2:
                magazin->afiseazaPromotii();
                break;
            case 3: {
                magazin->afiseazaProduse();
                cout << "\nIntroduceti numele produsului: ";
                string nume;
                cin.ignore();
                getline(cin, nume);
                cout << "Introduceti cantitatea: ";
                int cant;
                while (!(cin >> cant)) {
                    cout << "Cantitate invalida! Introduceti un numar intreg: ";
                    clearInputBuffer();
                }
                if(cant <= 0) {
                    cout << "Cantitate invalida!\n";
                } else {
                    magazin->adaugaInCos(nume, cant);
                }
                break;
            }
            case 4:
                magazin->afiseazaCos();
                break;
            case 5:
                magazin->cumparaCos();
                break;
            case 6:
                cout << "\n=======================================\n";
                cout << "Multumim ca ati ales magazinul nostru!\n";
                cout << "La revedere!\n";
                cout << "=======================================\n";
                delete magazin;
                return 0;
        }
        clearInputBuffer();
    }

    return 0;
}

