#include <string>
#include <iostream>
#include "lib/game.h"
#include "lib/player.h"


int main() {
    Player player;

    while(true) {
        std::string cmd;
        std::getline(std::cin, cmd);

        if(cmd == "exit") {
            std:: cout << "ok" << std:: endl;
            return 0;
        } else if(cmd == "ping") {  
            std::cout << "pong" << std::endl;
        } else if (cmd.substr(0, 6) == "create"){
            std:: cout << "ok" << std:: endl;
            if (cmd[8] == 'm'){
                player.master = true;
                player.SetWidth("set width 60");
                player.SetHeight("set height 1");
                player.SetCount("set count [1] 1");
            }
        } else if (cmd == "stop"){
            player.stop();
        }else if (cmd == "start"){
            player.start();
        } else if (cmd.substr(0, 9) == "set width"){
            player.SetWidth(cmd);
        } else if (cmd.substr(0, 10) == "set height"){
            player.SetHeight(cmd);
        } else if (cmd.substr(0, 9) == "get width"){
            player.GetWidth();
        } else if (cmd.substr(0, 10) == "get height"){
            player.GetHeight();
        } else if (cmd.substr(0, 9) == "set count"){
            player.SetCount(cmd);
        } else if (cmd.substr(0, 9) == "get count"){
            player.GetCount(cmd);
        } else if (cmd.substr(0,12) == "set strategy"){
            if (cmd[14] == 'o'){
                player.ordered(cmd);
            } else{
                player.custom(cmd);
            }
        } else if (cmd.substr(0, 4) == "shot" && cmd.length() == 4){
            player.shot();
        } else if (cmd.substr(0, 4) == "shot"){
            uint64_t x;
            uint64_t y;
            std::string number = "";
            for (int i = 5; i < cmd.length(); ++i){
                if (cmd[i] >= '0' && cmd[i] <= '9'){
                    number += cmd[i];
                } else{
                    x = stoull(number);
                    number = "";
                }
            }
            y = stoull(number);
            player.shot(x, y);
        } else if (cmd == "finished"){
            player.finished();
        } else if (cmd == "win"){
            player.win();
        } else if (cmd == "lose"){
            player.lose();
        } else if (cmd.substr(0, 4) == "dump"){
            player.dump(cmd);
        } else if (cmd.substr(0, 4) == "load"){
            player.load(cmd);
        } else if (cmd.substr(0, 10) == "set result"){
            player.SetResult(cmd);
        }
    }
    return 0;
}

