#ifndef STATION_H
#define STATION_H

#include "Entity.h"

class Station : public Entity{
    public:
        Station(const Location& loc);
        void print();
        static const char code = 'S';
        static int nextId;
        static void resetId();
};

#endif