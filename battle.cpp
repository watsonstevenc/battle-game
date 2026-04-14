/*
 * battle.cpp -- Turn-Based Battle RPG in C++
 *
 * Compare this file side-by-side with guess.c to see how C++ differs from C.
 *
 *  C++                              | C equivalent
 *  ---------------------------------|------------------------------------------
 *  #include <string>                | char name[64]  (manual, fixed buffer)
 *  #include <vector>                | Enemy arr[10]; int count = 0;
 *  std::cout << "text"              | printf("text")
 *  std::cin >> choice               | scanf("%d", &choice)
 *  class Character { ... }          | struct + separate free functions
 *  private: / public:               | naming convention only (_prefix)
 *  Character(name, hp, atk)         | init_character(&c, name, hp, atk)
 *  void attack(Character& target)   | void attack(Character* target)
 *  virtual void printStatus()       | function pointer stored in struct
 *  class Player : public Character  | copy-paste duplicated struct fields
 *  vector.push_back(enemy)          | arr[count++] = enemy
 *  for (Enemy& e : enemies)         | for (int i = 0; i < count; i++)
 *  using namespace std;             | N/A -- C has no namespaces
 */

// C++ uses angle-bracket headers without .h for the standard library
#include <iostream>   // std::cout, std::cin  (replaces <stdio.h> printf/scanf)
#include <string>     // std::string          (replaces char arrays)
#include <vector>     // std::vector          (replaces fixed-size arrays)
#include <cstdlib>    // rand(), srand()
#include <ctime>      // time()

// "using namespace std" means we write cout instead of std::cout everywhere.
// C has no namespaces -- everything shares one global name pool.
using namespace std;

// ---------------------------------------------------------------------------
// Base class: Character
//
// In C you would write a struct + separate functions like:
//   struct Character { char name[64]; int hp; ... };
//   void character_take_damage(struct Character* c, int amount) { ... }
//
// In C++ we bundle data (fields) and behavior (methods) inside a class.
// "protected" means subclasses (Player, Enemy) can read these fields directly,
// but code outside the class cannot touch them.
// ---------------------------------------------------------------------------
class Character {
protected:
    string name;    // C equivalent: char name[64]  -- string manages its own memory
    int    hp;
    int    maxHp;
    int    attack;

public:
    // Constructor: runs automatically when an object is created.
    // C equivalent: a manual init function you'd have to remember to call.
    Character(string n, int h, int atk) : name(n), hp(h), maxHp(h), attack(atk) {}

    // "const" after a method means it does not modify the object -- the compiler
    // enforces this. C has no way to express this constraint.
    bool isAlive()    const { return hp > 0; }
    int  getAttack()  const { return attack; }
    string getName()  const { return name; }

    void takeDamage(int amount) {
        hp -= amount;
        if (hp < 0) hp = 0;
    }

    // "virtual" allows subclasses to replace this method with their own version.
    // C would require a function pointer stored inside the struct to achieve this.
    virtual void printStatus() const {
        cout << name << "  HP: " << hp << "/" << maxHp << "\n";
    }

    // Pure virtual (= 0): subclasses MUST override this.
    // This makes Character "abstract" -- you cannot create a plain Character object.
    virtual string getType() const = 0;

    // Virtual destructor: required when using inheritance so cleanup works correctly.
    virtual ~Character() {}
};

// ---------------------------------------------------------------------------
// Derived class: Player
//
// "class Player : public Character" means Player inherits everything from
// Character and can add its own fields and methods.
//
// C equivalent: duplicate all the struct fields manually in a second struct,
// then carefully keep both in sync by hand.
// ---------------------------------------------------------------------------
class Player : public Character {
private:
    // "private" fields can only be accessed by Player's own methods.
    int potions;

public:
    // Constructor calls the base class constructor first via : Character(...)
    Player(string n) : Character(n, 40, 7), potions(3) {}

    int getPotions() const { return potions; }

    bool usePotion() {
        if (potions <= 0) return false;
        potions--;
        int heal = 15;
        hp += heal;
        if (hp > maxHp) hp = maxHp;
        cout << name << " drinks a potion and recovers " << heal << " HP!\n";
        return true;
    }

    // "override" tells the compiler this is intentionally replacing a virtual
    // method from the base class. The compiler will error if the signature doesn't match.
    void printStatus() const override {
        cout << name << "  HP: " << hp << "/" << maxHp
             << "  Potions: " << potions << "\n";
    }

