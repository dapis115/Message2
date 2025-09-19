#ifndef USER_H
#define USER_H

#include <string>
#include <vector>

class User {
private:
    std::string login;
    std::string password;
    std::string name;
    bool isOnline;

public:
    User(const std::string& login, const std::string& password, const std::string& name);

    bool checkPassword(const std::string& password) const;
    void setOnline(bool status);

    std::string getLogin() const;
    std::string getName() const;
    std::string getPassword() const;
    bool isUserOnline() const;
};

#endif