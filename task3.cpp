#include "file_processor.h"

#include <cstddef>
#include <fstream>
#include <iostream>
#include <string>
#include <vector>

#include "toy.h"

bool FileProcessor::FilterToysForAges(const std::string& path,
                                      std::vector<std::string>& titles) {
  std::ifstream in_file(path, std::ios::binary);
  if (!in_file.is_open()) {
    std::cout << "Не удалось открыть файл " << path << '\n';
    return false;
  }
  ToyInfo item = {};
  while (in_file.read(reinterpret_cast<char*>(&item), sizeof(item))) {
    std::cout << item.title << ", цена: " << item.cost
              << ", возраст: " << item.age_from
              << '-' << item.age_to << '\n';

    if (item.age_from <= 4 && item.age_to >= 10) {
      titles.push_back(item.title);
    }
  }
  in_file.close();
  return true;
}

void FileProcessor::RunThirdTask(const std::string& path) {
  if (path.empty()) {
    std::cout << "Имя файла не может быть пустым\n";
    return;
  }

  std::vector<std::string> titles;
  if (!FilterToysForAges(path, titles)) {
    return;
  }

  std::cout << "Игрушки для детей 4 и 10 лет:\n";
  if (titles.empty()) {
    std::cout << "Таких игрушек нет\n";
    return;
  }

  for (std::size_t idx = 0; idx < titles.size(); ++idx) {
    if (idx != 0) {
      std::cout << ", ";
    }
    std::cout << titles[idx];
  }
  std::cout << '\n';
}
