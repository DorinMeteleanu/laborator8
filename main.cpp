#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
class Artefact {
protected:
    int id;
    string nume;
    string era;
    double pret;
public:
    Artefact(int id_val, string nume_val, string era, double pret_val) : id(id_val), nume(nume_val), era(era_val), pret(pret_val) {};
    virtual ~Artefact() {};
    virtual bool esteDeColectie() const = 0;
    double getPret() const {return pret; }

};

class ArtefactIstoric : public Artefact{
private:
    vector<string> persoaneAsociate;
public:
    ArtefactIstoric(int id_val, string nume_val, string era_val, double pret_val, vector<string> persoane) 
        : Artefact(id_val, nume_val, era_val, pret_val), persoaneAsociate(persoane) {}
    
    bool esteDeColectie() const override {
        return persoaneAsociate.size() > 3;
    }
};

class ArtefactArtistic : public Artefact{
private:
    string tip;
    string material;
public:
    ArtefactArtistic(int id_val, string nume_val, string era_val, double pret_val, std::string tip_val, std::string material_val) 
        : Artefact(id_val, nume_val, era_val, pret_val), tip(tip_val), material(material_val) {}
    
    bool esteDeColectie() const override {
        return (material == "ulei" || material == "marmura");
    }
};

class ArtefactPretios : public Artefact{
private:
    string numedesigner;
    double greutate;
public:
    ArtefactPretios(int id_val, string nume_val, string era_val, double pret_val, string designer_val, double greutate_val) 
        : Artefact(id_val, nume_val, era_val, pret_val), numedesigner(designer_val), greutate(greutate_val) {}
    
    bool esteDeColectie() const override {
        return (greutate > 250 && numedesigner != "Necunoscut");
    }
    
};

class Participant{
protected:
    int id;
    double buget;
    double pas;
    double valconf;
    std::string tipPref;
    std::string tipIgnorat;
    int art_cumparate = 0;
public:
    Participant(int id_val, double buget_val, double pas_val, double conf_val, string preferat, string ignorat)
        : id(id_val), buget(buget_val), pase(pas_val), valconf(conf_val), tipPref(preferat), tipIgnorat(ignorat), art_cumparate(0) {}
    virtual ~Participant() {};
    virtual bool continuaLicitare(double pretCurent, string tipArtefactCurent) = 0;
    int getArtCumparate() const {return art_cumparate};
    void adaugaArtCumparat() {art_cumparate++; };
    void scadeBuget(double suma) { buget -= suma; };
};

class PersoanaFizica : public Participant{
private:
    string nume;
public:
    PersoanaFizica(int id_val, double buget_val, double pas_val, double conf_val, string preferat, string ignorat, string nume_val)
        : Participant(id_val, buget_val, pas_val, conf_val, preferat, ignorat), nume(nume_val) {}
    bool continuaLicitare(double pretCurent, string tipArtefactCurent) override {
        if(tipArtefactCurent == tipIgnorat) return false;
        if(pretCurent + pas > buget) return false;
        tip(tipArtefactCurent == tipPref) {
            retirm true;
        } else {
            return (pretCurent + pas <= valconf);
        }
    };
};

class PersoanaJuridica : public Participant{
private:
    string numeOrganizatie;
    vector<string> reprezentanti;
public:
    PersoanaJuridica(int id_val, double buget_val, double pas_val, double conf_val, string preferat, string ignorat, string nume_val)
        : Participant(id_val, buget_val, pas_val, conf_val, preferat, ignorat), nume(nume_val) {}
    bool continuaLicitare(double pretCurent, string tipArtefactCurent) override {
        if(tipArtefactCurent == tipIgnorat) return false;
        if(pretCurent + pas > buget) return false;
        tip(tipArtefactCurent == tipPref) {
            retirm true;
        } else {
            return (pretCurent + pas <= valconf);
        }
    };
};

