#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <sstream>
#include <ctime>
#include <cctype>  

using namespace std;

const string PASSWORD = "admin123";

struct Donor {
    string name;
    string foodItem;
    string quantity;
};

struct Receiver {
    string name;
};

struct Shelter {
    string name;
    string location;
    string contactInfo;
};

string getCurrentDate() {
    time_t t = time(0);
    struct tm * now = localtime(&t);
    stringstream dateStream;
    dateStream << now->tm_mday << "/" << (now->tm_mon + 1) << "/" << (now->tm_year + 1900);
    return dateStream.str();
}

bool login() {
    string input;
    cout << "Enter password to access system: ";
    cin >> input;
    return (input == PASSWORD);
}

void saveDonors(const vector<Donor>& donors) {
    ofstream outFile("donors.txt", ios::trunc);
    for (size_t i = 0; i < donors.size(); ++i) {
        outFile << donors[i].name << "," << donors[i].foodItem << "," << donors[i].quantity << "," 
                << getCurrentDate() << "\n";
    }
}

vector<Donor> loadDonors() {
    vector<Donor> donors;
    ifstream inFile("donors.txt");
    string line;

    while (getline(inFile, line)) {
        Donor donor;
        size_t pos1 = line.find(",");
        size_t pos2 = line.find(",", pos1 + 1);
        size_t pos3 = line.find(",", pos2 + 1);

        if (pos1 == string::npos || pos2 == string::npos || pos3 == string::npos)
            continue;

        donor.name = line.substr(0, pos1);
        donor.foodItem = line.substr(pos1 + 1, pos2 - pos1 - 1);
        donor.quantity = line.substr(pos2 + 1, pos3 - pos2 - 1);

        donors.push_back(donor);
    }
    return donors;
}

void registerDonor() {
    Donor donor;

    cin.ignore();
    cout << "Enter donor name: ";
    getline(cin, donor.name);

    cout << "Enter food item: ";
    getline(cin, donor.foodItem);

    cout << "Enter quantity (e.g., 10kg): ";
    getline(cin, donor.quantity);

    vector<Donor> donors = loadDonors();
    donors.push_back(donor);
    saveDonors(donors);

    cout << "Donor registration successful!\n";
}

void showDonations() {
    vector<Donor> donors = loadDonors();

    cout << "\n--- Donated Food Items ---\n";
    for (size_t i = 0; i < donors.size(); ++i) {
        if (!donors[i].quantity.empty() && donors[i].quantity != "0") {
            cout << "Donor: " << donors[i].name
                 << " | Food: " << donors[i].foodItem
                 << " | Quantity: " << donors[i].quantity << endl;
        }
    }
}

void registerReceiver() {
    Receiver receiver;

    cin.ignore();
    cout << "Enter receiver name: ";
    getline(cin, receiver.name);

    vector<Donor> donors = loadDonors();
    bool matched = false;

    cout << "\n--- Available Donations ---\n";
    for (size_t i = 0; i < donors.size(); ++i) {
        if (donors[i].quantity != "0") {
            cout << "Donor: " << donors[i].name
                 << " | Food: " << donors[i].foodItem
                 << " | Quantity: " << donors[i].quantity << endl;
        }
    }

    cout << "\nEnter food item: ";
    string chosenFood;
    getline(cin, chosenFood);

    for (size_t i = 0; i < donors.size(); ++i) {
        if (donors[i].foodItem == chosenFood && donors[i].quantity != "0") {
            cout << "Matched Donor: " << donors[i].name << endl;
            donors[i].quantity = "0";
            matched = true;
            break;
        }
    }

    if (matched)
        saveDonors(donors);
    else
        cout << "No matching donations available.\n";
}

void addShelter() {
    Shelter shelter;

    cin.ignore();
    cout << "Enter shelter name: ";
    getline(cin, shelter.name);

    cout << "Enter location: ";
    getline(cin, shelter.location);

    cout << "Enter contact info: ";
    getline(cin, shelter.contactInfo);

    ofstream outFile("shelters.txt", ios::app);
    outFile << shelter.name << "," << shelter.location << "," << shelter.contactInfo << "\n";

    cout << "Shelter added successfully!\n";
}

void viewShelters() {
    ifstream inFile("shelters.txt");
    string line;

    cout << "\n--- Shelters ---\n";
    while (getline(inFile, line)) {
        cout << line << endl;
    }
}

void clearAllData() {
    ofstream("donors.txt", ios::trunc);
    ofstream("shelters.txt", ios::trunc);
    cout << "All data cleared!\n";
}

void deleteShelterByName() {
    string name;
    cout << "Enter shelter name: ";
    cin >> name;

    ifstream inFile("shelters.txt");
    ofstream tempFile("temp.txt");
    string line;

    while (getline(inFile, line)) {
        if (line.find(name) == string::npos)
            tempFile << line << endl;
    }

    inFile.close();
    tempFile.close();

    remove("shelters.txt");
    rename("temp.txt", "shelters.txt");

    cout << "Shelter deleted.\n";
}

void showMenu() {
    cout << "\n--- Food Redistribution System ---\n";
    cout << "1. Register Donor\n";
    cout << "2. Show Donations\n";
    cout << "3. Register Receiver\n";
    cout << "4. Add Shelter\n";
    cout << "5. View Shelters\n";
    cout << "6. Clear Data\n";
    cout << "7. Delete Shelter\n";
    cout << "8. Exit\n";
}

int main() {
    if (!login()) {
        cout << "Wrong password!\n";
        return 0;
    }

    int choice;
    while (true) {
        showMenu();
        cout << "Enter choice: ";
        cin >> choice;

        switch (choice) {
            case 1: registerDonor(); break;
            case 2: showDonations(); break;
            case 3: registerReceiver(); break;
            case 4: addShelter(); break;
            case 5: viewShelters(); break;
            case 6: clearAllData(); break;
            case 7: deleteShelterByName(); break;
            case 8: return 0;
            default: cout << "Invalid choice\n";
        }
    }
}