    string getType() const override { return "Player"; }
};

// ---------------------------------------------------------------------------
// Derived class: Enemy
// ---------------------------------------------------------------------------
class Enemy : public Character {
private:
    string description;

public:
    Enemy(string n, int h, int atk, string desc)
        : Character(n, h, atk), description(desc) {}

    string getDescription() const { return description; }

    void printStatus() const override {
        cout << name << "  HP: " << hp << "/" << maxHp << "\n";
    }

    string getType() const override { return "Enemy"; }
};

// ---------------------------------------------------------------------------
// Helper free functions -- not everything in C++ has to be inside a class.
// These use "const references" (const Player&) which guarantee:
//   1. No copy is made (efficient)
//   2. The function cannot modify the object (safe)
// C equivalent: pass a const pointer: const Player* p
// ---------------------------------------------------------------------------
void printSeparator() {
    cout << "--------------------------------------------\n";
}

void printBattleHeader(const Player& p, const Enemy& e) {
    printSeparator();
    cout << "A wild " << e.getName() << " appears!\n";
    cout << e.getDescription() << "\n";
    printSeparator();
}

// ---------------------------------------------------------------------------
// main()
//
// The game logic stays procedural (like guess.c), but it operates on C++ objects.
// ---------------------------------------------------------------------------
int main() {
    srand(static_cast<unsigned>(time(nullptr)));

    cout << "========================================\n";
    cout << "       C++ BATTLE RPG\n";
    cout << "========================================\n";
    cout << "Enter your hero's name: ";

    // std::cin >> reads input into a std::string directly.
    // C equivalent: scanf("%63s", name)  -- note the manual buffer-size limit.
    string heroName;
    cin >> heroName;

    // Constructing an object: Player hero("Alice");
    // C equivalent: struct Player hero; init_player(&hero, "Alice");
    Player hero(heroName);

    cout << "\nWelcome, " << heroName << "! Your quest begins...\n";
    cout << "HP: 40  Attack: 7  Potions: 3\n\n";

    // std::vector is a dynamic array -- it grows automatically.
    // C equivalent: Enemy enemies[10]; int enemyCount = 0;
    vector<Enemy> enemies;

    // push_back() appends to the vector. No manual index tracking needed.
    enemies.push_back(Enemy("Goblin",  10,  3, "A scraggly green pest with a rusty blade."));
    enemies.push_back(Enemy("Orc",     18,  5, "A hulking brute with a cracked war axe."));
    enemies.push_back(Enemy("Dragon",  30,  9, "An ancient beast whose breath smells of ash."));

    bool fled = false;

    // Range-based for loop: iterates over every element in the vector.
    // Enemy& means we get a reference (not a copy) to each element.
    // C equivalent: for (int i = 0; i < enemyCount; i++) { Enemy* e = &enemies[i]; ... }
    for (Enemy& enemy : enemies) {
        if (!hero.isAlive()) break;

        printBattleHeader(hero, enemy);

        while (hero.isAlive() && enemy.isAlive()) {
            cout << "\n";
            hero.printStatus();
            enemy.printStatus();
            cout << "\n[1] Attack  [2] Use Potion  [3] Flee\n> ";

            int choice;
            cin >> choice;

            if (choice == 1) {
                int dmg = hero.getAttack();
                enemy.takeDamage(dmg);
                cout << heroName << " attacks " << enemy.getName()
                     << " for " << dmg << " damage!\n";
            } else if (choice == 2) {
                if (!hero.usePotion()) {
                    cout << "No potions left!\n";
                }
            } else {
                cout << heroName << " flees!\n";
                fled = true;
                break;
            }

            // Enemy counterattacks if still alive
            if (enemy.isAlive()) {
                int dmg = enemy.getAttack();
                hero.takeDamage(dmg);
                cout << enemy.getName() << " hits " << heroName
                     << " for " << dmg << " damage!\n";
            } else {
                cout << enemy.getName() << " is defeated!\n";
            }
        }

        if (fled) break;
    }

    printSeparator();
    if (fled) {
        cout << heroName << " retreats into the shadows...\n";
    } else if (hero.isAlive()) {
        cout << "Victory! " << heroName << " has defeated all enemies!\n";
    } else {
        cout << heroName << " has fallen. Better luck next time.\n";
    }

    return 0;
}
