#include <iostream>
#include <vector>
#include <string>
#include <cstdlib>
#include <ctime>

using namespace std;

// ----------------- КОНСТАНТЫ -----------------

 int boardWidth = 20;
 int boardHeight = 10;

 char cellEmptyChar = ' ';
 char cellSnakeHeadChar = 'O';
 char cellSnakeBodyChar = 'o';
 char cellFoodChar = '*';

 char boardBorderHorizontalChar = '-';
 char boardBorderVerticalChar = '|';

 int initialSnakeLength = 3;
 int scorePerFood = 10;

// направления
 int directionUp = 0;
 int directionRight = 1;
 int directionDown = 2;
 int directionLeft = 3;

// ----------------- СТРУКТУРЫ -----------------

struct point {
  int x;
  int y;
};

// ----------------- ВСПОМОГАТЕЛЬНЫЕ ФУНКЦИИ -----------------

bool isInsideBoard(int x, int y) {
  bool insideX = (x >= 0) && (x < boardWidth);
  bool insideY = (y >= 0) && (y < boardHeight);
  return insideX && insideY;
}

bool isSamePoint(point a, point b) {
  return (a.x == b.x && a.y == b.y);
}

bool isPointOnSnake(vector<point> snake, point p) {
  int index = 0;
  for (index = 0; index < (int)snake.size(); ++index) {
    if (isSamePoint(snake[index], p)) {
      return true;
    }
  }
  return false;
}

point generateFoodPosition(vector<point> snake) {
  point food;
  bool ok = false;

  while (!ok) {
    food.x = rand() % boardWidth;
    food.y = rand() % boardHeight;
    if (!isPointOnSnake(snake, food)) {
      ok = true;
    }
  }

  return food;
}

void drawBoard(vector<point> snake, point food, int score) {
  int row = 0;
  int col = 0;

  cout << "\n\n\n";

  cout << boardBorderHorizontalChar;
  for (col = 0; col < boardWidth; ++col) {
    cout << boardBorderHorizontalChar;
  }
  cout << boardBorderHorizontalChar << "\n";

  for (row = 0; row < boardHeight; ++row) {
    cout << boardBorderVerticalChar;

    for (col = 0; col < boardWidth; ++col) {
      char cellChar = cellEmptyChar;
      point currentCell;
      currentCell.x = col;
      currentCell.y = row;

      if (isSamePoint(currentCell, food)) {
        cellChar = cellFoodChar;
      }

      int index = 0;
      for (index = 0; index < (int)snake.size(); ++index) {
        if (isSamePoint(currentCell, snake[index])) {
          if (index == 0) {
            cellChar = cellSnakeHeadChar;
          } else {
            cellChar = cellSnakeBodyChar;
          }
        }
      }

      cout << cellChar;
    }

    cout << boardBorderVerticalChar << "\n";
  }

  cout << boardBorderHorizontalChar;
  for (col = 0; col < boardWidth; ++col) {
    cout << boardBorderHorizontalChar;
  }
  cout << boardBorderHorizontalChar << "\n";

  cout << "Score: " << score << "\n";
  cout << "Controls: w = up, s = down, a = left, d = right, q = quit\n";
}

// получает новый direction по команде
int updateDirectionByCommand(int currentDirection, char command) {
  if (command == 'w') {
    if (currentDirection != directionDown) {
      return directionUp;
    }
  } else if (command == 's') {
    if (currentDirection != directionUp) {
      return directionDown;
    }
  } else if (command == 'a') {
    if (currentDirection != directionRight) {
      return directionLeft;
    }
  } else if (command == 'd') {
    if (currentDirection != directionLeft) {
      return directionRight;
    }
  }
  return currentDirection;
}

// двигаем змейку, возвращаем новое состояние
// возвращает false, если столкновение (game over)
bool moveSnake(vector<point> &snake, point &food, int &score, int direction) {
  point head = snake[0];
  point newHead;
  newHead.x = head.x;
  newHead.y = head.y;

  if (direction == directionUp) {
    newHead.y = head.y - 1;
  } else if (direction == directionDown) {
    newHead.y = head.y + 1;
  } else if (direction == directionLeft) {
    newHead.x = head.x - 1;
  } else if (direction == directionRight) {
    newHead.x = head.x + 1;
  }

  if (!isInsideBoard(newHead.x, newHead.y)) {
    return false;
  }

  if (isPointOnSnake(snake, newHead)) {
    return false;
  }

  bool grow = false;
  if (isSamePoint(newHead, food)) {
    grow = true;
    score += scorePerFood;
  }

  vector<point> newSnake;
  int index = 0;

  newSnake.push_back(newHead);

  for (index = 0; index < (int)snake.size(); ++index) {
    newSnake.push_back(snake[index]);
  }

  if (!grow) {
    newSnake.pop_back();
  } else {
    food = generateFoodPosition(newSnake);
  }

  snake = newSnake;
  return true;
}

// ----------------- MAIN -----------------

int main() {
  srand((unsigned int)time(NULL));

  vector<point> snake;
  int index = 0;

  point start;
  start.x = boardWidth / 2;
  start.y = boardHeight / 2;

  point part;
  part.x = start.x;
  part.y = start.y;

  for (index = 0; index < initialSnakeLength; ++index) {
    part.x = start.x - index;
    part.y = start.y;
    snake.push_back(part);
  }

  int direction = directionRight;
  int score = 0;
  bool gameOver = false;

  point food = generateFoodPosition(snake);

  while (!gameOver) {
    drawBoard(snake, food, score);

    cout << "Command (w/a/s/d/enter/q): ";
    string inputLine;
    getline(cin, inputLine);

    char command = ' ';
    if (!inputLine.empty()) {
      command = inputLine[0];
    }

    if (command == 'q') {
      cout << "Exit by user.\n";
      return 0;
    }

    direction = updateDirectionByCommand(direction, command);

    bool ok = moveSnake(snake, food, score, direction);
    if (!ok) {
      gameOver = true;
    }
  }

  drawBoard(snake, food, score);
  cout << "Game over! Final score: " << score << "\n";

  return 0;
}
