#include "chat2.h"
#include <iostream>
#include <iomanip>

Message::Message(const std::string& text, const std::string& fromUser, const std::string& toUser)
    : text(text), fromUser(fromUser), toUser(toUser) {
    time = std::time(nullptr);
}

void Message::display() const {
    std::tm* timeInfo = std::localtime(&time);
    std::cout << "[" << std::put_time(timeInfo, "%H:%M") << "] ";

    if (toUser == "ALL") {
        std::cout << fromUser << " (всем): " << text << std::endl;
    }
    else {
        std::cout << fromUser << " -> " << toUser << ": " << text << std::endl;
    }
}

std::string Message::getText() const { return text; }
std::string Message::getFromUser() const { return fromUser; }
std::string Message::getToUser() const { return toUser; }
std::time_t Message::getTime() const { return time; }
bool Message::isPublic() const { return toUser == "ALL"; }
