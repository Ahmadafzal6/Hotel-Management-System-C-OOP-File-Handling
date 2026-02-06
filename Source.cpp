#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <limits>

using namespace std;


template <typename T>
void swapValues(T& a, T& b) {
    T temp = a;
    a = b;
    b = temp;
}


string toLower(const string& str) {
    string lowerStr = str;
    for (char& ch : lowerStr) ch = tolower(ch);
    return lowerStr;
}


class Admin {
private:
    string username;
    string password;

public:
    Admin() : username("Hotel"), password("1234") {}
    ~Admin() {}

    bool login() {
        string passInput;
        cout << "\n--- Admin Login ---\n";
        cout << "Username: " << username << endl;
        cout << "Enter password: ";
        cin >> passInput;
        return (passInput == password);
    }
};


class Person {
protected:
    string name;
    int age;
    string gender;
    string contact;

public:
    Person() {}
    virtual ~Person() {}

    virtual void getDetails() {
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Enter name: ";
        getline(cin, name);
        cout << "Enter age: ";
        while (!(cin >> age) || age <= 0) {
            cout << "Invalid age. Enter again: ";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Enter gender: ";
        getline(cin, gender);
        cout << "Enter contact: ";
        getline(cin, contact);
    }

    virtual void showDetails() {
        cout << "Name: " << name << " | Age: " << age
            << " | Gender: " << gender << " | Contact: " << contact << endl;
    }

    string getName() const { return name; }
};


class Room {
public:
    int roomNumber;
    string roomType;
    bool isAvailable;
    double pricePerNight;

    Room(int num = 0, string type = "Standard", double price = 1000.0)
        : roomNumber(num), roomType(type), pricePerNight(price), isAvailable(true) {
    }

    void displayRoomInfo() {
        cout << "Room " << roomNumber << " (" << roomType << ") - "
            << (isAvailable ? "Available" : "Occupied")
            << " | Rs. " << pricePerNight << "/night\n";
    }


    void operator!() { isAvailable = !isAvailable; }
    double operator-(double discountPercent) {
        return pricePerNight * (1 - discountPercent / 100);
    }
};

bool isValidDate(const string& date) {
    int d, m, y;
    if (sscanf_s(date.c_str(), "%d/%d/%d", &d, &m, &y) != 3) return false;

    if (y < 1900 || y > 2100 || m < 1 || m > 12) return false;

    int daysInMonth[] = { 31,28,31,30,31,30,31,31,30,31,30,31 };
    bool leap = (y % 4 == 0 && y % 100 != 0) || (y % 400 == 0);
    if (leap) daysInMonth[1] = 29;

    return (d >= 1 && d <= daysInMonth[m - 1]);
}


class Customer : public Person {
public:
    int roomNumber;
    string checkInDate, checkOutDate;
    int stayDuration;
    double billAmount;

    Customer() : roomNumber(0), stayDuration(0), billAmount(0.0) {}
    ~Customer() {}

    void bookRoom(int rNum, string inDate, string outDate, double price) {
        roomNumber = rNum;
        checkInDate = inDate;
        checkOutDate = outDate;
        cout << "Enter number of nights staying: ";
        while (!(cin >> stayDuration) || stayDuration <= 0) {
            cout << "Invalid number. Enter again: ";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }
        double priceWithDiscount = (stayDuration > 5) ? (price * 0.9) : price;
        billAmount = priceWithDiscount * stayDuration;
        getDetails();
    }

    void viewBooking() {
        showDetails();
        cout << "Room: " << roomNumber
            << " | Check-In: " << checkInDate
            << " | Check-Out: " << checkOutDate
            << " | Nights: " << stayDuration
            << " | Bill: Rs. " << billAmount << endl;
    }

    void saveToFile() {
        ofstream fout("bookings.txt", ios::app);
        if (!fout) {
            cout << "Error saving booking.\n";
            return;
        }
        fout << name << " " << age << " " << gender << " " << contact << " "
            << roomNumber << " " << checkInDate << " " << checkOutDate << " "
            << stayDuration << " " << billAmount << endl;
        fout.close();
    }

