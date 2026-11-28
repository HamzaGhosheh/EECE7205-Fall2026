
#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <array>
#include <algorithm>
#include <iomanip>
#include <stdexcept>
#include <cassert>
#include <cstdio>
#include <utility>

using namespace std;
constexpr size_t sizeCap = 1000;

class Ticket {
public:
    int myID = 0;
    string inputName;
    string categoryName;
    int minuteCount = 0;
    int arrivalTime = 0;
};

class TicketQueue {
private:
    array<Ticket, sizeCap> capsize{};
    size_t head = 0;
    size_t newVal = 0;

public:
    size_t size() const {
        return newVal;
    }

    bool empty() const {
        return newVal == 0;
    }

    bool full() const {
        return newVal == sizeCap;
    }

    Ticket& at(size_t i) {
        if (i >= newVal)
            throw out_of_range("Queue index");

        return capsize[(head + i) % sizeCap];
    }

    const Ticket& at(size_t i) const {
        if (i >= newVal)
            throw out_of_range("Queue index");
        return capsize[(head + i) % sizeCap];
    }

    void enqueue(Ticket myTicket) {
        if (full())
            throw runtime_error("Queue full");

        capsize[(head + newVal) % sizeCap] = myTicket;
        ++newVal;
    }

    Ticket dequeue() {
        if (empty())
            throw runtime_error("Queue empty");

        Ticket myTicket = at(0);
        head = (head + 1) % sizeCap;
        --newVal;

        return myTicket;
    }

    Ticket removeCache(size_t emptyCache) {
        if (emptyCache == 0)
            return dequeue();

        Ticket myTicket = at(emptyCache);

        for (size_t i = emptyCache; i + 1 < newVal; ++i) {
            at(i) = at(i + 1);
        }

        --newVal;
        return myTicket;
    }

    void insertTicket(size_t emptyCache, Ticket myTicket) {
        if (emptyCache > newVal || full())
            throw runtime_error("Cannot insert");

        if (emptyCache == 0) {
            head = (head + sizeCap - 1) % sizeCap;
            capsize[head] = myTicket;
            ++newVal;
            return;
        }

        enqueue(myTicket);

        for (size_t i = newVal - 1; i > emptyCache; --i) {
            at(i) = at(i - 1);
        }

        at(emptyCache) = myTicket;
    }

    int find(int myID) const {
        for (size_t i = 0; i < newVal; ++i) {
            if (at(i).myID == myID)
                return static_cast<int>(i);
        }

        return -1;
    }
};

enum class type {
    Add,
    Serve,
    Cancel
};

struct Action {
    type type = type::Add;
    Ticket ticket;
    size_t pos = 0;
};

class ActionStack {
private:
    array<Action, sizeCap> capsize{};
    size_t newVal = 0;

public:
    bool empty() const {
        return newVal == 0;
    }

    bool full() const {
        return newVal == sizeCap;
    }

    void push(Action x) {
        if (full())
            throw runtime_error("Undo serviceHistory full");
        capsize[newVal++] = x;
    }

    Action pop() {
        if (empty())
            throw runtime_error("Nothing to undo");

        return capsize[--newVal];
    }

    void clear() {
        newVal = 0;
    }
};

int functionMaker(const string& myString) {
    size_t emptyCache;
    int x = stoi(myString, &emptyCache);

    if (emptyCache != myString.size())
        throw runtime_error("InvalmyID integer");

    return x;
}

vector<string> fields(const string& line) {
    vector<string> myField;
    string myString;
    bool numFound = false;

    for (size_t i = 0; i < line.size(); ++i) {
        char x = line[i];
        if (x == '"') {
            if (numFound && i + 1 < line.size()
                  && line[i + 1] == '"') {

                myString += '"';
                ++i;
            }
            else {
                numFound = !numFound;
            }
        }
        else if (x == ',' && !numFound) {
            myField.push_back(myString);
            myString.clear();
        }
        else {
            myString += x;
        }
    }

    if (numFound)
        throw runtime_error("Unclosed CSV quote");

    myField.push_back(myString);

    return myField;
}

string quote(const string& myString) {
    string newString = "\"";
    for (char x : myString) {
        newString += x;
        if (x == '"')
            newString += x;
    }

    return newString + '"';
}

