#ifndef SKIPLIST_H
#define SKIPLIST_H

#include <string>
#include <cstdlib>
#include "Entity.h"
#include "Sighting.h"
#include <fstream>
#include "Station.h"

using namespace std;

class SkipList{
    public:
        SkipList();
        ~SkipList();
        bool add(Entity* e);
        bool remove(Entity* e);
        Entity* get(int i);
        Entity* getById(const string& id);
        int size();
        // void print(ostream& out);
        // bool check();
        // void freeData();
        int getHeight();
        class Node{
            public:
                Entity* e;
                Node** next;
                int* numSkips;
                int h;
                bool isSent;
                Node(Entity* value, int height, bool sent = false): e(value), h(height){
                    next = new Node*[100];
                    numSkips = new int[100];
                    for(int i = 0; i<100; i++){
                        numSkips[i] = 0;
                        next[i] = nullptr;
                    }
                    isSent = sent;
                }
                ~Node(){
                    delete [] next;
                    delete [] numSkips;
                }
        };

    private:
        Node* s;
        int h;
        int n;
        Node** stack;
        int* istack;
        int pickHeight();
        Station* findClosestStation(const Location& loc);
};

#endif