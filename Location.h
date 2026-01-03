#ifndef LOCATION_H
#define LOCATION_H

#include <iostream>
#include <string>

using namespace std;

class Location {
    public:
        Location(int x=0, int y=0);
        void setLocation(int x, int y);
        int getX() const{return x;}
        int getY() const{return y;}
        int getDistance(const Location& l) const;
        void print() const;
        int x, y;
};

#endif