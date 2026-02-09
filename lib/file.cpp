#include "player.h"

void Player::dump(std::string& string){
    Player::input_file = string.substr(5);
    std::ofstream file(input_file);

    if (!file.is_open()) {
    std:: cout << "Не удалось открыть файл" << std::endl;
    }

    file << Player::width << " " << Player::height << "\n";

    for (Ship& ship : ships) {
        file << ship.size << " " << ship.orientation << " "<< ship.x << " " << ship.y << "\n";
    }

    file.close();
    std:: cout << "ok" << std:: endl;
}
    
void Player::load(std::string& string){
    Player::output_file = string.substr(5);
    std::ifstream file(output_file);

    if (!file.is_open()) {
        std::cout << "Не удалось открыть файл" << std:: endl;
    }

    std::string line;

    if (std::getline(file, line)) {
        std::istringstream iss(line);
        iss >> Player::width >> Player::height;
    }

    while (std::getline(file, line)) {
        std::istringstream iss(line);
        Ship ship;
        iss >> ship.size >> ship.orientation >> ship.x >> ship.y;
        Player::ships.push_back(ship);
        ++Player::deck;
    }
    Player::CreateField( Player::width, Player::width);
    std:: cout << "ok" << std:: endl;
}