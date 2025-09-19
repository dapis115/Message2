#ifndef CHAT_H
#define CHAT_H

#include <vector>
#include <string>
#include <map>
#include "User.h"
#include "chat2.h"

class Chat {
private:
    std::map<std::string, User> users;
    std::vector<Message> messages;
    User* currentUser;

public:
    Chat();

    // User management
    bool registerUser(const std::string& login, const std::string& password, const std::string& name);
    bool loginUser(const std::string& login, const std::string& password);
    void logoutUser();
    void showAllUsers() const;

    // Message management
    void sendPublicMessage(const std::string& text);
    void sendPrivateMessage(const std::string& text, const std::string& toUser);
    void showAllMessages() const;
    void showUserMessages() const;

    // Getters
    bool isUserLoggedIn() const;
    std::string getCurrentUserName() const;
    bool userExists(const std::string& login) const;
};

#endif
