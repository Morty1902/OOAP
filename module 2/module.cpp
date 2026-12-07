#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <windows.h>

using namespace std;

struct Resident {
    string fullName;
    string birthDate;
    string faculty;
    string group;
    bool isBudget;
    double rent;
};

class Room {
public:
    string number;
    vector<Resident> residents;

    virtual ~Room() {}

    virtual Room* clone() = 0;

    virtual string getType() = 0;
    virtual int getCapacity() = 0;

    void addResident(Resident r) {
        if ((int)residents.size() >= getCapacity()) {
            cout << "Кімната " << number << " заповнена!" << endl;
            return;
        }
        residents.push_back(r);
    }
};

class DoubleRoom : public Room {
public:
    Room* clone() { return new DoubleRoom(*this); }
    string getType() { return "Двомісна"; }
    int getCapacity() { return 2; }
};

class TripleRoom : public Room {
public:
    Room* clone() { return new TripleRoom(*this); }
    string getType() { return "Трьохмісна"; }
    int getCapacity() { return 3; }
};

class RoomRegistry {
private:
    Room* doubleProto;
    Room* tripleProto;
public:
    RoomRegistry() {
        doubleProto = new DoubleRoom();
        tripleProto = new TripleRoom();
    }
    ~RoomRegistry() {
        delete doubleProto;
        delete tripleProto;
    }

    Room* createRoom(string type, string number) {
        Room* room;
        if (type == "double") {
            room = doubleProto->clone();
        } else {
            room = tripleProto->clone();
        }
        room->number = number;
        return room;
    }
};

class Commandant {
private:
    vector<Room*> rooms;
public:
    ~Commandant() {
        for (int i = 0; i < (int)rooms.size(); i++) {
            delete rooms[i];
        }
    }

    void addRoom(Room* room) {
        rooms.push_back(room);
    }

    // Звіт у текстовий файл
    void makeReport(string fileName) {
        ofstream file(fileName);
        for (int i = 0; i < (int)rooms.size(); i++) {
            Room* room = rooms[i];
            file << "Кімната №" << room->number << endl;
            file << "Тип кімнати: " << room->getType() << endl;
            file << "Кількість мешканців: " << room->residents.size() << endl;

            for (int j = 0; j < (int)room->residents.size(); j++) {
                Resident r = room->residents[j];
                file << "  ПІБ: " << r.fullName << endl;
                file << "  Дата народження: " << r.birthDate << endl;
                file << "  Факультет: " << r.faculty << ", група: " << r.group << endl;
                if (r.isBudget) {
                    file << "  Форма навчання: державне замовлення" << endl;
                } else {
                    file << "  Форма навчання: за кошти фізичних осіб" << endl;
                }
                file << "  Квартплата: " << r.rent << " грн" << endl;
                file << endl;
            }
            file << "------------------------------" << endl;
        }
        file.close();
    }
};

int main() {
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);

    RoomRegistry registry;
    Commandant commandant;

    Room* room1 = registry.createRoom("double", "101");

    Resident a;
    a.fullName = "Іваненко Іван Іванович";
    a.birthDate = "01.03.2005";
    a.faculty = "ІТ";
    a.group = "КН-32/1";
    a.isBudget = true;
    a.rent = 300;
    room1->addResident(a);

    Resident b;
    b.fullName = "Петренко Петро Петрович";
    b.birthDate = "12.07.2005";
    b.faculty = "ІТ";
    b.group = "КН-32/1";
    b.isBudget = false;
    b.rent = 500;
    room1->addResident(b);

    Room* room2 = registry.createRoom("triple", "102");

    Resident c;
    c.fullName = "Коваленко Олена Андріївна";
    c.birthDate = "20.11.2004";
    c.faculty = "Економічний";
    c.group = "ЕК-21";
    c.isBudget = true;
    c.rent = 300;
    room2->addResident(c);

    commandant.addRoom(room1);
    commandant.addRoom(room2);
    commandant.makeReport("report.txt");

    cout << "Звіт збережено у report.txt" << endl;
    return 0;
}