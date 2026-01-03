#ifndef RESEARCH_H
#define RESEARCH_H

#include "Entity.h"

class Researcher : public Entity{
    public:
        Researcher(const string& name, const Location& loc);
        void setLocation(const Location& loc);
        void print();
        static const char code = 'R';
        static int nextId;
        static void resetId();
    private:
        string name;
};

#endif