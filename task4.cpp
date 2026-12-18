#include "file_processor.h"

#include <fstream>
#include <iostream>
#include <string>

bool FileProcessor::GetMinAndMax(const std::string& path, int& min_num,
                                 int& max_num) {
  std::ifstream in_file(path);
  if (!in_file.is_open()) {
    std::cout << "Не удалось открыть файл " << path << '\n';
    return false;
  }
  int current = 0;
  if (!(in_file >> current)) {
    in_file.close();
    std::cout << "Нет чисел в файле\n";
    return false;
  }
  min_num = current;
  max_num = current;
  while (in_file >> current) {
    if (current < min_num) {
      min_num = current;
    }
    if (current > max_num) {
      max_num = current;
    }
  }
  in_file.close();
  return true;
}

void FileProcessor::RunFourthTask(const std::string& path) {
  if (path.empty()) {
    std::cout << "Имя файла не может быть пустым\n";
    return;
  }
  int min_num = 0;
  int max_num = 0;
  if (!GetMinAndMax(path, min_num, max_num)) {
    return;
  }
  ShowTxtFile(path);
  std::cout << "Минимум: " << min_num << ", максимум: " << max_num << '\n';
  std::cout << "Произведение: " << min_num * max_num << '\n';
}
