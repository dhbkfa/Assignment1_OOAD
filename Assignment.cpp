#include <iostream>
#include <vector>
#include <string>

using namespace std;

class Contact {
private:
    string emailAddress;
    string faxNumber;
    string name;
    string primaryContactMethod;

public:
    Contact(string email, string fax, string n, string method) {
        emailAddress = email;
        faxNumber = fax;
        name = n;
        primaryContactMethod = method;
    }

    string getName() { return name; }
    string getEmailAddress() { return emailAddress; }
    string getFaxNumber() { return faxNumber; }
    string getPrimaryContactMethod() { return primaryContactMethod; }

    void display() {
        cout << "Name: " << name << endl;
        cout << "Email: " << emailAddress << endl;
        cout << "Fax: " << faxNumber << endl;
        cout << "Primary Method: " << primaryContactMethod << endl;
    }
};

class ContactGroup {
private:
    string name;
    ContactGroup* parent;
    vector<Contact*> contacts;
    vector<ContactGroup*> subGroups;

public:
    ContactGroup(string n) {
        name = n;
        parent = NULL;
    }

    void insertContact(Contact* c) {
        contacts.push_back(c);
    }

    void addSubGroup(ContactGroup* g) {
        g->parent = this;
        subGroups.push_back(g);
    }

    void display() {
        cout << endl << "Group: " << name << endl;

        cout << "Contacts:" << endl;
        for (int i = 0; i < contacts.size(); i++) {
            contacts[i]->display();
        }

        cout << "SubGroups:" << endl;
        for (int i = 0; i < subGroups.size(); i++) {
            subGroups[i]->display();
        }
    }

    ~ContactGroup() {
        for (int i = 0; i < subGroups.size(); i++) {
            delete subGroups[i];
        }
    }
};

class AddressBook {
private:
    string name;
    vector<Contact*> contacts;
    vector<ContactGroup*> groups;

public:
    AddressBook(string n) {
        name = n;
    }

    void insertContact(Contact* c) {
        contacts.push_back(c);
    }

    void insertContactGroup(ContactGroup* g) {
        groups.push_back(g);
    }

    void display() {
        cout << endl << "AddressBook: " << name << endl;

        cout << "Contacts:" << endl;
        for (int i = 0; i < contacts.size(); i++) {
            contacts[i]->display();
        }

        cout << "Groups:" << endl;
        for (int i = 0; i < groups.size(); i++) {
            groups[i]->display();
        }
    }

    ~AddressBook() {
        for (int i = 0; i < contacts.size(); i++) {
            delete contacts[i];
        }

        for (int i = 0; i < groups.size(); i++) {
            delete groups[i];
        }
    }
};

class Account {
private:
    string emailAddress;
    string name;
    vector<AddressBook*> addressBooks;

public:
    Account(string email, string n) {
        emailAddress = email;
        name = n;
    }

    void addAddressBook(AddressBook* ab) {
        addressBooks.push_back(ab);
    }

    void display() {
        cout << "Account: " << name << endl;
        cout << "Email: " << emailAddress << endl;

        for (int i = 0; i < addressBooks.size(); i++) {
            addressBooks[i]->display();
        }
    }

    ~Account() {
        for (int i = 0; i < addressBooks.size(); i++) {
            delete addressBooks[i];
        }
    }
};

int main() {
    Account acc("user@gmail.com", "Nguyen Van A");

    AddressBook* book = new AddressBook("MyAddressBook");

    Contact* c1 = new Contact("nam@gmail.com", "111", "Nam", "Email");
    Contact* c2 = new Contact("minh@gmail.com", "222", "Minh", "Phone");
    Contact* c3 = new Contact("hoa@gmail.com", "333", "Hoa", "Email");

    book->insertContact(c1);
    book->insertContact(c2);
    book->insertContact(c3);

    ContactGroup* g1 = new ContactGroup("Friends");
    g1->insertContact(c1);
    g1->insertContact(c2);

    ContactGroup* g2 = new ContactGroup("BestFriends");
    g2->insertContact(c3);

    g1->addSubGroup(g2);

    book->insertContactGroup(g1);

    acc.addAddressBook(book);

    acc.display();

    return 0;
}
