#ifndef CARD_H
#define CARD_H

#include <string>
using namespace std;

class Card {
    protected:
        string cardName;
    public:
        explicit Card(const string& name);
        virtual ~Card()=default;
        
        virtual void displayInfo() const = 0;
        const string& getCardName() const;
};
#endif