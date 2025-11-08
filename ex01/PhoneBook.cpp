#include <iostream>
#include <iomanip>
#include "PhoneBook.hpp"

PhoneBook::PhoneBook() : _contactCount(0), _oldestIndex(0) {}
PhoneBook::~PhoneBook() {}

std::string PhoneBook::_prompt(std::string promptText) const {
    std::string input;
    while (true) {
        std::cout << promptText;
        std::getline(std::cin, input);
        if (std::cin.eof())
            return "";
        if (!input.empty())
            return input;
        std::cout << "Field cannot be empty. Please try again." << std::endl;
    }
}

void PhoneBook::addContact() {
    std::string input;

    std::cout << "Adding new contact at index " << this->_oldestIndex << std::endl;
    
    input = this->_prompt("Enter first name: ");
    if (input.empty()) return;
    this->_contacts[this->_oldestIndex].setFirstName(input);

    input = this->_prompt("Enter last name: ");
    if (input.empty()) return;
    this->_contacts[this->_oldestIndex].setLastName(input);

    input = this->_prompt("Enter nickname: ");
    if (input.empty()) return;
    this->_contacts[this->_oldestIndex].setNickname(input);

    input = this->_prompt("Enter phone number: ");
    if (input.empty()) return;
    this->_contacts[this->_oldestIndex].setPhoneNumber(input);

    input = this->_prompt("Enter darkest secret: ");
    if (input.empty()) return;
    this->_contacts[this->_oldestIndex].setDarkestSecret(input);

    this->_oldestIndex = (this->_oldestIndex + 1) % 8;
    if (this->_contactCount < 8) {
        this->_contactCount++;
    }
    std::cout << "Contact added successfully!" << std::endl;
}

std::string PhoneBook::_truncate(std::string str) const {
    if (str.length() > 10) {
        return str.substr(0, 9) + ".";
    }
    return str;
}

void PhoneBook::_displayHeader() const {
    std::cout << std::setw(10) << "Index" << "|"
              << std::setw(10) << "First Name" << "|"
              << std::setw(10) << "Last Name" << "|"
              << std::setw(10) << "Nickname" << std::endl;
}

void PhoneBook::_displayContactSummary(int index) const {
    std::cout << std::setw(10) << index << "|"
              << std::setw(10) << _truncate(this->_contacts[index].getFirstName()) << "|"
              << std::setw(10) << _truncate(this->_contacts[index].getLastName()) << "|"
              << std::setw(10) << _truncate(this->_contacts[index].getNickname()) << std::endl;
}

void PhoneBook::_displayContactDetails(int index) const {
    std::cout << "--- Contact Details ---" << std::endl;
    std::cout << "First Name:     " << this->_contacts[index].getFirstName() << std::endl;
    std::cout << "Last Name:      " << this->_contacts[index].getLastName() << std::endl;
    std::cout << "Nickname:       " << this->_contacts[index].getNickname() << std::endl;
    std::cout << "Phone Number:   " << this->_contacts[index].getPhoneNumber() << std::endl;
    std::cout << "Darkest Secret: " << this->_contacts[index].getDarkestSecret() << std::endl;
    std::cout << "-----------------------" << std::endl;
}

void PhoneBook::searchContact() const {
    if (this->_contactCount == 0) {
        std::cout << "Phonebook is empty." << std::endl;
        return;
    }

    this->_displayHeader();
    for (int i = 0; i < this->_contactCount; ++i) {
        this->_displayContactSummary(i);
    }
    
    std::string input;
    int index = -1;
    while (true) {
        std::cout << "Enter index of contact to display: ";
        std::getline(std::cin, input);
        if (std::cin.eof())
            return;
        if (input.length() == 1 && std::isdigit(input[0])) {
            index = input[0] - '0';
            if (index >= 0 && index < this->_contactCount) {
                this->_displayContactDetails(index);
                break;
            }
        }
        std::cout << "Invalid index. Please try again." << std::endl;
    }
}