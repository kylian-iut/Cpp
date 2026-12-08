#include "headers/TrainerCard.h"
#include "headers/Player.h"
#include <iostream>

using namespace std;

TrainerCard::TrainerCard(const string& name, const string& effect):
    Card(name), trainerEffect(effect) {}

const string& TrainerCard::getTrainerEffect() const { return trainerEffect; }

void TrainerCard::displayInfo() const {
    cout << "Trainer Card - Name: " << cardName
              << ", Effect: " << trainerEffect << '\n';
}

void TrainerCard::applyEffect(Player& player) const {
    if (trainerEffect == "heal all your action pokemon") {
        player.healAllActionPokemon();
    }
}
