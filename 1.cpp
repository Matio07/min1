#include <iostream>
#include <vector>
#include <string>
using namespace std;

class Time {
public:
    int hour, minute;
    Time(int h=0, int m=0) { hour=h; minute=m; }

    bool operator<(const Time &t) const {
        if(hour != t.hour) return hour < t.hour;
        return minute < t.minute;
    }

    bool operator==(const Time &t) const {
        return hour==t.hour && minute==t.minute;
    }

    int operator-(const Time &t) const {
        return (hour*60 + minute) - (t.hour*60 + t.minute);
    }
};

class TimeInterval {
public:
    Time start, end;
    TimeInterval(Time s=Time(), Time e=Time()) { start=s; end=e; }

    bool overlaps(const TimeInterval &t) const {
        return !(end < t.start || t.end < start);
    }

    int duration() { return end - start; }

    TimeInterval merge(const TimeInterval &t) {
        Time ns = (start < t.start ? start : t.start);
        Time ne = (end < t.end ? t.end : end);
        return TimeInterval(ns, ne);
    }

    bool operator<(const TimeInterval &t) const { return start < t.start; }
    bool operator==(const TimeInterval &t) const { return start==t.start && end==t.end; }
    TimeInterval operator+(const TimeInterval &t) { return overlaps(t) ? merge(t) : *this; }
};

class Resource {
public:
    int id;
    string name;
    vector<TimeInterval> schedule;

    Resource(int i=0, string n="") { id=i; name=n; }

    bool hasConflict(TimeInterval t) {
        for(int i=0;i<schedule.size();i++)
            if(schedule[i].overlaps(t)) return true;
        return false;
    }

    void addInterval(TimeInterval t) {
        if(hasConflict(t)) cout << "Conflict " << name << "\n";
        else schedule.push_back(t);
    }

    void printSchedule() {
        cout << "Res " << id << " " << name << "\n";
        for(int i=0;i<schedule.size();i++)
            cout << schedule[i].start.hour << ":" << schedule[i].start.minute
                 << "-" << schedule[i].end.hour << ":" << schedule[i].end.minute << "\n";
    }
};

class ResourceManager {
public:
    vector<Resource> resources;
    static int total;

    void addResource(Resource r) { resources.push_back(r); total++; }

    Resource* findResource(int id) {
        for(int i=0;i<resources.size();i++)
            if(resources[i].id==id) return &resources[i];
        return NULL;
    }

    void printAll() {
        cout << "Total: " << total << "\n";
        for(int i=0;i<resources.size();i++)
            resources[i].printSchedule();
    }
};

int ResourceManager::total = 0;

int main() {
    ResourceManager rm;

    Resource r1(1,"A");
    Resource r2(2,"B");

    rm.addResource(r1);
    rm.addResource(r2);

    Resource* p = rm.findResource(1);
    if(p != NULL) {
        p->addInterval(TimeInterval(Time(9,0), Time(10,0)));
        p->addInterval(TimeInterval(Time(7,30), Time(8,0)));
        p->addInterval(TimeInterval(Time(6,30), Time(9,30))); 
    }

    rm.printAll();

    return 0;
}