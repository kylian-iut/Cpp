#ifndef POKEMONCARD_H
#define POKEMONCARD_H

#include <string>
#include "Card.h"
#include <vector>
#include <array>
#include <tuple>

using namespace std;

class PokemonCard : public Card {
    public:
        using Attack = tuple<int, int, string, int>;
    private:
        string pokemonType;
        string familyName;
        int evolutionLevel;
        int maxHP;
        int hp;
        array<Attack, 2> attacks;
    public:
        PokemonCard(const string& name,
                    const string& type,
                    const string& family,
                    int level,
                    int maximumHP,
                    int cost1, const string& description1, int damage1,
                    int cost2, const string& description2, int damage2);

        void displayInfo() const override;
        const string& getPokemonType() const;
        int getHP() const;
        int getMaxHP() const;
        void receiveDamage(int damage);
        void heal();
        void attachEnergy(size_t attackIndex);
        bool canUseAttack(size_t attackIndex) const;
        bool performAttack(size_t attackIndex, PokemonCard& target);
        const Attack& getAttack(size_t index) const;
};

#endif