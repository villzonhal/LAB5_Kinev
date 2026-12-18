#include "file_processor.h"

#include <cstddef>
#include <fstream>
#include <iostream>
#include <string>

bool FileProcessor::SaveLineSizes(const std::string& src_path,
                                  const std::string& dst_path,
                                  int& total_lines) {
  std::ifstream in_file(src_path);
  if (!in_file.is_open()) {
    std::cout << "Не удалось открыть файл " << src_path << '\n';
    return false;
  }
  std::ofstream out_file(dst_path);
  if (!out_file.is_open()) {
    in_file.close();
    std::cout << "Не удалось открыть файл " << dst_path << '\n';
    return false;
  }

  std::string row;
  total_lines = 0;
  while (std::getline(in_file, row)) {
    if (!row.empty() && row.back() == '\r') {
      row.pop_back();
    }
    if (total_lines == 0 && row.compare(0, 3, "\xEF\xBB\xBF") == 0) {
      row.erase(0, 3);
    }

    std::size_t length = 0;
    for (unsigned char byte : row) {
      if (byte < 128 || byte >= 192) {
        ++length;
      }
    }
    out_file << length << '\n';
    ++total_lines;
  }
  in_file.close();
  out_file.close();
  return true;
}

void FileProcessor::RunSixthTask(const std::string& src_path,
                                 const std::string& dst_path) {
  if (src_path.empty() || dst_path.empty()) {
    std::cout << "Имя файла не может быть пустым\n";
    return;
  }
  if (src_path == dst_path) {
    std::cout << "Выберите другой выходной файл\n";
    return;
  }
  int total_lines = 0;
  if (!SaveLineSizes(src_path, dst_path, total_lines)) {
    return;
  }
  std::cout << "Обработано строк: " << total_lines
            << "\nФайл с длинами: " << dst_path << '\n';
}
