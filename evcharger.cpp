
#include <iostream>
#include <algorithm>
using namespace std;

int findMinChargers(int totalVehicles, int arrive[], int depart[]) {

    sort(arrive, arrive + totalVehicles);
    sort(depart, depart + totalVehicles);

    int x = 0;
    int y = 0;
    int myCharger = 0;
    int maxChargerCount = 0;

    while (x < totalVehicles && y < totalVehicles) {

        if (arrive[x] < depart[y]) {
            myCharger++;

            if (myCharger > maxChargerCount) {
                maxChargerCount = myCharger;
            }

            x++;
        }
        else {
            myCharger--;
            y++;
        }
    }

    return maxChargerCount;
}

int main() {

    int totalVehicles;
    cin >> totalVehicles;

    int arrive[100];
    int depart[100];

    for (int x = 0; x < totalVehicles; x++) {
        cin >> arrive[x];
    }

    for (int x = 0; x < totalVehicles; x++) {
        cin >> depart[x];
    }

    int finalAnswer = findMinChargers(totalVehicles, arrive, depart);

    cout << "Chargers needed: " << finalAnswer << endl;

    return 0;
}
