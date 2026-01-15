#include <iostream>
#include <list>
#include <string>
#include <vector>
#include <cmath>
#include <algorithm>
#include <random>
using namespace std;

class BattleSimulator;

class Character {
protected:
    string name;
    bool isTeamA;
    int health;
    int maxHealth;
    int positionX;

public:
    Character(string name, bool isTeamA, int health, int positionX){
        this->name = name;
        this->isTeamA = isTeamA;
        this->health = health;
        this->maxHealth = health;
        this->positionX = positionX;
    }

    virtual ~Character() = default;

    int getX() const { 
        return positionX;
    }
    bool getIsTeamA() const {
        return isTeamA; 
    }
    int getHealth() const {
        return health; 
    }
    string getName() const {
        return name; 
    }
    bool isAlive() const { 
        return health > 0;
    }

    void takeDamage(int dmg) {
        health -= dmg;
        if (health < 0) 
            health = 0;
    }

    void heal(int amount) {
        health += amount;
        if (health > maxHealth) 
            health = maxHealth;
    }

    virtual void act(list<Character*>& allChars) = 0;
    virtual string getType() const = 0;
};

class BattleSimulator {
private:
    list<Character*> characters;

    void displayStatus() {
        cout << "  MAP: ";
        for (Character* c : characters) {
            string teamCode = c->getIsTeamA() ? "A" : "B";
            string typeCode = (c->getType() == "Warrior") ? "w" : "m";
            cout << "[" << c->getX() << ":" << teamCode << typeCode
                << ":" << c->getHealth() << "] ";
        }
        cout << "\n";
    }

    bool cleanupDead() {
        bool teamA_Alive = false;
        bool teamB_Alive = false;

        for (auto it = characters.begin(); it != characters.end(); ) {
            Character* c = *it;

            if (!c->isAlive()) {
                cout << "  [REMOVE] " << c->getName() << " removed from list." << endl;
                delete c;
                it = characters.erase(it);
            }
            else {
                if (c->getIsTeamA()) teamA_Alive = true;
                else teamB_Alive = true;
                ++it;
            }
        }
        return (teamA_Alive && teamB_Alive);
    }

public:
    ~BattleSimulator() {
        for (Character* c : characters) {
            delete c;
        }
        characters.clear();
    }

    static int randomInt(int min, int max) {
        static random_device rd;
        static mt19937 gen(rd());
        uniform_int_distribution<> dis(min, max);
        return dis(gen);
    }

    void addCharacter(Character* c) {
        characters.push_back(c);
    }

    void prepareBattle() {
        characters.sort([](Character* a, Character* b) {
            return a->getX() < b->getX();
            });
    }

    void start(int maxRounds) {
        cout << "--- STARTING SIMULATION ---" << endl;
        displayStatus();

        for (int i = 1; i <= maxRounds; ++i) {
            if (characters.empty()) break;

            cout << "\n=== ROUND " << i << " ===" << endl;

            for (Character* c : characters) {
                if (c->isAlive()) {
                    c->act(characters);
                }
            }

            bool gameRunning = cleanupDead();
            displayStatus();

            if (!gameRunning) {
                cout << "\nGame Over! One team has been eliminated." << endl;
                return;
            }
        }
        cout << "\nSimulation ended (Max rounds reached)." << endl;
    }
};


class Warrior : public Character {
    int attackPower;
    int attackRange;

public:
    Warrior(string n, bool teamA, int pos) : Character(n, teamA, 100, pos) {
        attackPower = BattleSimulator::randomInt(15, 25);
        attackRange = BattleSimulator::randomInt(10, 30);
    }

    string getType() const override {
        return "Warrior"; 
    }

    void act(list<Character*>& allChars) override {
        Character* target = nullptr;
        int minDist = 9999;

        for (Character* c : allChars) {
            if (!c->isAlive() || c == this) continue;

            int dist = abs(c->getX() - this->getX());

            if (c->getIsTeamA() != this->getIsTeamA() && dist <= attackRange) {
                if (c->getHealth() < this->health) {
                    if (dist < minDist) {
                        minDist = dist;
                        target = c;
                    }
                }
            }
        }

        if (target) {
            cout << "  [ATTACK] " << name << " hits " << target->getName()
                << " for " << attackPower << " dmg!" << endl;
            target->takeDamage(attackPower);
            if (!target->isAlive()) {
                cout << "  -> " << target->getName() << " was SLAIN!" << endl;
            }
        }
    }
};

class Mage : public Character {
    int healPower;
    int magicRange;

public:
    Mage(string n, bool teamA, int pos) : Character(n, teamA, 60, pos) {
        healPower = BattleSimulator::randomInt(10, 20);
        magicRange = BattleSimulator::randomInt(20, 50);
    }

    string getType() const override { 
        return "Mage"; 
    }

    void act(list<Character*>& allChars) override {
        Character* target = nullptr;
        int minDist = 9999;

        for (Character* c : allChars) {
            if (!c->isAlive() || c == this) continue;

            int dist = abs(c->getX() - this->getX());

            if (c->getIsTeamA() == this->getIsTeamA() && dist <= magicRange) {
                if (dynamic_cast<Warrior*>(c)) {
                    if (c->getHealth() < 100 && dist < minDist) {
                        minDist = dist;
                        target = c;
                    }
                }
            }
        }

        if (target) {
            cout << "  [HEAL] " << name << " heals " << target->getName()
                << " for " << healPower << " HP." << endl;
            target->heal(healPower);
        }
    }
};

int main() {
    BattleSimulator sim;

    sim.addCharacter(new Warrior("W_A1", true, 10)); //true = TEAM A
    sim.addCharacter(new Mage("M_A1", true, 25));
    sim.addCharacter(new Warrior("W_B1", false, 30)); //false = TEAM B
    sim.addCharacter(new Mage("M_B1", false, 60));
    sim.addCharacter(new Warrior("W_A2", true, 35));
    sim.addCharacter(new Warrior("W_B2", false, 90));

    sim.prepareBattle();

    sim.start(5);

    return 0;
}