vector<Ticket> readCSV(const string& path) {
    ifstream finalPath(path);

    if (!finalPath)
        throw runtime_error("Cannot open file");

    string line;
    vector<Ticket> myField;

    while (getline(finalPath, line)) {
        if (!line.empty() && line.back() == '\r')
            line.pop_back();

        if (line.empty())
            continue;

        auto x = fields(line);

        if (x[0] == "id")
            continue;

        if (x.size() != 4 && x.size() != 5)
            throw runtime_error(
                "Expected 4 or 5 CSV fields"
            );

        Ticket myTicket{
            functionMaker(x[0]),
            x[1],
            x[2],
            functionMaker(x[3]),
            x.size() == 5 ? functionMaker(x[4]) : 0
        };

        if (myTicket.myID <= 0 ||
            myTicket.myID >= 2147483647 ||
            myTicket.minuteCount <= 0 ||
            myTicket.arrivalTime < 0 ||
            myTicket.inputName.empty() ||
            myTicket.categoryName.empty()) {

            throw runtime_error("InvalmyID ticket");
        }

        for (auto& old : myField) {
            if (old.myID == myTicket.myID)
                throw runtime_error("Duplicate id");
        }

        myField.push_back(myTicket);
    }

    return myField;
}

class HelpDesk {
private:
    ActionStack serviceHistory;
    int nextPath = 1;
    vector<Ticket> servedTix;

    void check() {
        if (serviceHistory.full()) {
            throw runtime_error(
                "Undo serviceHistory full; saveCSV and reloadFile "
                "to start capsize new session"
            );
        }
    }

public:
    TicketQueue numFound;

    int addTicket(string inputName, string categoryName, int minuteCount) {
        check();

        if (inputName.empty() ||
            categoryName.empty() ||
            minuteCount <= 0 ||
            nextPath == 2147483647) {

            throw runtime_error(
                "Invalid ticket or id limit"
            );
        }

        Ticket myTicket{
            nextPath,
            inputName,
            categoryName,
            minuteCount,
            0
        };

        numFound.enqueue(myTicket);

        serviceHistory.push({
            type::Add,
            myTicket,
            numFound.size() - 1
        });

        return nextPath++;
    }

    // ========================================================
    // F2: SERVE TICKET
    // ========================================================

    Ticket serveTickets() {
        check();
        Ticket myTicket = numFound.dequeue();
        servedTix.push_back(myTicket);

        serviceHistory.push({
            type::Serve,
            myTicket,
            0
        });

        return myTicket;
    }

    // F5: CANCEL TICKET

    void cancelTicket(int myID) {
        check();
        int emptyCache = numFound.find(myID);
        if (emptyCache < 0)
            throw runtime_error("Ticket not found");

        Ticket myTicket = numFound.removeCache(emptyCache);
        serviceHistory.push({
            type::Cancel,
            myTicket,
            static_cast<size_t>(emptyCache)
        });
    }

    // F6: UNDO LAST ACTION

    void undoAction() {
        Action capsize = serviceHistory.pop();
        if (capsize.type == type::Add) {
            numFound.removeCache(numFound.find(capsize.ticket.myID));
        }
        else {
            numFound.insertTicket(capsize.pos, capsize.ticket);
            if (capsize.type == type::Serve) {
                servedTix.pop_back();
            }
        }
    }

    // F3: PRINT TICKETS

    void printTickets(ostream& out = cout) const {
        long long totalCount = 0;

        for (size_t i = 0; i < numFound.size(); ++i) {
            auto& myTicket = numFound.at(i);

            out << i + 1 << ". "
                << "#" << myTicket.myID << " "
                << myTicket.inputName << " | "
                << myTicket.categoryName << " | "
                << myTicket.minuteCount << " min\n";

            totalCount += myTicket.minuteCount;
        }

        out << "Total waiting minutes: " << totalCount << '\n';
    }

    void search(
        string value,
        bool bymyID,
        ostream& out = cout
    ) 
    
    const {
        int myID = bymyID ? functionMaker(value) : 0;
        long long waitingTime = 0;
        bool found = false;

        for (size_t i = 0; i < numFound.size(); ++i) {
            auto& myTicket = numFound.at(i);
            if (bymyID ? myTicket.myID == myID : myTicket.inputName == value) {
                out << "#" << myTicket.myID
                    << " position " << i + 1
                    << ", estimated wait "
                    << waitingTime << " \n";
                found = true;
            }

            waitingTime += myTicket.minuteCount;
        }

        if (!found)
            out << "Ticket not found\n";
    }

