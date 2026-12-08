
#include <algorithm>
#include <fstream>
#include <iostream>
#include <memory>
#include <string>
#include <unordered_set>
#include <vector>

struct Instruction {
  virtual ~Instruction() = default;
  virtual int apply(int value) const = 0;
  virtual std::string repr() const = 0;
};

struct Append : Instruction {
  int operand;

  explicit Append(int _operand) : operand(_operand) {}
  int apply(int value) const override { return 10 * value + operand; }
  std::string repr() const override {
    return "Append: " + std::to_string(operand);
  }
};

struct Mult : Instruction {
  int operand;

  explicit Mult(int _operand) : operand(_operand) {}
  int apply(int value) const override { return value * operand; }
  std::string repr() const override {
    return "Mult: " + std::to_string(operand);
  }
};

struct Div : Instruction {
  int operand;

  explicit Div(int _operand) : operand(_operand) {}
  int apply(int value) const override { return value / operand; }
  std::string repr() const override {
    return "Div: " + std::to_string(operand);
  }
};

struct Repl : Instruction {
  char src, tgt;

  Repl(char _src, char _tgt) : src(_src), tgt(_tgt) {}
  int apply(int value) const override {
    std::string value_str = std::to_string(value);
    std::replace(value_str.begin(), value_str.end(), src, tgt);
    return std::stoi(value_str);
  }
  std::string repr() const override {
    return "Repl: " + std::string(1, src) + "->" + std::string(1, tgt);
  }
};

struct Oct : Instruction {
  int apply(int value) const override {
    int ans = 0;
    int quotient = 1;
    while (value / quotient / 8 > 0) {
      quotient *= 8;
    }
    while (quotient > 0) {
      int digit = value / quotient;
      value %= quotient;
      quotient /= 8;
      ans = 10 * ans + digit;
    }
    return ans;
  }
  std::string repr() const override { return "Oct"; }
};

struct Bksp : Instruction {
  int apply(int value) const override { return value / 10; }
  std::string repr() const override { return "Bksp"; }
};

std::unique_ptr<Instruction> new_instr(const std::string &input) {
  if (input == "bksp") {
    return std::make_unique<Bksp>();
  } else if (input == "oct") {
    return std::make_unique<Oct>();
  } else if (input.contains("->")) {
    return std::make_unique<Repl>(input.at(0), input.at(3));
  } else if (input.contains('/')) {
    return std::make_unique<Div>(input.at(1) - '0');
  } else if (input.contains('*')) {
    return std::make_unique<Mult>(input.at(1) - '0');
  } else {
    return std::make_unique<Append>(input.at(0) - '0');
  }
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

  std::vector<std::unique_ptr<Instruction>> instructions;
  if (myfile.is_open()) {
    std::string input;
    while (myfile >> input) {
      instructions.push_back(new_instr(input.substr(1, input.length() - 2)));
    }
    myfile.close();
  } else {
    std::cout << "Unable to open file" << std::endl;
    return 1;
  }

  std::unordered_set<int> values;
  std::unordered_set<int> turn_values{0};

  bool stop = false;
  int nb_turns = 0;
  while (!stop) {
    std::unordered_set<int> next_turn_values;
    for (int value : turn_values) {
      for (const auto &instruction : instructions) {
        int next_value = instruction->apply(value);
        if (!values.contains(next_value) && (first_half || next_value < 10000))
          next_turn_values.insert(next_value);
      }
    }
    values.insert(next_turn_values.begin(), next_turn_values.end());
    turn_values = std::move(next_turn_values);

    stop = (first_half && ++nb_turns == 3) || turn_values.empty();
  }

  for (int val : values)
    ans += val;

  std::cout << "Answer : " << ans << std::endl;
  return 0;
}
