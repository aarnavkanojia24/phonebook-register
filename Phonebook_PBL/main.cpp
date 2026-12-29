
#include <iostream>
#include <fstream>
#include <string>
#include <vector>
using namespace std;

struct Contact {
    string name;
    string phone;
    string email;
};

// Save all contacts to a file
void saveContacts(const vector<Contact>& contacts) {
    ofstream file("contacts.txt");

    for (const Contact& c : contacts) {
        file << c.name << '\n';
        file << c.phone << '\n';
        file << c.email << '\n';
    }

    file.close();
}

// Load saved contacts when the program starts
void loadContacts(vector<Contact>& contacts) {
    ifstream file("contacts.txt");
    Contact c;

    while (getline(file, c.name)) {
        if (!getline(file, c.phone)) break;
        if (!getline(file, c.email)) break;
        contacts.push_back(c);
    }

    file.close();
}

void merge(vector<Contact>& contacts, int left, int mid, int right) {
    vector<Contact> temp;
    int i = left, j = mid + 1;

    while (i <= mid && j <= right) {
        if (contacts[i].name <= contacts[j].name)
            temp.push_back(contacts[i++]);
        else
            temp.push_back(contacts[j++]);
    }

    while (i <= mid) temp.push_back(contacts[i++]);
    while (j <= right) temp.push_back(contacts[j++]);

    for (int k = 0; k < (int)temp.size(); k++)
        contacts[left + k] = temp[k];
}

void mergeSort(vector<Contact>& contacts, int left, int right) {
    if (left >= right) return;

    int mid = left + (right - left) / 2;
    mergeSort(contacts, left, mid);
    mergeSort(contacts, mid + 1, right);
    merge(contacts, left, mid, right);
}

int linearSearch(const vector<Contact>& contacts, string target) {
    for (int i = 0; i < (int)contacts.size(); i++) {
        if (contacts[i].name == target)
            return i;
    }
    return -1;
}

int binarySearch(const vector<Contact>& contacts, string target) {
    int low = 0, high = (int)contacts.size() - 1;

    while (low <= high) {
        int mid = low + (high - low) / 2;

        if (contacts[mid].name == target)
            return mid;
        else if (contacts[mid].name < target)
            low = mid + 1;
        else
            high = mid - 1;
    }
    return -1;
}

void displayContact(const Contact& c) {
    cout << "\nName: " << c.name << '\n';
    cout << "Phone: " << c.phone << '\n';
    cout << "Email: " << c.email << '\n';
}

int main() {
    vector<Contact> contacts;
    int choice;

    loadContacts(contacts);
    cout << "Saved contacts loaded: " << contacts.size() << '\n';

    do {
        cout << "\n===== PHONEBOOK MANAGEMENT SYSTEM =====\n";
        cout << "1. Add Contact\n";
        cout << "2. Display All Contacts\n";
        cout << "3. Search Contact (Linear Search)\n";
        cout << "4. Sort Contacts (Merge Sort)\n";
        cout << "5. Search Contact (Binary Search)\n";
        cout << "6. Update Contact\n";
        cout << "7. Delete Contact\n";
        cout << "8. Exit\n";
        cout << "Enter your choice: ";

        if (!(cin >> choice)) {
            cout << "Invalid input. Please enter a number.\n";
            return 0;
        }

        cin.ignore(10000, '\n');

        if (choice == 1) {
            Contact c;

            cout << "Enter name: ";
            getline(cin, c.name);
            cout << "Enter phone number: ";
            getline(cin, c.phone);
            cout << "Enter email: ";
            getline(cin, c.email);

            contacts.push_back(c);
            saveContacts(contacts);
            cout << "Contact added and saved successfully!\n";
        }
        else if (choice == 2) {
            if (contacts.empty()) {
                cout << "Phonebook is empty.\n";
            } else {
                for (int i = 0; i < (int)contacts.size(); i++) {
                    cout << "\nContact " << i + 1;
                    displayContact(contacts[i]);
                }
            }
        }
        else if (choice == 3 || choice == 5) {
            string target;
            cout << "Enter name to search: ";
            getline(cin, target);

            int index;

            if (choice == 3) {
                index = linearSearch(contacts, target);
            } else {
                mergeSort(contacts, 0, (int)contacts.size() - 1);
                index = binarySearch(contacts, target);
            }

            if (index != -1) {
                cout << "Contact found!\n";
                displayContact(contacts[index]);
            } else {
                cout << "Contact not found.\n";
            }
        }
        else if (choice == 4) {
            if (contacts.empty()) {
                cout << "No contacts to sort.\n";
            } else {
                mergeSort(contacts, 0, (int)contacts.size() - 1);
                cout << "Contacts sorted alphabetically!\n";
                saveContacts(contacts);
            }
        }
        else if (choice == 6) {
            string target;
            cout << "Enter the name of the contact to update: ";
            getline(cin, target);

            int index = linearSearch(contacts, target);

            if (index == -1) {
                cout << "Contact not found.\n";
            } else {
                cout << "Enter new phone number: ";
                getline(cin, contacts[index].phone);
                cout << "Enter new email: ";
                getline(cin, contacts[index].email);

                saveContacts(contacts);
                cout << "Contact updated and saved successfully!\n";
            }
        }
        else if (choice == 7) {
            string target;
            cout << "Enter the name of the contact to delete: ";
            getline(cin, target);

            int index = linearSearch(contacts, target);

            if (index == -1) {
                cout << "Contact not found.\n";
            } else {
                contacts.erase(contacts.begin() + index);
                saveContacts(contacts);
                cout << "Contact deleted and changes saved!\n";
            }
        }
        else if (choice == 8) {
            saveContacts(contacts);
            cout << "Contacts saved. Goodbye!\n";
        }
        else {
            cout << "Invalid choice. Try again.\n";
        }

    } while (choice != 8);

    return 0;
}
