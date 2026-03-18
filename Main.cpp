#include <string>
#include <iostream>
#include <algorithm> 
#include <vector>
#include <ctime>

using namespace std;

// Classe abstraite Hero
class Hero {
protected:
    string nom;
    int pv;
    int pvMax;
    int attaque;
    int defense;
    int vitesse;

public:
    // CONSTRUCTEUR PAR DÉFAUT
    Hero()
        : nom("Inconnu"), pv(0), pvMax(0), attaque(0), defense(0), vitesse(0) {}

    // CONSTRUCTEUR PARAMÉTRÉ 
    Hero(string n, int p, int a, int d, int v) 
        : nom(n), pv(p), pvMax(p), attaque(a), defense(d), vitesse(v) {}

    // CONSTRUCTEUR PAR RECOPIE
    Hero(const Hero& autre) 
        : nom(autre.nom), pv(autre.pv), pvMax(autre.pvMax), attaque(autre.attaque), defense(autre.defense), vitesse(autre.vitesse) {}

    virtual Hero* clone() const = 0;

    // DESTRUCTEUR VIRTUEL 
    virtual ~Hero() {}

    // MÉTHODES VIRTUELLES PURES (Abstraites)
    virtual int getClasse() const = 0; 

    virtual int calculerDegats(const Hero& cible) = 0;

    // MÉTHODES VIRTUELLES
    virtual void perdrePV(int montant) {
        pv -= montant;
        if (pv < 0) pv = 0;
    }

    // MÉTHODES UTILITAIRES
    bool estVivant() const {
        return pv > 0;
    }

    void soignerCompletement() {
        pv = pvMax;
    }

    // Affichage des statistiques
    virtual void afficherStats() const {
        cout << "[" << nom << "] PV: " << pv << "/" << pvMax 
             << " | Atk: " << attaque 
             << " | Def: " << defense 
             << " | Vit: " << vitesse << endl;
    }

    // GETTERS
    string getNom() const { return nom; }
    int getPv() const { return pv; }
    int getPvMax() const { return pvMax; }
    int getVitesse() const { return vitesse; }
    int getDefense() const { return defense; }
    int getAttaque() const { return attaque; }
    
    
};

// CLASSE GUERRIER
class Guerrier : public Hero {
public:
    // CONSTRUCTEUR PAR DÉFAUT
    Guerrier() : Hero() {}
    
    // CONSTRUCTEUR PARAMÉTRÉ 
    Guerrier(string n, int p, int a, int d, int v) 
        : Hero(n, p, a, d, v) {}
    
    // CONSTRUCTEUR PAR RECOPIE
    Guerrier(const Guerrier& autre) : Hero(autre) {}

    Hero* clone() const override {
        return new Guerrier(*this);
    } 

    // --- MÉTHODES ---
    int getClasse() const override {
        return 1; 
    }

    int calculerDegats(const Hero& cible) override {
        int degats = this->attaque / max(1, cible.getDefense());
        if (this->pv < (this->pvMax * 0.3)) {
            degats = (int)(degats * 1.2);
        }

        if (degats < 1) degats = 1;

        return degats;
    }
};

// CLASSE MAGE
class Mage : public Hero {
public:
    // CONSTRUCTEUR PAR DÉFAUT
    Mage() : Hero() {}

    // CONSTRUCTEUR PARAMÉTRÉ 
    Mage(string n, int p, int a, int d, int v) 
        : Hero(n, p, a, d, v) {}

    // CONSTRUCTEUR PAR RECOPIE
    Mage(const Mage& autre) : Hero(autre) {}

    Hero* clone() const override {
        return new Mage(*this);
    }

    // --- MÉTHODES ---
    int getClasse() const override {
        return 2;
    }

    int calculerDegats(const Hero& cible) override {
        int defenseReduite = (int)(cible.getDefense() * 0.7);
        int degats = this->attaque / max(1, defenseReduite);

        int variation = (rand() % 5) - 2; 
        degats += variation;

        if (degats < 1) degats = 1;
        
        return degats;
    }
};

// CLASSE ARCHER
class Archer : public Hero {
public:
    // CONSTRUCTEUR PAR DÉFAUT
    Archer() : Hero() {}

    // CONSTRUCTEUR PARAMÉTRÉ
    Archer(string n, int p, int a, int d, int v) 
        : Hero(n, p, a, d, v) {}

    // CONSTRUCTEUR PAR RECOPIE
    Archer(const Archer& autre) : Hero(autre) {}

    Hero* clone() const override {
        return new Archer(*this);
    }

    // --- MÉTHODES ---
    int getClasse() const override {
        return 3;
    }

