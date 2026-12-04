
#include <fstream>
#include <iostream>
#include <string>
#include <vector>

int get_min_instr(const std::string &barcode) {
  for (size_t len = 1; len <= barcode.length(); ++len) {
    std::vector<char> matches(len, ' ');
    bool is_valid = true;
    for (size_t index = 0; index < barcode.length(); ++index) {
      char c = barcode[index];
      if (matches[index % len] == ' ' && c != '?') {
        matches[index % len] = c;
      } else if (c != '?' && c != matches[index % len]) {
        is_valid = false;
        break;
      }
    }
    if (is_valid) {
      return len;
    }
  }
  return -1;
}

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

  std::vector<std::string> barcodes;
  if (myfile.is_open()) {
    std::string input;
    while (getline(myfile, input)) {
      barcodes.emplace_back(input);
    }
    myfile.close();
  } else {
    std::cout << "Unable to open file" << std::endl;
    return 1;
  }

  if (first_half) {
    for (std::string barcode : barcodes)
      ans += get_min_instr(barcode);
  } else {
    std::string full_barcode;
    for (const std::string &barcode : barcodes)
      full_barcode += barcode;
    ans = get_min_instr(full_barcode);
  }

  std::cout << "Answer : " << ans << std::endl;
  return 0;
}
