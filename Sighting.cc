#include "Sighting.h"
#include "Researcher.h"

const string Sighting::animalTypes[7] =  {"Bird", "Mammal", "Reptile", "Amphibian", "Fish", "Insect", "Arachnid"};

Sighting::Sighting(const string& researcher, const Location& loc, const string& type)
    : researcherId(researcher), loc(loc), animalType(type) {}

Sighting::Sighting(const Researcher& researcher, const string& type)
    : researcherId(researcher.getId()), loc(researcher.getLocation()), animalType(type)
{
}

Sighting::Sighting(const Sighting& other)
    : researcherId(other.researcherId), 
      loc(other.loc), 
      animalType(other.animalType)
{
}

string Sighting::getResearcherId() const{
    return researcherId;
}

string Sighting::getAnimalType() const{
    return animalType;
}

void Sighting::print(){
    cout<<"Animal sighting at ";
    loc.print();
    cout<<" Spotted by researcher: "<<researcherId<<" and of animal type "<<animalType<<endl;
}