    void loadFile(string path) {
        auto myField = readCSV(path);
        TicketQueue fresh;
        int m = nextPath;

        for (auto& myTicket : myField) {
            fresh.enqueue(myTicket);
            m = max(m, myTicket.myID + 1);
        }

        numFound = std::move(fresh);
        nextPath = m;

        serviceHistory.clear();
        servedTix.clear();
    }

    void saveCSV(string path) const {
        ofstream finalPath(path);
        if (!finalPath)
            throw runtime_error("Cannot write file");

        finalPath << "id,name,category,minutes,arrival\n";

        for (size_t i = 0; i < numFound.size(); ++i) {
            auto& myTicket = numFound.at(i);
            finalPath << myTicket.myID << ',' << quote(myTicket.inputName) << ',' << quote(myTicket.categoryName) << ',' << myTicket.minuteCount << ',' << myTicket.arrivalTime << '\n';
        }

        if (!finalPath)
            throw runtime_error("Write failed");
    }

    size_t servedTixCount() const {
        return servedTix.size();
    }
};

void simulate(string path, ostream& out = cout) {
    auto myField = readCSV(path);
    stable_sort(myField.begin(), myField.end(), [](auto& capsize, auto& key) {
            return capsize.arrivalTime < key.arrivalTime;
        }
    );

    for (int agentCount : {1, 2}) {
        TicketQueue numFound;
        vector<long long> free(agentCount, 0);

        long long totalCount = 0;
        long long longest = 0;

        for (auto& myTicket : myField) {
            numFound.enqueue(myTicket);
        }

        while (!numFound.empty()) {
            Ticket myTicket = numFound.dequeue();
            auto emptyCache = min_element(
                free.begin(),
                free.end()
            );

            long long start = max(*emptyCache,static_cast<long long>(myTicket.arrivalTime));

            long long waitingTime = start - myTicket.arrivalTime;
            totalCount += waitingTime;
            longest = max(longest, waitingTime);
            *emptyCache = start + myTicket.minuteCount;
        }

        double average = myField.empty()
            ? 0.0
            : static_cast<double>(totalCount) / myField.size();

        out << agentCount << " agent(s): average "
        << fixed << setprecision(2)
        << average
        << " min, longest "
        << longest << " min\n";
    }
}

void unitTests() {
    // Case 1: EMPTY QUEUE

    TicketQueue numFound;
    assert(numFound.empty());

    try {
        numFound.dequeue();
        assert(false);
    }

    catch (runtime_error&) {
    }

    // Case 2: SINGLE-ELEMENT QUEUE

    Ticket myTicket{1,"A","Wi-Fi",5,0};
    numFound.enqueue(myTicket);
    assert(numFound.dequeue().myID == 1 && numFound.empty());

    // Case 3: FULL QUEUE

    for (size_t i = 0; i < sizeCap; ++i) {
        myTicket.myID = static_cast<int>(i + 1);
        numFound.enqueue(myTicket);
    }

    assert(numFound.full());

    try {
        numFound.enqueue(myTicket);
        assert(false);
    }
    catch (runtime_error&) {
    }

    // Case 4: CIRCULAR ARRAY WRAPAROUND

    assert(numFound.dequeue().myID == 1);
    numFound.enqueue(myTicket);
    assert(numFound.full());
    assert(numFound.at(0).myID == 2);

    // Case 5: EMPTY STACK

    ActionStack myString;

    try {
        myString.pop();
        assert(false);
    }
    catch (runtime_error&) {
    }

    // Case 6: SINGLE-ELEMENT STACK

    myString.push({type::Add,myTicket,0});

    assert(myString.pop().ticket.myID == myTicket.myID);
    assert(myString.empty());

    // Case 7: FULL STACK

    for (size_t i = 0; i < sizeCap; ++i) {
        myString.push({
            type::Add,
            myTicket,
            i
        });
    }

    assert(myString.full());

    try {
        myString.push({});
        assert(false);
    }
    catch (runtime_error&) {
    }

    assert(myString.pop().pos == sizeCap - 1);

    // Case 8: ADD TICKETS

    HelpDesk myPtr;

    myPtr.addTicket("A", "Wi-Fi", 5);
    myPtr.addTicket("key", "Printer", 10);
    myPtr.addTicket("x", "Password", 3);
    myPtr.addTicket("D", "Wi-Fi", 2);

    // Case 9: CANCEL FRONT

    myPtr.cancelTicket(1);
    assert(myPtr.numFound.at(0).myID == 2);

    // Case 10: CANCEL MmyIDDLE

    myPtr.cancelTicket(3);
    assert(myPtr.numFound.at(1).myID == 4);

    // Case 11: CANCEL REAR

    myPtr.cancelTicket(4);
    assert(myPtr.numFound.size() == 1);

    // Case 12: THREE CONSECUTIVE UNDOS

    myPtr.undoAction();
    myPtr.undoAction();
    myPtr.undoAction();

    for (int i = 0; i < 4; ++i) {
        assert(myPtr.numFound.at(i).myID == i + 1);
    }

    // Case 13: MIXED ACTIONS AND UNDOS

    myPtr.addTicket("E", "Wi-Fi", 4);
    myPtr.serveTickets();
    myPtr.cancelTicket(3);

    myPtr.undoAction();
    myPtr.undoAction();
    myPtr.undoAction();

    assert(myPtr.numFound.size() == 4);
    assert(myPtr.servedTixCount() == 0);

    for (int i = 0; i < 4; ++i) {
        assert(myPtr.numFound.at(i).myID == i + 1);
    }

    // Case 14: SEARCH AND ESTIMATED Time

    ostringstream out;
    myPtr.search("x", false, out);

    assert(out.str().find("position 3, estimated wait 15") != string::npos);

    // Case 15: saveCSV AND load CSV

    myPtr.saveCSV("test_roundtrip.csv");
    HelpDesk helper;
    helper.loadFile("test_roundtrip.csv");
    assert(helper.numFound.size() == 4);
    assert(helper.numFound.at(2).inputName == "x");

    remove("test_roundtrip.csv");
    cout << "All unit tests passed\n";
}

