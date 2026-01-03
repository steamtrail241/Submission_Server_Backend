#ifndef CONSERVATION_H
#define CONSERVATION_H

#include <vector>
#include "Researcher.h"
#include "Station.h"

class Conservation {
private:
    vector<Researcher*> researchers;
    vector<Station*> stations;
    
    Station* findClosestStation(const Location& loc);
    
public:
    Conservation();
    ~Conservation();
    void addResearcher(const string& name, const Location& loc);
    void addStation(const Location& loc);
    bool recordSighting(const Sighting& s);
    bool recordSighting(const string& researcherId, const string& animalType);
    void moveResearcher(const string& id, const Location& loc);
    bool getSightingsHistory(const string& id, const List*& sightings);
    void getSightingsOf(const string& animalType, List& outputList);
    void resetIds();
    void printStations();
    void printResearchers();
    Station* getStation(const string& id);
    Researcher* getResearcher(const string& id);
};

#endif