#include <iostream>
#include <string>
#include "Chat.h"

void showMenu(bool isLoggedIn) {
    std::cout << "\n=== МЕНЮ ЧАТА ===" << std::endl;
    if (!isLoggedIn) {
        std::cout << "1. Регистрация" << std::endl;
        std::cout << "2. Вход" << std::endl;
    }
    else {
        std::cout << "3. Отправить сообщение всем" << std::endl;
        std::cout << "4. Отправить приватное сообщение" << std::endl;
        std::cout << "5. Показать всех пользователей" << std::endl;
        std::cout << "6. Показать все сообщения" << std::endl;
        std::cout << "7. Показать мои сообщения" << std::endl;
        std::cout << "8. Выход" << std::endl;
    }
    std::cout << "0. Выход из программы" << std::endl;
    std::cout << "Выберите действие: ";
}

int main() {
    Chat chat;
    int choice;
    bool running = true;

    std::cout << "=== ДОБРО ПОЖАЛОВАТЬ В КОНСОЛЬНЫЙ ЧАТ ===" << std::endl;

    while (running) {
        showMenu(chat.isUserLoggedIn());
        std::cin >> choice;
        std::cin.ignore(); // Очищаем буфер

        switch (choice) {
        case 0: // Выход из программы
            running = false;
            std::cout << "До свидания!" << std::endl;
            break;

        case 1: // Регистрация
            if (!chat.isUserLoggedIn()) {
                std::string login, password, name;
                std::cout << "Регистрация нового пользователя:" << std::endl;
                std::cout << "Логин: "; std::getline(std::cin, login);
                std::cout << "Пароль: "; std::getline(std::cin, password);
                std::cout << "Имя: "; std::getline(std::cin, name);

                chat.registerUser(login, password, name);
            }
            else {
                std::cout << "Вы уже вошли в систему!" << std::endl;
            }
            break;

        case 2: // Вход
            if (!chat.isUserLoggedIn()) {
                std::string login, password;
                std::cout << "Вход в систему:" << std::endl;
                std::cout << "Логин: "; std::getline(std::cin, login);
                std::cout << "Пароль: "; std::getline(std::cin, password);

                chat.loginUser(login, password);
            }
            else {
                std::cout << "Вы уже вошли в систему!" << std::endl;
            }
            break;

        case 3: // Отправить всем
            if (chat.isUserLoggedIn()) {
                std::string text;
                std::cout << "Сообщение для всех: ";
                std::getline(std::cin, text);
                chat.sendPublicMessage(text);
            }
            break;

        case 4: // Приватное сообщение
            if (chat.isUserLoggedIn()) {
                std::string text, toUser;
                std::cout << "Логин получателя: ";
                std::getline(std::cin, toUser);
                std::cout << "Сообщение: ";
                std::getline(std::cin, text);
                chat.sendPrivateMessage(text, toUser);
            }
            break;

        case 5: // Показать пользователей
            chat.showAllUsers();
            break;

        case 6: // Показать все сообщения
            chat.showAllMessages();
            break;

        case 7: // Показать мои сообщения
            chat.showUserMessages();
            break;

        case 8: // Выход
            if (chat.isUserLoggedIn()) {
                chat.logoutUser();
            }
            break;

        default:
            std::cout << "Неверный выбор! Попробуйте снова." << std::endl;
        }
    }

    return 0;
}