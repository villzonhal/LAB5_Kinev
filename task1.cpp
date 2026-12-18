#include "file_processor.h"

#include <cstddef>
#include <fstream>
#include <iostream>
#include <string>
#include <vector>

bool FileProcessor::SaveGrowingBlocks(const std::string& dst_path,
                                      const std::vector<int>& data) {
  std::ofstream out_file(dst_path, std::ios::binary);
  if (!out_file.is_open()) {
    std::cout << "Не удалось открыть файл " << dst_path << '\n';
    return false;
  }

  for (std::size_t block_len = 1; block_len <= data.size(); ++block_len) {
    for (std::size_t idx = 0; idx < block_len; ++idx) {
      out_file.write(reinterpret_cast<const char*>(&data[idx]),
                     sizeof(data[idx]));
    }
  }
  out_file.close();
  return true;
}

void FileProcessor::RunFirstTask(const std::string& src_path,
                                 const std::string& dst_path) {
  if (src_path.empty() || dst_path.empty()) {
    std::cout << "Имя файла не может быть пустым\n";
    return;
  }
  std::vector<int> data;
  if (!ReadBinNumbers(src_path, data)) {
    return;
  }
  if (data.empty()) {
    std::cout << "Исходный файл пуст\n";
    return;
  }
  if (!SaveGrowingBlocks(dst_path, data)) {
    return;
  }
  ShowBinFile(src_path);
  ShowBinFile(dst_path);
  std::cout << "Исходных чисел: " << data.size() << '\n';
  std::cout << "Новый бинарный файл: " << dst_path << '\n';
}
