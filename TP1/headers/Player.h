#ifndef PLAYER_H
#define PLAYER_H

#include <string>
#include "Card.h"
#include "PokemonCard.h"
#include <vector>
#include <cstddef>

using namespace std;

class Player {
    private:
        string playerName;
        vector<Card*> benchCards;
        vector<PokemonCard*> actionCards;
    public:
        explicit Player(const string& name);
        ~Player();

        Player(const Player&) = delete;
        Player& operator=(const Player&) = delete;
        
        void addCardToBench(Card* card);
        void activatePokemonCard(size_t benchIndex);
        void attachEnergyCard(size_t benchIndex, size_t attackIndex);
        void displayBench() const;
        void displayAction() const;
        void attack(size_t attackIndex, size_t attackerIndex,
            Player& opponent, size_t defenderIndex);
        void useTrainer(size_t benchIndex);
        void healAllActionPokemon();

        const string& getPlayerName() const;

};

#endif