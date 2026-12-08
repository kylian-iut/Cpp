#include "headers/PokemonCard.h"
#include <algorithm>
#include <iostream>
#include <stdexcept>

using namespace std;

PokemonCard::PokemonCard(const string& name,
                         const string& type,
                         const string& family,
                         int level,
                         int maximumHP,
                         int cost1, const string& description1, int damage1,
                         int cost2, const string& description2, int damage2)
    : Card(name),
      pokemonType(type),
      familyName(family),
      evolutionLevel(level),
      maxHP(maximumHP),
      hp(maximumHP),
      attacks{{
          Attack{cost1, 0, description1, damage1},
          Attack{cost2, 0, description2, damage2}
      }} {
    if (maximumHP < 0 || level < 0 || cost1 < 0 || cost2 < 0 ||
        damage1 < 0 || damage2 < 0) {
        throw invalid_argument("Pokemon statistics cannot be negative.");
    }
}

void PokemonCard::displayInfo() const {
    cout << "Pokemon Card - Name: " << cardName
              << ", Type: " << pokemonType
              << ", Evolution Level: " << evolutionLevel
              << " of the family \"" << familyName
              << ", HP: " << hp << '"' << '\n';
    cout << "Attacks:" << '\n';
    for (size_t i = 0; i < attacks.size(); ++i) {
        const auto& attack = attacks[i];
        cout << "Attack #" << i << ":\n"
                  << "Attack cost: " << get<0>(attack) << '\n'
                  << "Attack current energy storage: " << get<1>(attack) << '\n'
                  << "Attack description: " << get<2>(attack) << '\n'
                  << "Attack damage: " << get<3>(attack) << '\n';
    }
}

const string& PokemonCard::getPokemonType() const { return pokemonType; }
int PokemonCard::getHP() const { return hp; }
int PokemonCard::getMaxHP() const { return maxHP; }

void PokemonCard::receiveDamage(int damage) {
    if (damage > 0) hp = max(0, hp - damage);
}

void PokemonCard::heal() { hp = maxHP; }

void PokemonCard::attachEnergy(size_t attackIndex) {
    if (attackIndex >= attacks.size()) throw out_of_range("Attack index must be 0 or 1.");
    ++get<1>(attacks[attackIndex]);
}

bool PokemonCard::canUseAttack(size_t attackIndex) const {
    return attackIndex < attacks.size() &&
           get<1>(attacks[attackIndex]) >= get<0>(attacks[attackIndex]);
}

bool PokemonCard::performAttack(size_t attackIndex, PokemonCard& target) {
    if (attackIndex >= attacks.size()) return false;
    if (!canUseAttack(attackIndex)) {
        cout << "Not enough energy to use this attack." << '\n';
        return false;
    }
    target.receiveDamage(get<3>(attacks[attackIndex]));
    return true;
}

const PokemonCard::Attack& PokemonCard::getAttack(size_t index) const {
    if (index >= attacks.size()) throw out_of_range("Attack index must be 0 or 1.");
    return attacks[index];
}
