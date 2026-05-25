#define _CRT_SECURE_NO_WARNINGS
#include "workerspiski.h"
#include <cstring>
#include <iostream>
using namespace std;

worker::worker() : ICS(0) { name[0] = '\0'; role[0] = '\0'; }

worker::worker(const char* n, const char* r, int ics) : ICS(ics) {
    strcpy(name, n);
    strcpy(role, r);
}

worker::worker(const worker& w) : ICS(w.ICS) {
    strcpy(name, w.name);
    strcpy(role, w.role);
}

worker::~worker() {}

int worker::getICS() const {
    return ICS;
}

worker& worker::operator=(const worker& w) {
    if (this != &w) {
        strcpy(name, w.name);
        strcpy(role, w.role);
        ICS = w.ICS;
    }
    return *this;
}

bool worker::operator<(const worker& other) const {
    return this->ICS < other.ICS;
}

bool worker::operator==(const worker& other) const {
    return (strcmp(this->name, other.name) == 0);
}

bool worker::operator!=(const worker& other) const {
    return !(*this == other);
}

ostream& operator<<(ostream& os, const worker& w) {
    return os << w.name << " " << w.role << " " << w.ICS;
}

istream& operator>>(istream& is, worker& w) {
    return is >> w.name >> w.role >> w.ICS;
}