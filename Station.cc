#include "Station.h"

int Station::nextId = 1;

Station::Station(const Location& loc): Entity(code, nextId++, loc){}

void Station::print(){
    cout<<"Station Data:"<<endl;
    Entity::print();
}

void Station::resetId(){
    nextId = 1;
}