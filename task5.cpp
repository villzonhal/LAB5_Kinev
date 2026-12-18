#include "file_processor.h"

#include <fstream>
#include <iostream>
#include <string>

bool FileProcessor::CountOddValues(const std::string& path, int& odd_count) {
  std::ifstream in_file(path);
  if (!in_file.is_open()) {
    std::cout << "Не удалось открыть файл " << path << '\n';
    return false;
  }
  odd_count = 0;
  int current = 0;
  while (in_file >> current) {
    if (current % 2 != 0) {
      ++odd_count;
    }
  }
  in_file.close();
  return true;
}

void FileProcessor::RunFifthTask(const std::string& path) {
  if (path.empty()) {
    std::cout << "Имя файла не может быть пустым\n";
    return;
  }
  int odd_count = 0;
  if (!CountOddValues(path, odd_count)) {
    return;
  }
  ShowTxtFile(path);
  std::cout << "Количество нечётных чисел: " << odd_count << '\n';
}
