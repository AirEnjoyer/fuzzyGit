#include <array>
#include <cstdio>
#include <cstdlib>
#include <iostream>
#include <string>

int main(int argc, char *argv[]) {
  std::string owner, repo, branch;
  std::string cloneCommand = "git clone ";
  if (argc == 1) {
    std::cout << "Please enter the owner" << std::endl;
    std::cin >> owner;
  }
  for (int i = 1; i < argc; ++i) {
    std::string arg = argv[i];

    if (arg.substr(0, 2) != "--") {
      owner = arg;
    } else {

      std::string flag = arg.substr(2);
      if (flag == "recurse") {
        cloneCommand += " --recurse-submodules ";
      } else if (flag == "depth") {
        if (i + 1 < argc) {
          cloneCommand += " --depth " + std::string(argv[i + 1]);
          ++i;
        } else {
          std::cerr << "--depth flag requires a value." << std::endl;
          return 1;
        }

      } else if (flag == "branch") {
        if (i + 1 < argc) {
          cloneCommand += " --branch " + std::string(argv[i + 1]);
          ++i;
        } else {
          std::cerr << "--branch flag requires a value." << std::endl;
          return 1;
        }

      } else {
        std::cout << "Unknown flag: --" << flag << std::endl;
        return 1;
      }
    }
  }

  std::string fzfCommand =
      "gh repo list " + owner +
      " --json name,url --limit 1000 | jq -r '.[].name' | fzf";

  FILE *pipe = popen(fzfCommand.c_str(), "r");
  std::array<char, 128> buffer;
  while (fgets(buffer.data(), buffer.size(), pipe) != nullptr) {
    repo += buffer.data();
  }

  cloneCommand += " https://github.com/" + owner + "/" + repo;

  std::system(cloneCommand.c_str());

  return 0;
}
