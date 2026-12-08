#ifndef TRAINERCARD_H
#define TRAINERCARD_H

#include <string>
#include "Card.h"

using namespace std;

class TrainerCard : public Card {
    private:
        string trainerEffect;
    public:
        TrainerCard(const string& name, const string& effect);
        const string& getTrainerEffect() const;
        void applyEffect(class Player& player) const;
        void displayInfo() const override;
};

#endif