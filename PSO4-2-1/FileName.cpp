#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
#include <random>
using namespace std;

//1
class Card {
public:
    enum class Suit { Hearts, Diamonds, Clubs, Spades };
    enum class Rank { Two = 2, Ace = 11 };

    Card(Suit s, Rank r) : suit(s), rank(r) {}
    int getValue() const { return (int)rank; }
    string toString() const { return "Card(" + to_string(getValue()) + ")"; }

private:
    Suit suit;
    Rank rank;
};

//2
class Deck {
public:
    Deck() { reset(); }

    void reset() {
        cards.clear();
        cards.emplace_back(Card::Suit::Hearts, Card::Rank::Two);
        cards.emplace_back(Card::Suit::Spades, Card::Rank::Ace);
        shuffle();
    }

    void shuffle() {
        static random_device rd;
        static mt19937 gen(rd());
        std::shuffle(cards.begin(), cards.end(), gen);
    }

    Card deal() {
        Card c = cards.back();
        cards.pop_back();
        return c;
    }

private:
    vector<Card> cards;
};

//3 //16 //21 //22 //23
class Participant {
public:
    virtual ~Participant() {} //24
    virtual void takeTurn(Deck& deck) = 0; //22
    virtual string getName() const { return "Participant"; } //20
};

//10
class ProtectedParticipant : protected Participant {
public:
    void takeTurn(Deck& deck) override {}
};

//11
class PrivateParticipant : private Participant {
public:
    void takeTurn(Deck& deck) override {}
};

//14
class VirtualParticipant : virtual public Participant {
public:
    void takeTurn(Deck& deck) override {}
};

//4 //5 //7 //8 //9 //15 //17 //19
class Player : virtual public Participant { // ← FIX HERE
public:
    Player(string n) : name(n) {}

    void takeTurn(Deck& deck) override {
        cout << name << " turn: hit? (y/n): ";
        char c;
        cin >> c;
        if (c == 'y') {
            Card card = deck.deal();
            cout << name << " draws " << card.toString() << "\n";
        }
    }

    string getName() const override { return name; }

private:
    string name;
};

//6
class MultiDealer : public VirtualParticipant, public Player {
public:
    MultiDealer() : Player("MultiDealer") {}
    void takeTurn(Deck& deck) override {
        cout << "MultiDealer auto-turn\n";
    }
};

//12
class A {
public:
    A() { cout << "A()\n"; }
    ~A() { cout << "~A()\n"; }
};

class B : public A {
public:
    B() { cout << "B()\n"; }
    ~B() { cout << "~B()\n"; }
};

//13
void testCast(Participant* p) {
    Player* pl = dynamic_cast<Player*>(p);
    if (pl) cout << "dynamic_cast success\n";
}

//18 (virtual functions cannot be static or constructors — shown implicitly)

class Demo {
public:
    void run() {
        Deck deck;
        Participant* p = new Player("User");
        Participant* d = new MultiDealer();

        p->takeTurn(deck); //15
        d->takeTurn(deck);

        testCast(p); //13

        B obj; //12

        delete p;
        delete d;
    }
};

int main() {
    Demo demo;
    demo.run();
    return 0;
}