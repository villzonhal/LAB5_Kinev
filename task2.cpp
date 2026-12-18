#include "file_processor.h"

#include <cstddef>
#include <cstdlib>
#include <iostream>
#include <string>
#include <vector>

void FileProcessor::DisplayMatrix(const std::vector<std::vector<int>>& table) {
  for (std::size_t r = 0; r < table.size(); ++r) {
    for (std::size_t c = 0; c < table[r].size(); ++c) {
      std::cout << table[r][c] << '\t';
    }
    std::cout << '\n';
  }
}

bool FileProcessor::LoadSquareMatrix(const std::string& path,
                                     std::vector<std::vector<int>>& table) {
  std::vector<int> data;
  if (!ReadBinNumbers(path, data)) {
    return false;
  }
  std::size_t cursor = 0;
  for (std::size_t r = 0; r < table.size(); ++r) {
    for (std::size_t c = 0; c < table[r].size(); ++c) {
      if (cursor < data.size()) {
        table[r][c] = data[cursor++];
      }
    }
  }
  return true;
}

int FileProcessor::FindZeroNearestRow(
    const std::vector<std::vector<int>>& table, int& nearest_sum) {
  int side = static_cast<int>(table.size());
  int target_row = 0;
  nearest_sum = 0;
  for (int c = 0; c < side; ++c) {
    nearest_sum += table[0][c];
  }
  for (int r = 1; r < side; ++r) {
    int current_sum = 0;
    for (int c = 0; c < side; ++c) {
      current_sum += table[r][c];
    }
    if (std::abs(current_sum) < std::abs(nearest_sum)) {
      target_row = r;
      nearest_sum = current_sum;
    }
  }
  return target_row;
}

void FileProcessor::RunSecondTask(const std::string& path, int side) {
  if (path.empty()) {
    std::cout << "Имя файла не может быть пустым\n";
    return;
  }
  if (side <= 0 || side > 50) {
    std::cout << "Размер матрицы должен быть от 1 до 50\n";
    return;
  }
  std::vector<std::vector<int>> table(side, std::vector<int>(side, 0));
  if (!LoadSquareMatrix(path, table)) {
    return;
  }
  ShowBinFile(path);
  std::cout << "Матрица:\n";
  DisplayMatrix(table);
  int nearest_sum = 0;
  int target_row = FindZeroNearestRow(table, nearest_sum);
  std::cout << "Строка с суммой ближе всего к нулю: " << target_row + 1
            << ", сумма: " << nearest_sum << '\n';
}
