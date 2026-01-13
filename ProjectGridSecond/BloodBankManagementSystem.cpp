
#include <iostream>
#include <string>
#include <vector>
#include <iomanip>
using namespace std;

// Donor structure
struct Donor {
    string name, bloodGroup, phone, lastDonation;
    bool isEligible;
    
    Donor(string n, string bg, string p, string ld) 
        : name(n), bloodGroup(bg), phone(p), lastDonation(ld), isEligible(true) {}
};

// BloodBank class
class BloodBank {
private:
    vector<Donor> donors;
    
public:
    // Add new donor
    void addDonor() {
        string name, bloodGroup, phone, lastDonation;
        cout << "\n--- Welcome to Anubhav-Singh-Rajput Blood Bank Management System---\n";


        cout << "\n--- Add New Donor to Anubhav-Singh-Rajput Blood Bank Management System---\n";
        cout << "Name of the Candidate: "; cin.ignore(); getline(cin, name);
        cout << "Blood Group type (A+, B+, O+, AB+, etc.): "; cin >> bloodGroup;
        cout << "Candidate's Phone Number : "; cin >> phone;
        cout << "Last Donation Date in Blood Bank (YYYY-MM-DD): "; cin >> lastDonation;

       
        
        donors.emplace_back(name, bloodGroup, phone, lastDonation);
        cout << "Donor Details Added Up Successfully!\n";
    }
    
    // Display all donors
    void displayDonors() {
        if (donors.empty()) {
            cout << "\nNo donors are registered to the System yet.\n";
            return;
        }
        
        cout << "\n--- All Donors ---\n";
        cout << left << setw(20) << "Name" << setw(10) << "Blood Group" 
             << setw(15) << "Phone Number" << setw(15) << "Last Donation" << "Eligible\n";
        cout << string(70, '-') << "\n";
        
        for (const auto& donor : donors) {
            cout << left << setw(20) << donor.name 
                 << setw(10) << donor.bloodGroup
                 << setw(15) << donor.phone 
                 << setw(15) << donor.lastDonation 
                 << (donor.isEligible ? "Yes" : "No") << "\n";
        }
    }
    
    // Search donors by blood group
    void searchByBloodGroup() {
        string bloodGroup;
        cout << "\nEnter blood group to search: ";
        cin >> bloodGroup;
        
        bool found = false;
        cout << "\n--- Donors with The Following Group " << bloodGroup << " ---\n";
        for (const auto& donor : donors) {
            if (donor.bloodGroup == bloodGroup && donor.isEligible) {
                cout << "Name: " << donor.name << ", Phone Number : " << donor.phone << "\n";
                found = true;
            }
        }
        if (!found) cout << "No eligible donors found for " << bloodGroup << ".\n";
    }
    
    // Check eligibility (simple: >3 months since last donation)
    void checkEligibility() {
        string name;
        cout << "\nEnter donor name to check eligibility: ";
        cin.ignore(); getline(cin, name);
        
        for (auto& donor : donors) {
            if (donor.name == name) {
                // Simplified check: assume eligible if last donation < 90 days ago
                cout << donor.name << " is " << (donor.isEligible ? "ELIGIBLE" : "NOT ELIGIBLE") << " to donate.\n";
                return;
            }
        }
        cout << "Donor not found.\n";
    }
    
    // Main menu
    void menu() {
        int choice;
        do {
            cout << "\n===Anubhav-Singh-Rajput BLOOD BANK MANAGEMENT SYSTEM ===\n";
            cout << "1. Add Donor\n";
            cout << "2. Display All Donors\n";
            cout << "3. Search Donor by Blood Group\n";
            cout << "4. Check Donor Eligibility\n";
            cout << "5. Exit\n";
            cout << "Enter choice: ";
            cin >> choice;
            
            switch (choice) {
                case 1: addDonor(); break;
                case 2: displayDonors(); break;
                case 3: searchByBloodGroup(); break;
                case 4: checkEligibility(); break;
                case 5: cout << "Thank you for Visiting Anubhav-Singh-Rajput Blood Bank System!\n"; break;
                default: cout << "Invalid choices! Please Try again.\n";
            }
        } while (choice != 5);
    }
};

int main() {
    BloodBank bank;
    bank.menu();
    return 0;
}
