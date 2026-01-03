#ifndef LIST_H
#define LIST_H

#include "Sighting.h"
#include <string>

class List{
    public:
        List();
        ~List();
        bool isEmpty() const;
        int getSize() const;
        Sighting* removeFirst();
        void add(Sighting* sight);
        void print() const;
        void getSightingsOf(const string& type, List& out);
        void removeSightingsOf(const string& type, List& out);
        void clear();
    private:
        class Node{
            public:
                Node(Sighting* s, Node* next);
                ~Node();
                Node* next;
                Sighting* s;
        };
        Node* head;
        Node* tail;
        int s;
};

#endif