# DUNGEON AUTO-BATTLE
**Étudiantes :** Susana Granados & Milena Arce

---

## 1. DESCRIPTION
Ce programme est une simulation de combat stratégique au tour par tour. Deux joueurs s'affrontent en sélectionnant une équipe de 3 héros parmi une liste aléatoire. Le but est de vaincre tous les héros de l'adversaire.


## 2. COMPILATION ET EXÉCUTION
Le code source est regroupé en un seul fichier (`main.cpp`) pour faciliter la compilation.

**Pré-requis :** Un compilateur C++ (g++, clang, etc.).

### Commandes (Terminal) :
1.  **Compiler :**
    ```bash
    g++ main.cpp -o dungeon
    ```
2.  **Exécuter :**
    ```bash
    ./dungeon.exe
    ```

## 3. ARCHITECTURE DU CODE


Le projet est structuré autour d'une classe mère abstraite et de classes dérivées spécialisées :

* **`Hero` (Classe Abstraite)** : Définit les attributs de base (`nom`, `pv`, `attaque`, `défense`, `vitesse`).
* **`Guerrier`** : Spécialiste de la survie.
    * *Capacité :* "Rage" (+20% de dégâts si ses PV < 30%).
* **`Mage`** : Spécialiste de l'attaque.
    * *Capacité :* Ignore 30% de la défense adverse + dégâts instables.
* **`Archer`** : Spécialiste de la vitesse et de la chance.
    * *Capacité :* Coups critiques et Esquive (basée sur la vitesse).
* **`Joueur`** :
    * Gère un stock de héros.
    * Gère l'équipe de combat.
    * Permet la sélection d'équipe manuelle ou automatique.


## 4. POINTS TECHNIQUES CLÉS 
Voici les spécificités techniques implémentées dans notre solution :

* **Polymorphisme complet :** Utilisation de méthodes `virtual` pour que chaque héros calcule ses dégâts et reçoive les coups différemment.
* **Pattern Prototype (Méthode `clone`) :** * Nous avons implémenté une méthode `virtual Hero* clone() const` dans chaque classe.
    * Cela permet à la classe `Joueur` d'effectuer une **copie profonde** de ses héros lorsqu'on copie un joueur, évitant les problèmes de mémoire ou de "slicing".
* **Sécurité des Entrées :** Le programme gère les erreurs de saisie (ex: entrer une lettre au lieu d'un chiffre) pour éviter les crashs pendant la sélection d'équipe.

## 5. CHOIX DE CONCEPTION
* **Formule de Dégâts :** Nous avons suivi la formule suggérée par le sujet : `(Attaque / Défense)`.
    * *Note :* Pour éviter les combats infinis contre des ennemis à haute défense (quand le résultat de la division entière serait 0), nous avons forcé un **dégât minimum de 1 PV**.
* **Régénération :** Le vainqueur d'un duel récupère 100% de ses PV (selon la consigne), ce qui favorise stratégiquement les héros avec une forte défense ou capacité d'esquive.