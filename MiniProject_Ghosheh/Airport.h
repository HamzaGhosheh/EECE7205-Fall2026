
#ifndef AIRPORT_H
#define AIRPORT_H

#include <string>
using namespace std;

class Airport {
public:
    string code;
    string name;
    string city;
    string country;
    string icao;
    double latitude;
    double longitude;

    Airport() {
        code = "";
        name = "";
        city = "";
        country = "";
        icao = "";
        latitude = 0;
        longitude = 0;
    }

    Airport(string c, string n, string ci, string co,
            string ic, double lat, double lon) {
        code = c;
        name = n;
        city = ci;
        country = co;
        icao = ic;
        latitude = lat;
        longitude = lon;
    }
};

#endif
