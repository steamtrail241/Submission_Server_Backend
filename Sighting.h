#ifndef SIGHTING_H
#define SIGHTING_H

#include <string>
#include "Location.h"
// #include "Researcher.h"

using namespace std;

class Researcher;

class Sighting{
    public:
        Sighting(const string& researcher, const Location& loc, const string& type);
        Sighting(const Researcher& researcher, const string& type);
        Sighting(const Sighting& other);
        void print();
        string getResearcherId() const;
        string getAnimalType() const;
        
        static const string animalTypes[7];
        static const int NUM_ANIMAL_TYPES = 7;
    private:
        string researcherId;
        Location loc;
        string animalType;
};


#endif