    int calculerDegats(const Hero& cible) override {
        int degats = this->attaque / max(1, cible.getDefense());

        if ((rand() % 4) == 0) {
            degats = degats * 2;
            cout << " [COUP CRITIQUE de l'Archer !] ";
        }

        if (degats < 1) { 
            degats = 1; 
        }

        return degats;
    }

    void perdrePV(int montant) override {
        int chanceEsquive = this->vitesse / 5; 
        if ((rand() % 100) < chanceEsquive) {
            cout << " [L'Archer ESQUIVE l'attaque !] ";
        } else {
            Hero::perdrePV(montant); 
        }
    }
};

// FONCTION UTILITAIRE : Création aléatoire de héros 
Hero* genererHeroAleatoire() {
    string noms[] = {"Arthur", "Lancelot", "Merlin", "Legolas", "Gimli", "Zelda", "Xena", "Hercule"};
    string nomChoisi = noms[rand() % 8];

    int p = 50 + rand() % 51; // PV
    int a = 50 + rand() % 51; // Attaque
    int d = 50 + rand() % 51; // Défense
    int v = 50 + rand() % 51; // Vitesse

    int choixClasse = rand() % 3;

    if (choixClasse == 0) {
        return new Guerrier(nomChoisi, p + 20, a, d + 10, v);
    } 
    else if (choixClasse == 1) {
        return new Mage(nomChoisi, p - 10, a + 20, d, v);
    } 
    else {
        return new Archer(nomChoisi, p, a, d - 5, v + 20);
    }
}

// CLASSE JOUEUR
class Joueur{
    private: 
        string nom; 
        Hero* listeHeros[6];
        int nombreHeros;

        Hero* equipeCombat[3]; 
        int nombreHerosCombat;
    
    public:        
        // CONSTRUCTEUR PAR DÉFAUT
        Joueur(){
            nom = "Inconnu";
            nombreHeros = 0;
            nombreHerosCombat = 0;
            
            for(int i = 0; i < 6; i++) {
                listeHeros[i] = nullptr;
            }
            for(int i = 0; i < 3; i++) {
                equipeCombat[i] = nullptr;
            }
        }

        // CONSTRUCTEUR PARAMÉTRÉ
        Joueur(string n){
            nom = n;
            nombreHeros = 0;
            nombreHerosCombat = 0;
            
            for(int i = 0; i < 6; i++) {
                listeHeros[i] = nullptr;
            }
            for(int i = 0; i < 3; i++) {
                equipeCombat[i] = nullptr;
            }
        }

        // CONSTRUCTEUR PAR REFERENCE 
        Joueur(const Joueur& autre) {
            nom = autre.nom;
            nombreHeros = 0;
            nombreHerosCombat = 0;
            
            for(int i = 0; i < 6; i++) listeHeros[i] = nullptr;
            for(int i = 0; i < 3; i++) equipeCombat[i] = nullptr;


            for (int i = 0; i < autre.nombreHeros; i++) {
                ajouterHero(autre.listeHeros[i]->clone());
            }
        }
        

        // DESTRUCTEUR 
        ~Joueur(){
            for(int i = 0; i < nombreHeros; i++) {
                if(listeHeros[i] != nullptr) {
                    delete listeHeros[i];
                    listeHeros[i] = nullptr;
                }
            }
        }

        // MÉTHODES 
        void ajouterHero(Hero* h) {
            if (nombreHeros < 6) {
                listeHeros[nombreHeros] = h;
                nombreHeros++;
            } else {
                cout << "La liste de heros est pleine (Max 6) !" << endl;
            }
        }

        void genererStockHerosAleatoire() {
            while (nombreHeros < 6) {
                Hero* h = genererHeroAleatoire(); 
                ajouterHero(h);
            }
        }

