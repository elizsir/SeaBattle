#include <iostream>
#include <utility>
#include <vector>
#include <fstream>
#include <string>
#include <sstream>
#include <cstdlib>
#include <ctime>

#ifndef GAME_H
#define GAME_H

struct Ship{
    uint64_t x;
    uint64_t y;
    std::string orientation;
    int size;
    std::vector<std::pair<int, int>> parts;
};

class Game{
public:
    uint64_t width = 0;
    uint64_t height = 0;

    uint64_t count_shot = 0;

    uint64_t one_deck = 0;
    uint64_t two_deck = 0;
    uint64_t three_deck= 0;
    uint64_t four_deck = 0;
    uint64_t deck = 0;
    uint64_t other_deck =0;

    std::string  input_file = "";
    std::string output_file = "";

    std::string last_my_rez;
    bool custom_ = false;
    bool ordered_ = false;

    bool my_shot;

    bool active;

    std::pair<uint64_t, uint64_t> next_shot = {0, 0};

    bool is_finished;
    bool is_win;

    void ordered(std::string& string);
    void custom(std::string& string);
    void shot();
    void shot(uint64_t& x, uint64_t& y);

protected:
    std::vector<Ship> ships;
    std::vector<std::vector<char>> field;
    std::vector<std::vector<char>> my_field;

    void CreateField(uint64_t& x, uint64_t& y);
    void shot(bool active);
    bool placement();
    void ordered();
    void custom();
    bool placement(int size, uint64_t count);
    bool canPlaceShip(uint64_t x, uint64_t y, int size, char orientation);
    void placeShip(uint64_t x, uint64_t y, int size, char orientation);
    void CreateMyField(uint64_t& x, uint64_t& y);
};
#endif