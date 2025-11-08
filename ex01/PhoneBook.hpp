#ifndef PHONEBOOK_HPP
# define PHONEBOOK_HPP

# include "Contact.hpp"

class PhoneBook {
private:
    Contact _contacts[8];
    int     _contactCount;
    int     _oldestIndex;

    std::string _truncate(std::string str) const;
    void        _displayHeader() const;
    void        _displayContactSummary(int index) const;
    void        _displayContactDetails(int index) const;
    std::string _prompt(std::string promptText) const;

public:
    PhoneBook();
    ~PhoneBook();

    void addContact();
    void searchContact() const;
};

#endif