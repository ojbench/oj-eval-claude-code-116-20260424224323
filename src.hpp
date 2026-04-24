#ifndef SRC_HPP
#define SRC_HPP
#include <iostream>
#include <utility>
#include <vector>
#include <deque>
struct Map;
enum class instruction{UP, DOWN, LEFT, RIGHT, NONE};
//the instruction of the snake

bool is_food(Map* map, int x, int y);
//return true if the cell at (x,y) is food

bool is_wall(Map* map, int x, int y);
//return true if the cell at (x,y) is wall

void eat_food(Map* map, int x, int y);
//remove the food at (x,y)

int get_height(Map* map);
//return the height of the map

int get_width(Map* map);
//return the width of the map


struct Snake{
  // store the necessary information of the snake
  // use any data structure you like
  // you can also add any necessary function
  //------------------------------------------
  // TODO

  std::deque<std::pair<int, int>> body;
  instruction current_dir;
  int length;

  void initialize(int x, int y, instruction ins){
    // (x,y) isthe position of the head of the snake, ins is the initial orientation of the snake
    //------------------------------------------
    // TODO
    body.clear();
    body.push_front({x, y});
    current_dir = ins;
    length = 1;
  }
  int get_length(){
    //return the length of the snake
    //------------------------------------------
    //TODO
    return length;
  }
  bool move(Map* map, instruction ins){
    //the current map and the next instruction
    //return false if the snake is dead
    //return true if the snake is alive
    //------------------------------------------
    //TODO

    // Check if instruction is opposite to current direction
    if ((current_dir == instruction::UP && ins == instruction::DOWN) ||
        (current_dir == instruction::DOWN && ins == instruction::UP) ||
        (current_dir == instruction::LEFT && ins == instruction::RIGHT) ||
        (current_dir == instruction::RIGHT && ins == instruction::LEFT)) {
      return false;
    }

    // If instruction is NONE, continue in current direction
    if (ins == instruction::NONE) {
      ins = current_dir;
    } else {
      current_dir = ins;
    }

    // Calculate new head position
    int head_x = body.front().first;
    int head_y = body.front().second;

    switch (ins) {
      case instruction::UP:
        head_x--;
        break;
      case instruction::DOWN:
        head_x++;
        break;
      case instruction::LEFT:
        head_y--;
        break;
      case instruction::RIGHT:
        head_y++;
        break;
      default:
        break;
    }

    // Check boundaries
    if (head_x < 0 || head_x >= get_height(map) ||
        head_y < 0 || head_y >= get_width(map)) {
      return false;
    }

    // Check wall collision
    if (is_wall(map, head_x, head_y)) {
      return false;
    }

    // Check self collision
    for (auto pos : body) {
      if (pos.first == head_x && pos.second == head_y) {
        return false;
      }
    }

    // Move snake
    body.push_front({head_x, head_y});

    // Check if food is eaten
    if (is_food(map, head_x, head_y)) {
      eat_food(map, head_x, head_y);
      length++;
    } else {
      body.pop_back();
    }

    return true;
  }
  std::pair<int, std::pair<int,int>*> get_snake(){
    //return the length of the snake and a pointer to the array of the position of the snake
    //you can store the head as the first element
    //------------------------------------------
    //TODO
    std::pair<int, int>* arr = new std::pair<int, int>[length];
    for (int i = 0; i < length; i++) {
      arr[i] = body[i];
    }
    return {length, arr};
  }
};

