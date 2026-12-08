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
        PokemonCard(const std::string& name,
                    const std::string& type,
                    const std::string& family,
                    int level,
                    int maximumHP,
                    int cost1, const std::string& description1, int damage1,
                    int cost2, const std::string& description2, int damage2);

        void displayInfo() const override;
        const std::string& getPokemonType() const;
        int getHP() const;
        int getMaxHP() const;
        void receiveDamage(int damage);
        void heal();
        void attachEnergy(std::size_t attackIndex);
        bool canUseAttack(std::size_t attackIndex) const;
        bool performAttack(std::size_t attackIndex, PokemonCard& target);
        const Attack& getAttack(std::size_t index) const;
};

#endif