#include "headers/Player.h"
#include "headers/EnergyCard.h"
#include "headers/TrainerCard.h"
#include <iostream>
#include <stdexcept>

using namespace std;

Player::Player(const string& name) : playerName(name) {}

Player::~Player() {
    for (Card* card : benchCards) delete card;
}

void Player::addCardToBench(Card* card) {
    if (card) benchCards.push_back(card);
}

void Player::activatePokemonCard(size_t benchIndex) {
    if (benchIndex >= benchCards.size()) {
        cerr << "Invalid bench card index." << '\n';
        return;
    }
    auto* pokemon = dynamic_cast<PokemonCard*>(benchCards[benchIndex]);
    if (!pokemon) {
        cerr << "The selected bench card is not a Pokemon." << '\n';
        return;
    }
    actionCards.push_back(pokemon);
    cout << playerName << " is activating a Pokemon Card : "
              << pokemon->getCardName() << '\n';
}

void Player::attachEnergyCard(size_t benchIndex, size_t attackIndex) {
    if (benchIndex >= benchCards.size() || attackIndex >= 2) {
        cerr << "Invalid energy card or attack index." << '\n';
        return;
    }
    auto* energy = dynamic_cast<EnergyCard*>(benchCards[benchIndex]);
    if (!energy) {
        cerr << "The selected bench card is not an Energy Card." << '\n';
        return;
    }
    if (actionCards.empty()) {
        cerr << "No active Pokemon to attach energy to." << '\n';
        return;
    }

    PokemonCard* pokemon = actionCards.back();
    pokemon->attachEnergy(attackIndex);
    cout << playerName << " is attaching Energy Card of type "
              << energy->getEnergyType() << " to the Pokemon "
              << pokemon->getCardName() << '\n';
}

void Player::displayBench() const {
    cout << "Bench cards for Player " << playerName << ":\n";
    for (const Card* card : benchCards) {
        if (dynamic_cast<const PokemonCard*>(card)) continue;
        if (dynamic_cast<const EnergyCard*>(card)) continue;
        card->displayInfo();
    }
}

void Player::displayAction() const {
    cout << "Action cards for Player " << playerName << ":\n";
    for (const PokemonCard* pokemon : actionCards) pokemon->displayInfo();
}

void Player::attack(size_t attackIndex, size_t attackerIndex,
                    Player& opponent, size_t defenderIndex) {
    if (attackerIndex >= actionCards.size() ||
        defenderIndex >= opponent.actionCards.size() || attackIndex >= 2) {
        cerr << "Invalid attacker, defender, or attack index." << '\n';
        return;
    }

    PokemonCard* attacker = actionCards[attackerIndex];
    PokemonCard* defender = opponent.actionCards[defenderIndex];
    const auto& selectedAttack = attacker->getAttack(attackIndex);

    cout << playerName << " attacking " << opponent.playerName
              << "'s Pokemon " << defender->getCardName()
              << " with the Pokemon " << attacker->getCardName()
              << " with its attack: " << get<2>(selectedAttack) << '\n';

    if (!attacker->canUseAttack(attackIndex)) {
        cout << "Not enough energy to perform the attack." << '\n';
        return;
    }

    const int damage = get<3>(selectedAttack);
    cout << "Reducing " << damage << " from "
              << opponent.playerName << "'s Pokemon's HP" << '\n';
    attacker->performAttack(attackIndex, *defender);

    if (defender->getHP() > 0) {
        cout << "Pokemon " << defender->getCardName()
                  << " is still alive" << '\n';
    } else {
        cout << "Pokemon " << defender->getCardName()
                  << " has fainted" << '\n';
    }
}

void Player::useTrainer(size_t benchIndex) {
    if (benchIndex >= benchCards.size()) {
        cerr << "Invalid trainer card index." << '\n';
        return;
    }
    auto* trainer = dynamic_cast<TrainerCard*>(benchCards[benchIndex]);
    if (!trainer) {
        cerr << "The selected bench card is not a Trainer Card." << '\n';
        return;
    }
    cout << playerName << " is using the Trainer Card to \""
              << trainer->getTrainerEffect() << "\"" << '\n';
    trainer->applyEffect(*this);
}

void Player::healAllActionPokemon() {
    for (PokemonCard* pokemon : actionCards) pokemon->heal();
}

const string& Player::getPlayerName() const { return playerName; }
