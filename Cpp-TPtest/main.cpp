#include <iostream>
#include "Main.h"
#include "Compressor.h"
#include "Conveyor.h"
#include "Intervention.h"
#include "Pump.h"
#include "Equipment.h"

using namespace std;

int main()
{
    Pump pump1 = Pump("eqp-0001", "KSB-220", "Atelier Nord", "2027-03-14", 2019, 19200, 4, false, 2);
    pump1.printInfo();
    Intervention intv1 = Intervention("2026-03-14", "Bob", 2.5, true);
    pump1->addIntervention(intv1);

    Conveyor conv1 = Conveyor("eqp-0002", "CONV-BELT", "Atelier Sud", "2027-01-29", 2025, 1200, 1, true, 80);
    conv1.printInfo();
    Intervention intv2 = Intervention("2026-06-03", "Jean", 0.25, false);
    conv1->addIntervention(intv2);
}
