
#include <cstdlib>
#include <fstream>
#include <iostream>
#include <string>
#include <vector>

struct Tree {
  size_t x;
  size_t y;
};

int main(int argc, char *argv[]) {
  bool first_half = true;
  int ans = 0;

  std::ifstream myfile("input");
  for (int i = 1; i < argc; ++i) {
    std::string arg(argv[i]);
    if (arg == "-t" || arg == "--test")
      myfile = std::ifstream("test_input");

    else if (arg == "-s" || arg == "--second")
      first_half = false;
  }

  std::vector<std::string> map;
  if (myfile.is_open()) {
    std::string input;
    while (getline(myfile, input)) {
      map.emplace_back(input);
    }
    myfile.close();
  } else {
    std::cout << "Unable to open file" << std::endl;
    return 1;
  }

  std::vector<Tree> trees;
  for (size_t row = 0; row < map.size(); ++row) {
    for (size_t col = 0; col < map[0].length(); ++col) {
      if (map[row][col] == '#')
        trees.emplace_back(row, col);
    }
  }

  for (size_t ind1 = 0; ind1 < trees.size(); ++ind1) {
    Tree t1 = trees[ind1];
    for (size_t ind2 = ind1 + 1; ind2 < trees.size(); ++ind2) {
      Tree t2 = trees[ind2];
      size_t x3, y3, x4, y4;
      if (first_half) {
        if (t1.x >= t2.x || t1.y >= t2.y || t2.x - t1.x != t2.y - t1.y)
          continue;
        x3 = t2.x;
        x4 = t1.x;
        y3 = t1.y;
        y4 = t2.y;
      } else {
        if (t1.x > t2.x || t1.y >= t2.y)
          continue;
        int xc = (t1.x + t2.x);
        int yc = (t1.y + t2.y);
        int xd = (t2.x - t1.x);
        int yd = (t2.y - t1.y);
        if (yd > xc || xd > yc || yc + xd >= 2 * (int)map[0].size() ||
            xc + yd >= 2 * (int)map.size() || (xd + yc) % 2 == 1 ||
            (xc + yd) % 2 == 1)
          continue;
        x3 = (xc - yd) / 2;
        y3 = (yc + xd) / 2;
        x4 = (xc + yd) / 2;
        y4 = (yc - xd) / 2;
      }
      if (map[x3][y3] == '#' && map[x4][y4] == '#') {
        ans++;
      }
    }
  }

  std::cout << "Answer : " << ans << std::endl;
  return 0;
}