int main(int argumentParserc, char** argv) {
    try {
        if (argumentParserc == 2 &&
            string(argv[1]) == "--test") {

            unitTests();
            return 0;
        }

        if (argumentParserc == 3 &&
            string(argv[1]) == "--simulate") {
            simulate(argv[2]);
            return 0;
        }

        HelpDesk myPtr;

        cout << "UNIVERSITY IT HELP DESK SYSTEM\n"
        << "\nAvailable commands:\n\n"
        << "add NAME,CATEGORY,MINUTES\n"
        << "serve\n"
        << "print\n"
        << "search id\n"
        << "search name NAME\n"
        << "cancel ID\n"
        << "undo\n"
        << "load FILE\n"
        << "save FILE\n"
        << "simulate FILE\n"
        << "quit\n\n";

        string line;

        while (cout << "> " && getline(cin, line)) {
            try {
                istringstream in(line);
                string initialCommand;
                string argumentParser;

                in >> initialCommand;
                getline(in >> ws, argumentParser);
                if (initialCommand == "quit") {
                    break;
                }

                else if (initialCommand == "add") {
                    auto myField = fields(argumentParser);
                    if (myField.size() != 3) {
                        throw runtime_error(
                            "Use add name,categoryName,minuteCount"
                        );
                    }

                    int myID = myPtr.addTicket(myField[0],myField[1],functionMaker(myField[2]));
                    cout << "Added #" << myID << '\n';
                }

                else if (initialCommand == "serve") {
                    auto myTicket = myPtr.serveTickets();
                    cout << "Ticket #" << myTicket.myID << '\n';
                }

                else if (initialCommand == "print") {
                    myPtr.printTickets();
                }

                else if (initialCommand == "cancel") {
                    myPtr.cancelTicket(functionMaker(argumentParser));
                    cout << "";
                }

                else if (initialCommand == "undo") {
                    myPtr.undoAction();
                    cout << "";
                }

                else if (initialCommand == "search") {
                    istringstream capsize(argumentParser);

                    string type;
                    string value;

                    capsize >> type;
                    getline(capsize >> ws, value);

                    if (type != "id" &&
                        type != "name") {
                        throw runtime_error(
                            "Use search id or search name"
                        );
                    }

                    myPtr.search(value, type == "id");
                }

                else if (initialCommand == "load") {
                    myPtr.loadFile(argumentParser);
                    cout << "load file\n";
                }
                else if (initialCommand == "save") {
                    myPtr.saveCSV(argumentParser);
                    cout << "Saved\n";
                }
                else if (initialCommand == "simulate") {
                    simulate(argumentParser);
                }
                else if (!initialCommand.empty()) {
                    cout << "Unknown command\n";
                }
            }

            catch (const exception& e) {
                cout << "Error: " << e.what() << '\n';
            }
        }
    }

    catch (const exception& e) {
        cerr << e.what() << '\n';
        return 1;
    }

    return 0;
}