        void selectionnerEquipe() {
            nombreHerosCombat = 0;
            for(int i = 0; i < 3; i++) equipeCombat[i] = nullptr;

            if (nombreHeros == 0) {
                cout << nom << " n'a pas de heros !" << endl;
                return;
            }

            cout << "\nSelection de l'equipe pour " << nom << endl;
            cout << "\nHeros disponibles: " << nom  << endl;

            for (int i = 0; i < nombreHeros; i++) {
                cout << i << ". ";
                if (listeHeros[i]->estVivant()) {
                     listeHeros[i]->afficherStats();
                } else {
                     cout << listeHeros[i]->getNom() << " (MORT)" << endl;
                }
            }

            while (nombreHerosCombat < 3) {
                if (!aDesHerosVivantsDisponibles()) {
                    cout << "Plus de heros vivants disponibles pour compléter l'equipe." << endl;
                    break;
                }

                int choix;
                cout << "Choisissez le heros n°" << (nombreHerosCombat + 1) << " (Entrez l'index -1 pour finir): ";

                if (!(cin >> choix)) {
                    cin.clear(); 
                    cin.ignore(10000, '\n'); 
                    cout << "Entree invalide." << endl;
                    continue;
                }

                if (choix == -1) break;

                if (choix >= 0 && choix < nombreHeros) {
                    if (listeHeros[choix]->estVivant()) {
                        bool dejaPris = false;
                        for(int k=0; k<nombreHerosCombat; k++){
                            if(equipeCombat[k] == listeHeros[choix]) dejaPris = true;
                        }

                        if(!dejaPris) {
                            equipeCombat[nombreHerosCombat] = listeHeros[choix];
                            nombreHerosCombat++;
                        } else {
                            cout << "Ce heros est deja dans l'equipe !" << endl;
                        }
                    } else {
                        cout << "Ce heros est vaincu, il ne peut pas combattre." << endl;
                    }
                } else {
                    cout << "Index invalide." << endl;
                }
            }
            
        }

        bool aDesHerosVivantsDisponibles() {
            int vivantsTotal = 0;
            for(int i=0; i<nombreHeros; i++) {
                if(listeHeros[i]->estVivant()) vivantsTotal++;
            }
            return vivantsTotal > nombreHerosCombat; 
        }

        bool aDesHerosVivants() const {
            for (int i = 0; i < nombreHeros; i++) {
                if (listeHeros[i]->estVivant()) return true;
            }
            return false;
        }

        void selectionnerEquipeAleatoire() {
            nombreHerosCombat = 0;
            for(int i = 0; i < 3; i++) equipeCombat[i] = nullptr;

            int indices[6];
            for(int i=0; i<nombreHeros; i++) indices[i] = i;

            for (int i = 0; i < nombreHeros; i++) {
                int r = rand() % nombreHeros;
                int temp = indices[i];
                indices[i] = indices[r];
                indices[r] = temp;
            }

            for (int i = 0; i < nombreHeros; i++) {
                if (nombreHerosCombat >= 3) break;

                int idxReal = indices[i]; 
                
                if (listeHeros[idxReal]->estVivant()) {
                    equipeCombat[nombreHerosCombat] = listeHeros[idxReal];
                    nombreHerosCombat++;
                }
            }
            
            cout << "Equipe aleatoire selectionnee (" << nombreHerosCombat << " heros)." << endl;
        }

        // GETTERS
        string getNom() const { return nom; }

        int getTailleEquipe() const {return nombreHerosCombat;}

        Hero* getHeroCombat(int index) {
            if (index >= 0 && index < nombreHerosCombat) {
                return equipeCombat[index];
            }
            return nullptr;
        }

        // AFFICHAGE
        void afficherEquipe() {
            cout << "Equipe de " << nom << " (" << nombreHerosCombat << " heros) :" << endl;
            for(int i = 0; i < nombreHerosCombat; i++) {
                if(equipeCombat[i] != nullptr) {
                    cout << " - ";
                    equipeCombat[i]->afficherStats();
                }
            }
        }

        void afficherJoueur() const {
             cout << "Joueur: " << nom << " | Heros total: " << nombreHeros << endl;
        }
}; 


// MOTEUR DE COMBAT

// Fonction de duel entre deux héros (1 héro vs 1 héro)
int combat(Hero* h1, Hero* h2) {
    cout << "\nDuEL : " << h1->getNom() << " VS " << h2->getNom() << endl;
    
    while (h1->estVivant() && h2->estVivant()) {

        // Déterminer qui commence (via la vitesse).
        bool h1Commence = (h1->getVitesse() > h2->getVitesse());
        if (h1->getVitesse() == h2->getVitesse()) {
            h1Commence = (rand() % 2 == 0);
        }

        // Attaques
        if (h1Commence) {
            int degats = h1->calculerDegats(*h2);
            h2->perdrePV(degats);
            cout << h1->getNom() << " attaque " << h2->getNom() << " (-" << degats << " PV)" << endl;

            if (h2->estVivant()) {
                int degats2 = h2->calculerDegats(*h1);
                h1->perdrePV(degats2);
                cout << h2->getNom() << " riposte sur " << h1->getNom() << " (-" << degats2 << " PV)" << endl;
            }
        } else {
            int degats = h2->calculerDegats(*h1);
            h1->perdrePV(degats);
            cout << h2->getNom() << " attaque " << h1->getNom() << " (-" << degats << " PV)" << endl;

            if (h1->estVivant()) {
                int degats2 = h1->calculerDegats(*h2);
                h2->perdrePV(degats2);
                cout << h1->getNom() << " riposte sur " << h2->getNom() << " (-" << degats2 << " PV)" << endl;
            }
        }
    }

    // Fin du duel
    if (h1->estVivant()) {
        cout << "VAINQUEUR : " << h1->getNom() << endl;
        h1->soignerCompletement();
        return 1;
    } else {
        cout << "VAINQUEUR : " << h2->getNom() << endl;
        h2->soignerCompletement();
        return 2;
    }
}

