#include "Conservation.h"
#include <limits>
#include <cmath>

Conservation::Conservation() {}

Conservation::~Conservation() {
    // Clean up dynamically allocated Researchers
    for (size_t i = 0; i < researchers.size(); ++i) {
        delete researchers[i];
    }
    // Clean up dynamically allocated Stations
    for (size_t i = 0; i < stations.size(); ++i) {
        delete stations[i];
    }
}

void Conservation::addResearcher(const string& name, const Location& location) {
    Researcher* r = new Researcher(name, location);
    researchers.push_back(r);
}

void Conservation::addStation(const Location& location) {
    Station* s = new Station(location);
    stations.push_back(s);
}

bool Conservation::recordSighting(const Sighting& sighting) {
    // Find the researcher
    Researcher* researcher = getResearcher(sighting.getResearcherId());
    if (researcher == nullptr) {
        return false;
    }
    
    // Add sighting to researcher
    researcher->addSighting(sighting);
    
    // Find closest station to researcher
    Station* closestStation = findClosestStation(researcher->getLocation());
    if (closestStation != nullptr) {
        closestStation->addSighting(sighting);
    }
    
    return true;
}

bool Conservation::recordSighting(const string& researcherId, const string& animalType) {
    // Find the researcher
    Researcher* researcher = getResearcher(researcherId);
    if (researcher == nullptr) {
        return false;
    }
    
    // Create a sighting with researcher's current location
    Sighting sighting(researcherId, researcher->getLocation(), animalType);
    
    // Record it
    return recordSighting(sighting);
}

void Conservation::moveResearcher(const string& id, const Location& location) {
    Researcher* researcher = getResearcher(id);
    if (researcher == nullptr) {
        cout << "Could not find researcher with id: " << id << endl;
        return;
    }
    researcher->setLocation(location);
}

bool Conservation::getSightingsHistory(const string& id, const List*& sightings) {
    // Try to find as a researcher first
    Researcher* researcher = getResearcher(id);
    if (researcher != nullptr) {
        sightings = researcher->sightingHistory();
        return true;
    }
    
    // Try to find as a station
    Station* station = getStation(id);
    if (station != nullptr) {
        sightings = station->sightingHistory();
        return true;
    }
    
    return false;
}

void Conservation::getSightingsOf(const string& animalType, List& outputList) {
    // Collect from all researchers (to avoid duplicates, we only get from researchers)
    for (size_t i = 0; i < researchers.size(); ++i) {
        List* history = researchers[i]->sightingHistory();
        history->getSightingsOf(animalType, outputList);
    }
}

void Conservation::resetIds() {
    Station::resetId();
    Researcher::nextId = 1;
}

void Conservation::printStations() {
    for (size_t i = 0; i < stations.size(); ++i) {
        stations[i]->print();
        cout << endl;
    }
}

void Conservation::printResearchers() {
    for (size_t i = 0; i < researchers.size(); ++i) {
        researchers[i]->print();
        cout << endl;
    }
}

Station* Conservation::getStation(const string& id) {
    for (size_t i = 0; i < stations.size(); ++i) {
        if (stations[i]->getId() == id) {
            return stations[i];
        }
    }
    return nullptr;
}

Researcher* Conservation::getResearcher(const string& id) {
    for (size_t i = 0; i < researchers.size(); ++i) {
        if (researchers[i]->getId() == id) {
            return researchers[i];
        }
    }
    return nullptr;
}

Station* Conservation::findClosestStation(const Location& loc) {
    if (stations.empty()) {
        return nullptr;
    }
    
    Station* closest = stations[0];
    int minDistance = loc.getDistance(closest->getLocation());
    
    for (size_t i = 1; i < stations.size(); ++i) {
        int distance = loc.getDistance(stations[i]->getLocation());
        if (distance < minDistance) {
            minDistance = distance;
            closest = stations[i];
        }
    }
    
    return closest;
}