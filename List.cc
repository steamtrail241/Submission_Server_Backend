#include "List.h"

List::List(): head(nullptr), tail(nullptr), s(0){}

List::~List(){
    clear();
}

bool List::isEmpty() const{
    return s == 0;
}

int List::getSize() const{
    return s;
}

Sighting* List::removeFirst(){
    if(head == nullptr){return nullptr;}
    Node* root = head;
    head = head->next;
    Sighting* s = root->s;
    delete root;
    this->s--;
    if(head == nullptr){
        tail = nullptr;
    }
    return s;
}

void List::add(Sighting* sight){
    Node* n = new Node(sight, nullptr);
    if(head == nullptr){
        head = n;
        tail = n;
        s = 1;
        return;
    }
    tail->next = n;
    tail = tail->next;
    s++;
}

void List::print() const{
    Node* curr = head;
    if(curr == nullptr){
        return;
    }
    while(curr != nullptr){
        curr->s->print();
        curr = curr->next;
    }
}

void List::getSightingsOf(const string& type, List& out){
    Node* curr = head;
    if(curr == nullptr){
        return;
    }
    while(curr != nullptr){
        if(curr->s->getAnimalType().compare(type) == 0){
            Sighting* copy = new Sighting(*(curr->s));
            out.add(copy);
        }
        curr = curr->next;
    }
}

void List::removeSightingsOf(const string& type, List& out){
    Node* curr = head;
    Node* prev = nullptr;
    if(curr == nullptr){
        return;
    }
    while(curr != nullptr){
        if(curr->s->getAnimalType().compare(type) == 0){
            out.add(curr->s);
            Node* toDelete = curr;
            curr = curr->next;
            if(prev == nullptr){
                head = curr;
            }else{
                prev->next = curr;
            }
            if(curr == nullptr){
                tail = prev;
            }
            delete toDelete;
            s -= 1;
            continue;
        }
        prev = curr;
        curr = curr->next;
    }
}

void List::clear(){
    if(head == nullptr){
        return;
    }
    Node* curr = head;
    Node* prev = nullptr;
    while(curr != nullptr){
        prev = curr;
        curr = curr->next;
        delete prev->s;
        delete prev;
    }
    head = nullptr;
    tail = nullptr;
    s = 0;
}

List::Node::Node(Sighting* s, Node* next): s(s), next(next){}
List::Node::~Node(){}