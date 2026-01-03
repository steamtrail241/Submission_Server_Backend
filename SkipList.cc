#include "SkipList.h"

SkipList::SkipList(){
    s = new SkipList::Node(nullptr, 0, true);
    h = 0;
    n = 0;
    stack = new Node*[100];
    istack = new int[100];
}

SkipList::~SkipList(){
    cout<<"dtor for skiplist"<<endl;
    Node* u = s;
    while(u != nullptr){
        Node* p = u;
        u = u->next[0];
        if(p->e != nullptr){
            delete p->e;
        }
        delete p;
    }
    delete [] stack;
    delete [] istack;
}

bool SkipList::add(Entity* e){
    Node* u = s;
    int r = h;
    int traversed = -1;

    // Start at the top level and move down
    while(r >= 0){

        // Keep traversing down this level untill you get to the node before target.
        while(u->next[r] != nullptr && e->getId() > u->next[r]->e->getId())
        {
            traversed += u->numSkips[r];
            u = u->next[r];
        }
        // Id is already in this list so return false (duplicate items not allowed)
        if(u->next[r] != nullptr && u->next[r]->e->getId() == e->getId())
        {
            return false;
        }
        // Add current node  to the stack and track traversed
        stack[r] = u;
        istack[r--] = traversed;
    }
    // Create new Node and record previous level
    int previousHeight = h;
    Node* w = new Node(e, pickHeight());

    // Update the height to the new height and update sentinal's skips
    while(h < w->h)
    {
        stack[++h] = s;  // Add sentinal to stack
        istack[h] = traversed;  // Set that node to -1
        // Set skips to traversed + 2.
        // Once for sentinal -> first node & once for prev node -> curr node.
        s->numSkips[h] = traversed + 2;
        // Set sentinal's height to the new height
        s->h = w->h;
    }

    // Loop through and update pointers and skips
    for(int i = 0; i<h+1; i++)
    {

        // If current level is below the new height update pointers
        if(i<=w->h)
        {
            w->next[i] = stack[i]->next[i];
            stack[i]->next[i] = w;
        }

        // If current level skips the new node update skips
        if(i > w->h)
        {
            stack[i]->numSkips[i] += 1;
        }
        else
        {
            // If node is not new end for level update skips
            if(w->next[i] != nullptr)
            {
                w->numSkips[i] = stack[i]->numSkips[i] + 1 - (traversed + 1 - istack[i]);
            }
            // If new node is less than current height skip it.
            if(i>previousHeight){continue;}
            // Update skips.
            stack[i]->numSkips[i] = traversed + 1 - istack[i];
        }
    }
    n++;
    return true;
}

bool SkipList::remove(Entity* e){
    bool removed = false;
    Node* u = s;
    int r = h;
    // Start on the top level and work down
    while(r >= 0){

        // Keep traversing down this level untill you get to the node before target.
        while(u->next[r] != nullptr && e->getId() > u->next[r]->e->getId())
        {
            u = u->next[r];
        }

        // If this level skips the node, update the numskips.
        if(u->next[r] != nullptr && u->next[r]->e->getId() != e->getId())
        {
            u->numSkips[r] -= 1;
        }

        // Check if the node after this node is exactly the target node
        if(u->next[r] != nullptr && u->next[r]->e->getId() == e->getId())
        {
            removed = true;

            // If the level only consists of the sentinal after deletion lower height
            if(u->isSent == true && u->next[r]->next[r] == nullptr)
            {
                h--;
            }
            else
            {
                // If this is the new end of this level update skips
                if(u->next[r]->next[r] == nullptr)
                {
                    u->numSkips[r] = 0;
                }
                // Update pointers and skips
                else
                {
                    u->numSkips[r] += u->next[r]->numSkips[r];
                    u->numSkips[r] -= 1;
                }
            }

            Node* toDelete = u->next[r];
            // Update the next pointer
            u->next[r] = u->next[r]->next[r];
            
            // if this is level 0 the fully delete node from memory
            if(r == 0)
            {
                delete toDelete;
            }
        }
        r--;
    }
    if(removed){n--;};
    return removed;
}


Entity* SkipList::get(int i){
    // If index is past length return null
    if(i>=n || i<0){return nullptr;}
    int traversed = -1;
    Node* u = s;
    int r = h;

    // Start at top level and move down
    while(r >= 0){

        // Move to the end of current level (before index) and update traversed.
        while(u->next[r] != nullptr && traversed + u->numSkips[r] <= i)
        {
            traversed += u->numSkips[r];
            u = u->next[r];
        }
        if(traversed == i){return u->e;}
        r--;
    }
    return nullptr;
}

Entity* SkipList::getById(const string& id){
    if(n == 0){return nullptr;}
    Node* u = s->next[0]; // Start at first actual node, not sentinel
    
    // Simple linear search through level 0
    while(u != nullptr){
        if(u->e->getId() == id){
            return u->e;
        }
        u = u->next[0];
    }
    return nullptr;
}

int SkipList::getHeight(){
    return h;
}

int SkipList::size(){
    return n;
}

int SkipList::pickHeight(){
    int count = 0;
    int random = rand() % 2;
    while(random != 0 && count < 99){
        count ++;
        random = rand() % 2;
    }
    return count;
}

Station* SkipList::findClosestStation(const Location& loc){
    int smallest = -1;
    Node* ns = nullptr;
    Node* curr = s->next[0];
    while(curr != nullptr){
        if(curr->e->getId().find('S') != string::npos){
            int distance = loc.getDistance(curr->e->getLocation());
            if(smallest == -1 || distance < smallest){
                smallest = distance;
                ns = curr;
            }
        }
        curr = curr->next[0];
    }
    if(ns == nullptr){return nullptr;}
    return dynamic_cast<Station*>(ns->e);
}