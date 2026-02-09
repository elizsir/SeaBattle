#include "player.h"

void Player::SetWidth(const std::string& cmd){
    Player::width = stoull(cmd.substr(9));
    if (Player::width != 0 && Player::height != 0){
        Player::CreateField(Player::width, Player::height);
    }
    if (!Player::master){
        std:: cout << "ok" << std::endl;
    }
}

void Player::SetHeight(const std:: string& cmd){
    Player::height = stoull(cmd.substr(10));
    if (Player::width != 0 && Player::height != 0){
        Player::CreateField(Player::width, Player::height);
    }
    if (!Player::master){
        std:: cout << "ok" << std::endl;
    }
}

bool Player::SetCount(const std::string& string) {
    uint64_t n = stoull(string.substr(14));

    if (string[11] == '1') {
        Player::one_deck = n;
        if (Player::placement(1, one_deck)) {
            if (!Player::master){
                std::cout << "ok" << std::endl;
            }
        } else {
            std::cout << "failed" << std::endl;
        }
    } else if (string[11] == '2') {
        Player::two_deck = n;
        if (Player::placement(2, two_deck)) {
            std::cout << "ok" << std::endl;
        } else {
            std::cout << "failed" << std::endl;
        }
    } else if (string[11] == '3') {
        Player::three_deck = n;
        if (Player::placement(3, three_deck)) {
            std::cout << "ok" << std::endl;
        } else {
            std::cout << "failed" << std::endl;
        }
    } else if (string[11] == '4') {
        Player::four_deck = n;
        if (Player::placement(4, four_deck)) {
            std::cout << "ok" << std::endl;
        } else {
            std::cout << "failed" << std::endl;
        }
    } else {
        std::cout << "failed" << std::endl;
    }

    return true;
}


void Player::GetWidth(){
    std::cout << Player::width << std:: endl;
}

void Player::GetHeight(){
    std::cout << Player::height << std:: endl;
    Player::CreateField(Player::width, Player::height);
}

void Player::GetCount(std:: string& string){
    if (string[11] == '1') {
        std:: cout << Player::one_deck << std:: endl;
    } else if (string[11] == '2') {
        std:: cout << Player::two_deck << std:: endl;
    } else if (string[11] == '3') {
        std:: cout << Player::three_deck << std:: endl;
    } else if (string[11] == '4') {
        std:: cout << Player::four_deck << std:: endl;
    }
}



void Player::finished(){
    if (Player::is_finished){
        std::cout << "yes" << std::endl;
    } else{
        std::cout << "no" << std::endl;
    }
}

void Player::win(){
    if (Player::is_win){
        std::cout << "yes" << std::endl;
    } else{
        std::cout << "no" << std:: endl;
    }
}

void Player::lose(){
    if (!Player::is_win){
        std::cout << "yes" << std::endl;
    } else{
        std::cout << "no" << std:: endl;
    }
}

void Player::start(){
    Player::active = true;
    Player::other_deck = Player::deck;
    if (Player::count_shot != 0){
        std::cout << "ok" << std:: endl;
    } else{
        if (output_file != ""){
            if (Player::placement()){
                std::cout << "ok" << std:: endl;
                for (int i = 0; i < field.size(); ++i){
                    for (int j = 0; j < field[i].size(); ++j){
                        std:: cout << field[i][j];
                }
                std:: cout << std:: endl;
                }
            } else{
                std::cout << "failed" << std:: endl;
            }
        } else{
            std::cout << "ok" << std:: endl;
        }
    }
}

void Player::stop(){
    Player::active = false;
    std::cout << "ok" << std:: endl;
}

void Player::SetResult(const std::string& string){
    Player::last_my_rez = string.substr(12, string.length() - 13);
    if (Player::last_my_rez == "kill"){
        --Player::deck;
    }
    std:: cout << "ok" << std:: endl;
    if (Player::deck == 0 || Player::other_deck == 0){
        Player::is_finished = true;
        Player::active = false;
        if (Player::deck == 0){
            Player::is_win = true;
        }
    }
}

bool Player::IsNumber(const std::string& string){
    for (int i = 0; i < string.length(); ++i){
        if (string[i] > '9' || string[i] < '0'){
            return false;
        }
    }
    return true;
}