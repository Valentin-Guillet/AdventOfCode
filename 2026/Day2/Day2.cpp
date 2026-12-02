
#include <fstream>
#include <iostream>
#include <string>
#include <unordered_map>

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

  std::string program;
  if (myfile.is_open()) {
    getline(myfile, program);
    myfile.close();
  } else {
    std::cout << "Unable to open file" << std::endl;
    return 1;
  }

  if (first_half) {
    std::string pattern("roygbv");
    size_t index = 0;
    for (char waypoint : program) {
      do {
        index = (index + 1) % 6;
        ans++;
      } while (pattern[index] != waypoint);
    }
  } else {
    std::unordered_map<char, int> freqs;
    for (char waypoint : program) {
      freqs[waypoint]++;
    }
    int next_dist = 6;
    for (char c : std::string("rvbgyo")) {
      if (freqs[c] > 0) {
        ans += next_dist;
        next_dist = 5;
        ans += 6 * (freqs[c] - 1);
      } else {
        next_dist--;
      }
    }
  }

  std::cout << "Answer : " << ans << std::endl;
  return 0;
}