const int MaxWidth = 20;
struct Map{
  // store the necessary information of the map
  bool wall[MaxWidth][MaxWidth];
  bool food[MaxWidth][MaxWidth];
  int width, height;
  int get_height(){
    //return the height of the map
    //TODO
    return height;
  }
  int get_width(){
    //return the width of the map
    //TODO
    return width;
  }
  bool is_food(int x, int y){
    //return true if the cell at (x,y) is food
    //TODO
    if (x < 0 || x >= height || y < 0 || y >= width) {
      return false;
    }
    return food[x][y];
  }
  void eat_food(int x, int y){
    //eat the food at (x,y)
    //TODO
    if (x >= 0 && x < height && y >= 0 && y < width) {
      food[x][y] = false;
    }
  }
  bool is_wall(int x, int y){
    //return true if the cell at (x,y) is wall
    //TODO
    if (x < 0 || x >= height || y < 0 || y >= width) {
      return false;
    }
    return wall[x][y];
  }
  // use any data structure you like
  // you can also add any necessary function
  //------------------------------------------
  //TODO


  void initialize(Snake *snake){
    char str[MaxWidth];
    int head_x = -1 , head_y = -1;
    instruction ins;
    //------------------------------------------
    //TODO

    // Read map dimensions
    std::cin >> height >> width;

    // Read map layout
    for (int i = 0; i < height; i++) {
      std::cin >> str;
      for (int j = 0; j < width; j++) {
        if (str[j] == '#') {
          wall[i][j] = true;
          food[i][j] = false;
        } else if (str[j] == '*') {
          wall[i][j] = false;
          food[i][j] = true;
        } else if (str[j] == '@') {
          wall[i][j] = false;
          food[i][j] = false;
          head_x = i;
          head_y = j;
        } else {
          wall[i][j] = false;
          food[i][j] = false;
        }
      }
    }

    // Read initial direction
    char dir;
    std::cin >> dir;
    switch (dir) {
      case 'U':
        ins = instruction::UP;
        break;
      case 'D':
        ins = instruction::DOWN;
        break;
      case 'L':
        ins = instruction::LEFT;
        break;
      case 'R':
        ins = instruction::RIGHT;
        break;
      default:
        ins = instruction::UP;
        break;
    }

    //------------------------------------------
    snake->initialize(head_x, head_y, ins);
  }
  void print(Snake *snake){
    auto snake_body = snake->get_snake();
    //------------------------------------------
    //TODO

    // Create a temporary map for printing
    char temp[MaxWidth][MaxWidth];

    // Initialize with walls and food
    for (int i = 0; i < height; i++) {
      for (int j = 0; j < width; j++) {
        if (wall[i][j]) {
          temp[i][j] = '#';
        } else if (food[i][j]) {
          temp[i][j] = '*';
        } else {
          temp[i][j] = '.';
        }
      }
    }

    // Place snake
    for (int i = 0; i < snake_body.first; i++) {
      int x = snake_body.second[i].first;
      int y = snake_body.second[i].second;
      if (i == 0) {
        temp[x][y] = '@';
      } else {
        temp[x][y] = 'o';
      }
    }

    // Print the map
    for (int i = 0; i < height; i++) {
      for (int j = 0; j < width; j++) {
        std::cout << temp[i][j];
      }
      std::cout << std::endl;
    }

    // Clean up allocated memory
    delete[] snake_body.second;
  }
};

struct Game{
  Map *map;
  Snake *snake;
  int score;
  int round;
  void initialize(){
    map = new Map();
    snake = new Snake();
    map->initialize(snake);
    score = 0;
    round = 0;
  }
  bool step()
  {
    char str[MaxWidth];
    std::cin >> str;
    instruction ins;
    switch(str[0]){
      case 'U':
        ins = instruction::UP;
        break;
      case 'D':
        ins = instruction::DOWN;
        break;
      case 'L':
        ins = instruction::LEFT;
        break;
      case 'R':
        ins = instruction::RIGHT;
        break;
      default:
        ins = instruction::NONE;
    }
    if(snake->move(map, ins)){
      score++;
    }else{
      return false;
    }
    return true;
  }
  void print(){
    std::cout<< "Round: " << round << std::endl;
    map->print(snake);
  }
  void play()
  {
    while(step()){
      round++;
      print();
    }
    score += snake->get_length() ;
    std::cout << "Game Over" << std::endl;
    std::cout << "Score: " << score << std::endl;
  }
};
#endif