    static void loadFromFile() {
        ifstream fin("bookings.txt");
        if (!fin) {
            cout << "No saved bookings found.\n";
            return;
        }

        string name, gender, contact, inDate, outDate;
        int age, roomNum, nights;
        double bill;

        cout << "\n--- Saved Bookings ---\n";
        while (fin >> name >> age >> gender >> contact >> roomNum >> inDate >> outDate >> nights >> bill) {
            cout << "Name: " << name << " | Age: " << age
                << " | Gender: " << gender << " | Contact: " << contact << endl;
            cout << "Room: " << roomNum << " | Check-In: " << inDate
                << " | Check-Out: " << outDate << " | Nights: " << nights
                << " | Bill: Rs. " << bill << endl;
            cout << "--------------------------\n";
        }
        fin.close();
    }
};

class Hotel {
private:
    vector<Room> rooms;
    vector<Customer> customers;

public:
    Hotel() {
        for (int i = 1; i <= 3; ++i) rooms.emplace_back(i, "Standard", 1200.0);
        for (int i = 4; i <= 5; ++i) rooms.emplace_back(i, "Deluxe", 1800.0);
    }

    void showAvailableRooms() {
        for (Room& r : rooms) {
            if (r.isAvailable) r.displayRoomInfo();
        }
    }

    void bookRoom() {
        int roomNum;
        string inDate, outDate;
        showAvailableRooms();

        cout << "Enter room number to book: ";
        while (!(cin >> roomNum)) {
            cout << "Invalid input. Enter room number again: ";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }
        cin.ignore();

        do {
            cout << "Enter check-in date (DD/MM/YYYY): ";
            getline(cin, inDate);
        } while (!isValidDate(inDate));

        do {
            cout << "Enter check-out date (DD/MM/YYYY): ";
            getline(cin, outDate);
        } while (!isValidDate(outDate));

        for (Room& r : rooms) {
            if (r.roomNumber == roomNum && r.isAvailable) {
                Customer c;
                c.bookRoom(roomNum, inDate, outDate, r.pricePerNight);
                customers.push_back(c);
                c.saveToFile();
                !r;
                cout << "Room booked successfully!\n";
                return;
            }
        }
        cout << "Room not available or invalid room number.\n";
    }

    void viewAllBookings() {
        for (Customer& c : customers) c.viewBooking();
        Customer::loadFromFile();
    }

    void searchBooking() {
        cin.ignore();
        string searchName;
        cout << "Enter customer name to search: ";
        getline(cin, searchName);
        bool found = false;
        for (Customer& c : customers) {
            if (toLower(c.getName()) == toLower(searchName)) {
                c.viewBooking();
                found = true;
            }
        }
        if (!found) cout << "No booking found for this name.\n";
    }

    void checkoutCustomer() {
        int roomNum;
        cout << "Enter room number for checkout: ";
        while (!(cin >> roomNum)) {
            cout << "Invalid input. Enter again: ";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }

        for (auto it = customers.begin(); it != customers.end(); ++it) {
            if (it->roomNumber == roomNum) {
                customers.erase(it);
                for (Room& r : rooms) {
                    if (r.roomNumber == roomNum) !r;
                }
                cout << "Checked out successfully.\n";
                return;
            }
        }
        cout << "Room not found in current bookings.\n";
    }

    void showSummary() {
        double total = 0;
        for (Customer& c : customers) total += c.billAmount;
        cout << "\n--- Hotel Summary ---\n";
        cout << "Total Bookings: " << customers.size() << endl;
        cout << "Total Revenue: Rs. " << total << endl;
    }
};


int main() {
    Admin admin;
    if (!admin.login()) {
        cout << "Invalid credentials. Access denied.\n";
        return 0;
    }

    Hotel hotel;
    int choice;

    do {
        cout << "\n--- Hotel Management Menu ---\n";
        cout << "1. Book Room\n2. View Available Rooms\n3. View All Bookings\n";
        cout << "4. Search Booking\n5. Check-Out\n6. Show Summary\n7. Exit\n";
        cout << "Enter your choice: ";

        while (!(cin >> choice)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid input. Please enter a number: ";
        }

        switch (choice) {
        case 1: hotel.bookRoom(); break;
        case 2: hotel.showAvailableRooms(); break;
        case 3: hotel.viewAllBookings(); break;
        case 4: hotel.searchBooking(); break;
        case 5: hotel.checkoutCustomer(); break;
        case 6: hotel.showSummary(); break;
        case 7: cout << "Exiting...\n"; break;
        default: cout << "Invalid choice. Try again.\n";
        }
    } while (choice != 7);

    return 0;
}
