#include "headers/EnergyCard.h"
#include <iostream>

using namespace std;

EnergyCard::EnergyCard(const string& type)
    : Card("Energy"), energyType(type) {}

const string& EnergyCard::getEnergyType() const { return energyType; }

void EnergyCard::displayInfo() const {
    cout << "Energy Card - Type: " << energyType << '\n';
}