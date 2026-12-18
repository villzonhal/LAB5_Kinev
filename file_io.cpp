#include "file_processor.h"

#include <cstddef>
#include <cstdlib>
#include <fstream>
#include <iostream>
#include <limits>
#include <sstream>
#include <string>
#include <vector>

#include "toy.h"

int FileProcessor::GetIntInRange(const std::string& message, int min_limit,
                                 int max_limit) {
  while (true) {
    std::cout << message;
    std::string line;
    if (!std::getline(std::cin, line)) {
      std::exit(EXIT_SUCCESS);
    }
    std::istringstream input(line);
    int val = 0;
    char extra;
    if (input >> val && !(input >> extra) && val >= min_limit &&
        val <= max_limit) {
      return val;
    }
    std::cout << "Ошибка! Введите целое число от " << min_limit << " до "
              << max_limit << '\n';
  }
}

double FileProcessor::GetDoubleInRange(const std::string& message,
                                       double min_limit, double max_limit) {
  while (true) {
    std::cout << message;
    std::string line;
    if (!std::getline(std::cin, line)) {
      std::exit(EXIT_SUCCESS);
    }
    std::istringstream input(line);
    double val = 0.0;
    char extra;
    if (input >> val && !(input >> extra) && val >= min_limit &&
        val <= max_limit) {
      return val;
    }
    std::cout << "Ошибка! Введите число от " << min_limit << " до " << max_limit
              << '\n';
  }
}

std::string FileProcessor::GetFileName(const std::string& message) {
  std::string path;
  while (true) {
    std::cout << message << "(0 - отмена) ";
    if (!std::getline(std::cin, path)) {
      std::exit(EXIT_SUCCESS);
    }

    if (path == "0") {
      return "";
    }

    for (char ch : path) {
      if (ch != ' ' && ch != '\t' && ch != '\r') {
        return path;
      }
    }

    std::cout << "Имя файла не может быть пустым\n";
  }
}

std::string FileProcessor::GetExistingFileName(const std::string& message) {
  std::string path;
  while (true) {
    std::cout << message;
    if (!std::getline(std::cin, path)) {
      return "";
    }

    std::istringstream input(path);
    char ch;
    if (path == "0" || !(input >> ch)) {
      return "";
    }

    std::ifstream check_stream(path);
    if (check_stream.is_open()) {
      check_stream.close();
      return path;
    }
    std::cout << "Файл не найден: " << path << '\n';
  }
}

void FileProcessor::GetMinMaxRange(int abs_limit, int& min_limit,
                                   int& max_limit) {
  min_limit = GetIntInRange("Минимум: ", -abs_limit, abs_limit);
  max_limit = GetIntInRange("Максимум: ", min_limit, abs_limit);
}

int FileProcessor::MakeRandomInt(int min_limit, int max_limit) {
  return min_limit + std::rand() % (max_limit - min_limit + 1);
}

bool FileProcessor::CreateRandomBinFile(const std::string& path, int amount,
                                        int min_limit, int max_limit) {
  std::ofstream out_file(path, std::ios::binary);
  if (!out_file.is_open()) {
    std::cout << "Не удалось открыть файл " << path << '\n';
    return false;
  }

  for (int idx = 0; idx < amount; ++idx) {
    int num = MakeRandomInt(min_limit, max_limit);
    out_file.write(reinterpret_cast<const char*>(&num), sizeof(num));
  }
  out_file.close();
  return true;
}

bool FileProcessor::ReadBinNumbers(const std::string& path,
                                   std::vector<int>& data) {
  std::ifstream in_file(path, std::ios::binary);
  if (!in_file.is_open()) {
    std::cout << "Не удалось открыть файл " << path << '\n';
    return false;
  }

  int num = 0;
  while (in_file.read(reinterpret_cast<char*>(&num), sizeof(num))) {
    data.push_back(num);
  }
  in_file.close();
  return true;
}

void FileProcessor::ShowBinFile(const std::string& path) {
  std::vector<int> data;
  if (!ReadBinNumbers(path, data)) {
    return;
  }
  std::cout << "Числа в файле " << path << ": ";
  for (std::size_t idx = 0; idx < data.size(); ++idx) {
    std::cout << data[idx] << ' ';
  }
  std::cout << '\n';
}

void FileProcessor::ShowTxtFile(const std::string& path) {
  std::ifstream in_file(path);
  if (!in_file.is_open()) {
    std::cout << "Не удалось открыть файл " << path << '\n';
    return;
  }

  std::cout << "Содержимое файла " << path << ":\n";

  std::string line;
  while (std::getline(in_file, line)) {
    std::cout << line << '\n';
  }

  in_file.close();
}

bool FileProcessor::CreateToysBinFile(const std::string& path) {
  int amount = GetIntInRange("Количество игрушек (1-100): ", 1, 100);
  std::ofstream out_file(path, std::ios::binary);
  if (!out_file.is_open()) {
    std::cout << "Не удалось открыть файл " << path << '\n';
    return false;
  }

  for (int idx = 0; idx < amount; ++idx) {
    ToyInfo item = {};
    std::cout << "Игрушка " << idx + 1 << '\n';
    while (true) {
      std::cout << "Название: ";
      std::cin.getline(item.title, sizeof(item.title));
      if (std::cin.eof() || std::cin.bad()) {
        return false;
      }
      if (std::cin.fail()) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Название слишком длинное\n";
        continue;
      }
      if (item.title[0] != '\0') {
        break;
      }
      std::cout << "Название не может быть пустым\n";
    }

    item.cost = GetDoubleInRange("Цена: ", 0.0, 100000.0);
    item.age_from = GetIntInRange("Возраст от (0-18): ", 0, 18);
    item.age_to = GetIntInRange("Возраст до: ", item.age_from, 18);
    out_file.write(reinterpret_cast<const char*>(&item), sizeof(item));
  }
  out_file.close();
  return true;
}

bool FileProcessor::CreateColumnTxtFile(const std::string& path, int amount,
                                        int min_limit, int max_limit) {
  return CreateMatrixTxtFile(path, amount, 1, min_limit, max_limit);
}

bool FileProcessor::CreateMatrixTxtFile(const std::string& path, int line_count,
                                        int col_count, int min_limit,
                                        int max_limit) {
  std::ofstream out_file(path);
  if (!out_file.is_open()) {
    std::cout << "Не удалось открыть файл " << path << '\n';
    return false;
  }

  for (int r = 0; r < line_count; ++r) {
    for (int c = 0; c < col_count; ++c) {
      if (c != 0) {
        out_file << ' ';
      }
      out_file << MakeRandomInt(min_limit, max_limit);
    }
    out_file << '\n';
  }
  out_file.close();
  return true;
}
