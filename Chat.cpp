#include "Chat.h"
#include <iostream>
#include <algorithm>

Chat::Chat() : currentUser(nullptr) {}

bool Chat::registerUser(const std::string& login, const std::string& password, const std::string& name) {
    if (users.find(login) != users.end()) {
        std::cout << "Пользователь с логином '" << login << "' уже существует!" << std::endl;
        return false;
    }

    users.emplace(login, User(login, password, name));
    std::cout << "Пользователь '" << name << "' успешно зарегистрирован!" << std::endl;
    return true;
}

bool Chat::loginUser(const std::string& login, const std::string& password) {
    auto it = users.find(login);
    if (it == users.end()) {
        std::cout << "Пользователь с логином '" << login << "' не найден!" << std::endl;
        return false;
    }

    if (!it->second.checkPassword(password)) {
        std::cout << "Неверный пароль!" << std::endl;
        return false;
    }

    it->second.setOnline(true);
    currentUser = &it->second;
    std::cout << "Добро пожаловать, " << it->second.getName() << "!" << std::endl;
    return true;
}

void Chat::logoutUser() {
    if (currentUser) {
        std::cout << "До свидания, " << currentUser->getName() << "!" << std::endl;
        currentUser = nullptr;
    }
}

void Chat::showAllUsers() const {
    std::cout << "=== СПИСОК ПОЛЬЗОВАТЕЛЕЙ ===" << std::endl;
    for (const auto& pair : users) {
        std::cout << "- " << pair.second.getName() << " (" << pair.first << ")";
        if (pair.second.isUserOnline()) {
            std::cout << " [online]";
        }
        std::cout << std::endl;
    }
}

void Chat::sendPublicMessage(const std::string& text) {
    if (!currentUser) {
        std::cout << "Сначала войдите в систему!" << std::endl;
        return;
    }
    messages.emplace_back(text, currentUser->getLogin(), "ALL");
    std::cout << "Сообщение отправлено всем пользователям!" << std::endl;
}

void Chat::sendPrivateMessage(const std::string& text, const std::string& toUser) {
    if (!currentUser) {
        std::cout << "Сначала войдите в систему!" << std::endl;
        return;
    }

    if (users.find(toUser) == users.end()) {
        std::cout << "Пользователь '" << toUser << "' не найден!" << std::endl;
        return;
    }

    messages.emplace_back(text, currentUser->getLogin(), toUser);
    std::cout << "Приватное сообщение отправлено пользователю '" << toUser << "'!" << std::endl;
}

void Chat::showAllMessages() const {
    std::cout << "=== ВСЕ СООБЩЕНИЯ ===" << std::endl;
    if (messages.empty()) {
        std::cout << "Сообщений пока нет." << std::endl;
        return;
    }

    for (const auto& msg : messages) {
        msg.display();
    }
}

void Chat::showUserMessages() const {
    if (!currentUser) {
        std::cout << "Сначала войдите в систему!" << std::endl;
        return;
    }

    std::cout << "=== ВАШИ СООБЩЕНИЯ ===" << std::endl;
    bool found = false;

    for (const auto& msg : messages) {
        if (msg.getFromUser() == currentUser->getLogin() || msg.getToUser() == currentUser->getLogin()) {
            msg.display();
            found = true;
        }
    }

    if (!found) {
        std::cout << "У вас пока нет сообщений." << std::endl;
    }
}

bool Chat::isUserLoggedIn() const {
    return currentUser != nullptr;
}

std::string Chat::getCurrentUserName() const {
    return currentUser ? currentUser->getName() : "Гость";
}

bool Chat::userExists(const std::string& login) const {
    return users.find(login) != users.end();
}