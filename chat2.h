#ifndef CHAT2_H
#define CHAT2_H

#include <string>
#include <ctime>

class Message {
private:
    std::string text;
    std::string fromUser;
    std::string toUser;
    std::time_t time;

public:
    Message(const std::string& text, const std::string& fromUser, const std::string& toUser = "ALL");

    void display() const;

    std::string getText() const;
    std::string getFromUser() const;
    std::string getToUser() const;
    std::time_t getTime() const;
    bool isPublic() const;
};

#endif