class Companie {
private:
    vector<Participant*> participanti;
    vector<Artefact*> inventar;
    vector<Artefact*> istoricVanzari;

public:
    ~Companie() {
        for (auto p : participanti) delete p;
        for (auto a : inventar) delete a;
        for (auto a : istoricVanzari) delete a;
    }
    void adaugaParticipant(Participant* p) {
        participanti.push_back(p);
    }

    void adaugaArtefact(Artefact* a) {
        inventar.push_back(a);
    }
    void afiseazaParticipanti() const {
        cout << "--- Lista Participanti ---\n";
        for (const auto& p : participanti) {
            cout << "Participant ID: " << p->getId() 
                 << " | Buget: " << p->getBuget() 
                 << " | Art. Cumparate: " << p->getArtCumparate() << "\n";
        }
    }
    void afiseazaInventar() const {
        cout << "--- Inventar Licitatie ---\n";
        for (const auto& a : inventar) {
            cout << "Artefact ID: " << a->getId() 
                 << " | Nume: " << a->getNume() 
                 << " | Pret pornire: " << a->getPret() << "\n";
        }
    }
    void afiseazaColectibilitate() const {
        cout << "--- Grad Colectibilitate Artefacte ---\n";
        for (const auto& a : inventar) {
            cout << "Artefactul '" << a->getNume() << "' are grad de colectibilitate: ";
            if (a->esteDeColectie()) {
                cout << "RIDICAT\n";
            } else {
                cout << "SCAZUT\n";
            }
        }
    }
    void afiseazaParticipantiTop() {
        sort(participanti.begin(), participanti.end(), [](Participant* a, Participant* b) {
            return a->getArtCumparate() > b->getArtCumparate(); 
        });

        cout << "--- Top Participanti (dupa achizitii) ---\n";
        afiseazaParticipanti(); 
    }
    void afiseazaIstoricSortat() {
        sort(istoricVanzari.begin(), istoricVanzari.end(), [](Artefact* a, Artefact* b) {
            return a->getPret() > b->getPret();
        });

        cout << "--- Istoric Vanzari (descrescator dupa pret) ---\n";
        for (const auto& a : istoricVanzari) {
            cout << "Vandut: " << a->getNume() << " | Pret: " << a->getPret() << "\n";
        }
    }
    void simulareLicitatie(int idArtefact) {
        auto it = find_if(inventar.begin(), inventar.end(), [idArtefact](Artefact* a) {
            return a->getId() == idArtefact;
        });

        if (it == inventar.end()) {
            cout << "Artefactul cu ID " << idArtefact << " nu a fost gasit!\n";
            return;
        }

        Artefact* deVanzare = *it;
        double pretCurent = deVanzare->getPret();
        cout << "\n=== INCEPE LICITATIA PENTRU: " << deVanzare->getNume() << " (Pret start: " << pretCurent << ") ===\n";

        Participant* castigator = nullptr;
        bool licitatieActiva = true;

        while (licitatieActiva) {
            licitatieActiva = false; 

            for (auto p : participanti) {
                if (p == castigator) continue; 

                string tipSimulat = "artistic"; 

                if (p->continuaLicitare(pretCurent, tipSimulat)) {
                    pretCurent += p->getPas();
                    castigator = p;
                    licitatieActiva = true;
                    cout << "Participantul ID " << p->getId() << " a ridicat pretul la " << pretCurent << "!\n";
                }
            }
        }

        if (castigator != nullptr) {
            cout << ">>> ADJUDECĂ! Participantul ID " << castigator->getId() << " a castigat pe suma de " << pretCurent << " <<<\n";
            
            castigator->scadeBuget(pretCurent);
            castigator->adaugaArtCumparat();
            
            istoricVanzari.push_back(deVanzare);
            inventar.erase(it); 
        } else {
            cout << "Nimeni nu a licitat pentru acest obiect. Ramane in inventar.\n";
        }
    }
};