#ifndef MAINTENANCEPLAN_H
#define MAINTENANCEPLAN_H
#include "Equipment.h"


class MaintenancePlan
{
    public:
        MaintenancePlan();
        virtual ~MaintenancePlan();

        vector<Equipment> listEquipments();
        void addEquipment(Equipment equip);
        Equipment searchEquipmentById(int id);
        void removeEquipmentById(int id);
        double averageOperatingHoursByType();
        vector<Equipment> dueBefore(string date);

    protected:

    private:
        string name;
        static int MAX_EQUIPMENTS;
        vector<Equipment*> equipments;
};

#endif // MAINTENANCEPLAN_H
