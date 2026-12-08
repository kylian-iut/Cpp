#ifndef ENERGYCARD_H
#define ENERGYCARD_H

#include <string>
#include "Card.h"

using namespace std;

class EnergyCard : public Card {
    private:
        string energyType;
    public:
        explicit EnergyCard(const string& type);
        void displayInfo() const override;
        const string& getEnergyType() const;
};

#endif