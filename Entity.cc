#include "Entity.h"

Entity::Entity(char c, int i, Location loc): loc(loc){
    id = string(1, c) + to_string(i);
}

List* Entity::sightingHistory(){
    return &sightings;
}

Location Entity::getLocation() const{
    return loc;
}

bool Entity::addSighting(const Sighting& s){
    Sighting* toAdd = new Sighting(s);
    sightings.add(toAdd);
    return true;
}

int Entity::getNumSightings(){
    return sightings.getSize();
}

void Entity::print(){
    cout<<"ID: \t\t"<<id<<endl;
    cout<<"Location: \t";
    loc.print();
    cout<<"Number of Sightings: "<<sightings.getSize()<<endl;
    cout<<"==========Sightings=========="<<endl;
    sightings.print();
}

string Entity::getId() const{
    return id;
}

Entity::~Entity(){
    // Destructor - List will clean up its own sightings
}