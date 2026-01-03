#ifndef ENTITY_H
#define ENTITY_H

#include <string>
#include "Location.h"
#include "Sighting.h"
#include "List.h"
#include <stdio.h>

using namespace std;

class Entity{
    protected:
        string id;
        Location loc;
    private:
        List sightings;
    public:
        Entity(char c, int i, Location loc);
        virtual ~Entity();
        List* sightingHistory();
        Location getLocation() const;
        bool addSighting(const Sighting& s);
        int getNumSightings();
        string getId() const;
        virtual void print();
};

#endif