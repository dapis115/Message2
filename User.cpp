#include "User.h"
#include <iostream>

User::User(const std::string& login, const std::string& password, const std::string& name)
    : login(login), password(password), name(name), isOnline(false) {
}

bool User::checkPassword(const std::string& password) const {
    return this->password == password;
}

void User::setOnline(bool status) {
    isOnline = status;
}

std::string User::getLogin() const { return login; }
std::string User::getName() const { return name; }
std::string User::getPassword() const { return password; }
bool User::isUserOnline() const { return isOnline; }