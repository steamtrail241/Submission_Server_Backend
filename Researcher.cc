#include "Researcher.h"

int Researcher::nextId = 1;

Researcher::Researcher(const string& name, const Location& loc): Entity(code, nextId++, loc), name(name){}

void Researcher::setLocation(const Location& nloc){
    loc.setLocation(nloc.getX(), nloc.getY());
}

void Researcher::print(){
    cout<<"Researcher Name: "<<name<<endl;
    Entity::print();
}

void Researcher::resetId(){
    nextId = 1;
}