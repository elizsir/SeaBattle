#include "game.h"
class Player: public Game{

public:
    void finished();
    void win();
    void lose();
    void dump(std::string& string);
    void load(std::string& string);
    void start();
    void stop();
    void SetResult(const std::string& string);
    void SetWidth(const std::string& cmd);
    void SetHeight(const std::string& cmd);
    bool SetCount(const std::string& string);
    void GetWidth();
    void GetHeight();
    void GetCount(std:: string& string);
    bool master = false;

private:
    bool IsNumber(const std::string& string);
};