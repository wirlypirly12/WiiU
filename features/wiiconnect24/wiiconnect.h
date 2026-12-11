#pragma once
#include <string>
#include "wsc.h"
#include <vector>

namespace wiiconnect {
    extern WssClient client;

    struct Message {
        std::string timestamp;
        std::string username;
        std::string text;
        std::string color;
    };
    inline char inputBuf[256] = {};
    inline std::vector<Message> messages;
    inline bool scrollToBottom = false;

    bool setup();
    bool connect(std::string url);
    void post();
    void send(std::string msg);


    std::string getToken(std::string key);
    std::string getSession();
    std::string cachedToken();
}