#pragma once
#include <iostream>
#include <fstream>
#include <cstring>
using namespace std;

class worker {
private:
    char name[50];
    char role[50];
    int ICS;
public:
    worker();
    worker(const char*, const char*, int);
    worker(const worker& w);
    ~worker();
    int getICS() const;
    const char* getName() const { return name; }
    const char* getRole() const { return role; }

    bool operator<(const worker& other) const;
    bool operator==(const worker& other) const;
    bool operator!=(const worker& other) const;
    worker& operator=(const worker& b);

    friend ostream& operator<<(ostream& os, const worker& w);
    friend istream& operator>>(istream& is, worker& w);
};