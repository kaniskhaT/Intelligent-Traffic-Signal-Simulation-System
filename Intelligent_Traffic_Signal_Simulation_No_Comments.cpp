#include <iostream>
#include <vector>
#include <list>
#include <set>
#include <map>
#include <fstream>
using namespace std;

struct Signal {
    int time;
    string density;
};

struct Road {
    string name;
    int vehicles;
    Signal s;
};

inline int greenTime(int v) {
    if (v == 0) return 0;
    else if (v <= 10) return 10;
    else if (v <= 20) return 20;
    else return 30;
}

void display(int v) {
    cout << "Vehicles: " << v << endl;
}

void update(int &v, int n) {
    v = n;
}

class Traffic {
public:
    virtual void signal(int v) {
        cout << "Green: " << greenTime(v) << " seconds\n";
    }

    virtual ~Traffic() {}
};

class SmartTraffic : public Traffic {
public:
    void signal(int v) override {
        cout << "Smart Green Signal: "
             << greenTime(v) << " seconds\n";
    }
};

int main() {
    int a[3] = {5, 15, 25};
    int history[3][2] = {{5, 6}, {15, 18}, {25, 28}};

    vector<Road> roads;
    list<string> events;
    set<string> names;
    map<string, int> traffic;

    Traffic *t = new SmartTraffic();

    for (int i = 0; i < 3; i++) {
        Road r;

        cout << "Enter road name: ";
        cin >> r.name;

        cout << "Enter vehicles: ";
        cin >> r.vehicles;

        if (r.vehicles >= 0) {
            if (r.vehicles > 20)
                r.s.density = "High";
            else if (r.vehicles > 10)
                r.s.density = "Medium";
            else if (r.vehicles > 0)
                r.s.density = "Low";
            else
                r.s.density = "No Traffic";
        } else {
            cout << "Invalid count\n";
            i--;
            continue;
        }

        r.s.time = greenTime(r.vehicles);

        roads.push_back(r);
        names.insert(r.name);
        traffic[r.name] = r.vehicles;
        events.push_back("Road added");
    }

    for (Road r : roads) {
        cout << "\nRoad: " << r.name;
        cout << "\nVehicles: " << r.vehicles;
        cout << "\nDensity: " << r.s.density;
        cout << "\nGreen time: " << r.s.time << endl;
    }

    t->signal(a[0]);

    display(a[0]);
    update(a[0], 12);

    cout << "Updated: " << a[0] << endl;

    int (*fp)(int) = greenTime;
    cout << "Function pointer: " << fp(15) << endl;

    switch (1) {
        case 1:
            cout << "Traffic signal active\n";
            break;
        default:
            cout << "Inactive\n";
    }

    int i = 0;
    while (i < 2) {
        cout << "Monitoring traffic\n";
        i++;
    }

    int j = 0;
    do {
        cout << "System running\n";
        j++;
    } while (j < 1);

    for (auto x : traffic)
        cout << x.first << " " << x.second << endl;

    ofstream fout("traffic.txt");

    for (Road r : roads)
        fout << r.name << " " << r.vehicles << endl;

    fout.close();

    ifstream fin("traffic.txt");
    string name;
    int v;

    while (fin >> name >> v)
        cout << name << " " << v << endl;

    fin.close();

    delete t;

    return 0;
}
