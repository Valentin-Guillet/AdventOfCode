
#include <algorithm>
#include <endian.h>
#include <fstream>
#include <iostream>
#include <ostream>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

int main(int argc, char *argv[]) {
  bool first_half = true;
  int ans = 1;

  std::ifstream myfile("input");
  for (int i = 1; i < argc; ++i) {
    std::string arg(argv[i]);
    if (arg == "-t" || arg == "--test")
      myfile = std::ifstream("test_input");

    else if (arg == "-s" || arg == "--second")
      first_half = false;
  }

  std::vector<int> ids;
  if (myfile.is_open()) {
    std::string input;
    while (getline(myfile, input)) {
      ids.emplace_back(std::stoi(input));
    };
    myfile.close();
  } else {
    std::cout << "Unable to open file" << std::endl;
    return 1;
  }

  std::unordered_map<int, int> freqs;
  for (int id : ids) {
    freqs[id]++;
  }

  std::vector<std::pair<int, int>> freq_vec;
  for (auto &&elt : freqs) {
    freq_vec.emplace_back(elt);
  }

  std::sort(freq_vec.begin(), freq_vec.end(),
            [](const auto &a, const auto &b) { return a.second > b.second; });

  if (first_half) {
    for (int i = 0; i < 3; ++i) {
      ans *= freq_vec[i].first;
    }
  } else {
    for (int i = 0; i < 3; ++i) {
      ans *= freq_vec[freq_vec.size() - i - 1].first;
    }
  }

  std::cout << "Answer : " << ans << std::endl;
  return 0;
}
