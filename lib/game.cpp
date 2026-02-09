#include "game.h"

//меняю значение
void Game::ordered(std::string& string){
    Game::ordered_ = true;
    Game::custom_ = false;
    std::cout << "ok" << std::endl;
}

//меняю значение
void Game::custom(std::string& string){
    Game::ordered_ = false;
    Game::custom_ = true;
    std::cout << "ok" << std::endl;
}

//я стреляю
void Game::ordered(){
    if (Game::active){
        std:: cout << Game::next_shot.first << " " << Game::next_shot.second << std:: endl;
        if (next_shot.first == Game::width - 1){
            next_shot.first = 0;
            ++next_shot.second;
        } else{
            ++next_shot.first;
        }
    } else{
        std:: cout << "Игра остановлена или закончилась" << std:: endl;
    }
}

//я стреляю
void Game::custom(){
    if (Game::active){
        if (Game::count_shot == 1){
            Game::CreateMyField(Game::width, Game::height);
        }
        std:: cout << Game::next_shot.first << " " << Game::next_shot.second << std:: endl;
        my_field[Game::next_shot.second][Game::next_shot.first] = '.';
        int x = rand() % width;
        int y = rand() % height;
        while (Game::my_field[y][x] == '.'){
            x = rand() % width;
            y = rand() % height;
        }
        if (Game::count_shot != Game::width * Game::height){
            Game::next_shot = {x, y};
        }
    } else{
        std:: cout << "Игра остановлена или закончилась" << std:: endl;
    }
}

//я стреляю
void Game::shot(){
    if (Game::active){
        ++Game::count_shot;
        if (ordered_){
            Game::ordered();
        } else{
            Game::custom();
        }
    } else{
        std:: cout << "Игра остановлена или закончилась" << std:: endl;
    }
}

//я принимаю выстрел
void Game::shot(uint64_t& x, uint64_t& y) {
    if (Game::active){
        if (field[y][x] != 'X') {
            std::cout << "miss" << std::endl;
            return;
        }
        field[y][x] = '-';

        for (size_t i = 0; i < ships.size(); ++i) {
            Ship& ship = ships[i];
            bool isPartOfShip = false;
            bool isKill = true;

            for (size_t j = 0; j < ship.parts.size(); ++j) {
                const std::pair<int, int>& part = ship.parts[j];
                if (part.first == x && part.second == y) {
                    isPartOfShip = true;
                }

                if (field[part.second][part.first] == 'X') {
                    isKill = false;
                }
            }

            if (isPartOfShip) {
                if (isKill) {
                    std::cout << "kill" << std::endl;
                    ships.erase(ships.begin() + i);
                    --Game::other_deck;
                } else {
                    std::cout << "hit" << std::endl;
                }
                if (Game::deck == 0 || Game::other_deck == 0){
                    Game::is_finished = true;
                    Game::active = false;
                    if (Game::deck == 0){
                        Game::is_win = true;
                    }
                }
                return;
            }
        }
    } else{
        std:: cout << "Игра остановлена или закончилась" << std:: endl;
    }
}

void Game::CreateField(uint64_t& x, uint64_t& y){
    for (uint64_t i = 0; i < y; ++i) {
        std::vector<char> row;
        for (uint64_t j = 0; j < x; ++j) {
            row.push_back('-');
        }
        field.push_back(row);
        
    }  
}

void Game::CreateMyField(uint64_t& x, uint64_t& y){
    for (uint64_t i = 0; i < y; ++i) {
        std::vector<char> row;
        for (uint64_t j = 0; j < x; ++j) {
            row.push_back('-');
        }
        Game::my_field.push_back(row);
    }  
}

bool Game::placement(){
    for (Ship& ship : ships) {
        if (ship.orientation == "v") {
            if (ship.y + ship.size > field.size() || ship.x >= field[0].size()) return false;
        } else if (ship.orientation == "h") {
            if (ship.x + ship.size > field[0].size() || ship.y >= field.size()) return false;
        } else {
            return false;
        }

        for (int i = 0; i < ship.size; i++) {
            if (ship.orientation == "v") {
                if (field[ship.y + i][ship.x] == 'X'){
                    return false;
                }
                field[ship.y + i][ship.x] = 'X';
                ship.parts.push_back({ship.x, ship.y + i});
            } else {
                if (field[ship.y][ship.x + i] == 'X'){
                    return false;
                }
                field[ship.y][ship.x + i] = 'X';
                ship.parts.push_back({ship.x + i, ship.y});
            }
        }
    }
    return true;
}

bool Game::canPlaceShip(uint64_t x, uint64_t y, int size, char orientation) {
    uint64_t check_x, check_y, new_x, new_y;
    if (orientation == 'v') {
        if (y + size > field.size()) {
            return false;
        }
    } else if (orientation == 'h') {
        if (x + size > field[0].size()) {
            return false;
        }
    }


    for (int i = 0; i < size; ++i) {
        new_x = x;
        new_y = y;


        if (orientation == 'h') {
            new_x += i;
        }

        if (orientation == 'v') {
            new_y += i;
        }

        if (field[new_y][new_x] == 'X') {
            return false;
        }

        for (int dx = -1; dx <= 1; ++dx) {
            for (int dy = -1; dy <= 1; ++dy) {
                check_x = new_x + dx;
                check_y = new_y + dy;
                if (check_x >= 0 && check_y >= 0 && check_x < field[0].size() && check_y < field.size()) {
                    if (field[check_y][check_x] == 'X') {
                        return false;
                    }
                }
            }
        }
    }
    return true;
}

void Game::placeShip(uint64_t x, uint64_t y, int size, char orientation) {
    Ship ship;
    ship.size = size;
    ship.x = x;
    ship.y = y;
    ship.orientation = orientation;

    for (int i = 0; i < size; ++i) {
        if (orientation == 'h') {
            field[y][x + i] = 'X';
            ship.parts.push_back({x + i, y});
        } else {
            field[y + i][x] = 'X';
            ship.parts.push_back({x, y + i});
        }
    }
    ships.push_back(ship);
    ++Game::deck;
}

bool Game::placement(int size, uint64_t count) {
    if (count == 0) {
        return true;
    }

    std::srand(std::time(0));
    uint64_t x,y;

    for (uint64_t i = 0; i < count; ++i) {
        bool placed = false;

        for (int attempt = 0; attempt < 1000; ++attempt) {
            x = rand() % width;
            y = rand() % height;
            char orientation = (rand() % 2 == 0) ? 'h' : 'v';

            if (canPlaceShip(x, y, size, orientation)) {
                placeShip(x, y, size, orientation);
                placed = true;
                break;
            }
        }

        if (!placed) {
            return false;
        }
    }
    return true;
}