// Fonction de guerre entre deux équipes
void combatEquipes(Joueur& j1, Joueur& j2) {
    cout << " DEBUT DU COMBAT DES EQUIPES" << endl;
    cout << "\n" << endl;

    int indexHeroJ1 = 0;
    int indexHeroJ2 = 0; 

    while (indexHeroJ1 < j1.getTailleEquipe() && indexHeroJ2 < j2.getTailleEquipe()) {
        
        Hero* combattant1 = j1.getHeroCombat(indexHeroJ1);
        Hero* combattant2 = j2.getHeroCombat(indexHeroJ2);

        // Vérification de sécurité : si un héros est vide ou mort, on passe au suivant
        if (combattant1 == nullptr || !combattant1->estVivant()) {
            indexHeroJ1++;
            continue; 
        }
        if (combattant2 == nullptr || !combattant2->estVivant()) {
            indexHeroJ2++;
            continue;
        }

        // COMBAT (DUEL)
        int resultat = combat(combattant1, combattant2);

        if (resultat == 1) {
            indexHeroJ2++; // J2 perd son héros actuel
            cout << ">>> L'equipe de " << j2.getNom() << " perd un heros." << endl;
        } else {
            indexHeroJ1++; // J1 perd son héros actuel
            cout << ">>> L'equipe de " << j1.getNom() << " perd un heros." << endl;
        }
    }

    // Annonce du vainqueur final
    cout << "\n" << endl;
    if (indexHeroJ1 < j1.getTailleEquipe()) {
        cout << "VICTOIRE FINALE POUR " << j1.getNom() << " !" << endl;
    } else if (indexHeroJ2 < j2.getTailleEquipe()) {
        cout << "VICTOIRE FINALE POUR " << j2.getNom() << " !" << endl;
    } else {
        cout << "MATCH NUL" << endl;
    }
    cout << "\n" << endl;
}


// MAIN (INTERACTIF)
int main() {
    srand(time(0));
    cout << "Bienvenue dans Dungeon Auto-Battle !" << endl;

    // Création des joueurs (INTERACTIF)
    string nom1, nom2;
    
    cout << "\nEntrez le nom du Joueur 1 : ";
    cin >> nom1;
    Joueur j1(nom1);

    cout << "Entrez le nom du Joueur 2 : ";
    cin >> nom2;
    Joueur j2(nom2);

    // Génération des héros
    cout << "\n--- Recrutement des heros (Aleatoire) ---" << endl;
    j1.genererStockHerosAleatoire();
    j2.genererStockHerosAleatoire();

    // On montre ce que chaque joueur a reçu
    j1.afficherJoueur();
    j2.afficherJoueur();

    // Sélection de l'équipe de combat
    cout << "\nSelection d'equipes de combat" << endl;

    // Choix pour Joueur 1
    char choixMode;
    cout << "\n" << j1.getNom() << ", voulez-vous choisir manuellement votre equipe ? (o/n) : ";
    cin >> choixMode;

    if (choixMode == 'o' || choixMode == 'O') {
        j1.selectionnerEquipe();
    } else {
        cout << "Selection automatique aleatoire pour " << j1.getNom() << "..." << endl;
        j1.selectionnerEquipeAleatoire();
    }

    // Choix pour Joueur 2
    cout << "\n" << j2.getNom() << ", voulez-vous choisir manuellement votre equipe ? (o/n) : ";
    cin >> choixMode;

    if (choixMode == 'o' || choixMode == 'O') {
        j2.selectionnerEquipe();
    } else {
        cout << "Selection automatique aleatoire pour " << j2.getNom() << "..." << endl;
        j2.selectionnerEquipeAleatoire();
    }

    // Affichage des équipes finales avant le combat
    cout << "\nEquipes prêtes au combat" << endl;
    j1.afficherEquipe();
    cout << "\n" << endl;
    j2.afficherEquipe();

    // Combat
    cout << "\nAppuyez sur ENTREE pour lancer le combat...";
    cin.ignore(1000, '\n'); 
    cin.get();

    combatEquipes(j1, j2);

    return 0;
}

