#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <algorithm>
#include <cctype>
#include <limits>
using namespace std;

struct Contact { string name; string phone; string email; };

vector<Contact> contacts;

string toLower(string s){ for(char &c:s) c=tolower(c); return s; }
bool isDigits(string s){ for(char c:s) if(!isdigit(c)) return false; return true; }

void saveContacts(){
    ofstream f("contacts.txt");
    for(auto &c: contacts) f << c.name << "|" << c.phone << "|" << c.email << "\n";
}
void loadContacts(){
    contacts.clear(); ifstream f("contacts.txt"); if(!f) return;
    string line; while(getline(f,line)){
        if(line.empty()) continue;
        size_t p1=line.find('|'), p2=line.rfind('|');
        if(p1==string::npos||p2==string::npos||p1==p2) continue;
        contacts.push_back({line.substr(0,p1), line.substr(p1+1,p2-p1-1), line.substr(p2+1)});
    }
}
void addContact(){
    Contact c; string name;
    cout << "Enter Name: ";
    cin.ignore(numeric_limits<streamsize>::max(),'\n');
    getline(cin, name);
    if(name.empty()){ cout << "Name cannot be empty! Contact not added.\n"; return; }
    c.name=name;
    cout << "Enter Phone (10 digits): "; cin >> c.phone;
    if(c.phone.length()!=10 || !isDigits(c.phone)){ cout << "Invalid! Phone must be exactly 10 digits.\n"; return; }
    cout << "Enter Email (or - for none): "; cin >> c.email;
    contacts.push_back(c); saveContacts();
    cout << "Contact Added Successfully! Total: " << contacts.size() << "\n";
}
void showContacts(){
    if(contacts.empty()){ cout << "No contacts yet.\n"; return; }
    vector<Contact> sorted=contacts;
    sort(sorted.begin(), sorted.end(), [](Contact a, Contact b){ return toLower(a.name)<toLower(b.name); });
    cout << "\n--- All Contacts (Sorted by Name) ---\n";
    cout << "Name\t\tPhone\t\tEmail\n";
    for(auto &c: sorted) cout << c.name << "\t\t" << c.phone << "\t\t" << c.email << "\n";
}
void searchContact(){
    string q; cout << "Search by Name or Phone (partial allowed): ";
    cin.ignore(numeric_limits<streamsize>::max(),'\n'); getline(cin,q);
    string lq=toLower(q); bool found=false;
    for(auto &c: contacts){
        if(toLower(c.name).find(lq)!=string::npos || c.phone.find(q)!=string::npos){
            cout << "Found: " << c.name << " | " << c.phone << " | " << c.email << "\n"; found=true;
        }
    }
    if(!found) cout << "No contact found for '" << q << "'\n";
}
void deleteContact(){
    string q; cout << "Enter Name or Phone to Delete: ";
    cin.ignore(numeric_limits<streamsize>::max(),'\n'); getline(cin,q);
    string lq=toLower(q);
    for(int i=0;i<(int)contacts.size();i++){
        if(toLower(contacts[i].name)==lq || contacts[i].phone==q){
            cout << "Found: " << contacts[i].name << " | " << contacts[i].phone << "\n";
            cout << "Are you sure to delete? (y/n): ";
            char conf; cin >> conf;
            if(conf=='y'||conf=='Y'){ contacts.erase(contacts.begin()+i); saveContacts(); cout << "Deleted Successfully! Only that contact removed.\n"; }
            else cout << "Cancelled.\n";
            return;
        }
    }
    cout << "Contact not found!\n";
}
int main(){
    loadContacts();
    int ch;
    while(true){
        cout << "\n=== CONTACT MANAGEMENT ===\n1. Add Contact\n2. View All Contacts\n3. Search Contact\n4. Delete Contact\n5. Exit\nEnter Choice: ";
        if(!(cin>>ch)){ cin.clear(); cin.ignore(numeric_limits<streamsize>::max(),'\n'); cout<<"Invalid input!\n"; continue; }
        if(ch==1) addContact();
        else if(ch==2) showContacts();
        else if(ch==3) searchContact();
        else if(ch==4) deleteContact();
        else if(ch==5){ cout<<"Saved. Bye!\n"; break; }
        else cout<<"Invalid choice!\n";
    }
    return 0;
}
