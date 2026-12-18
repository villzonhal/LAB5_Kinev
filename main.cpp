#include <clocale>
#include <cstdlib>
#include <ctime>
#include <iostream>
#include <string>

#include "file_processor.h"

int main() {
  std::setlocale(LC_ALL, "");
  std::system("chcp 1251 > nul");
  std::srand(static_cast<unsigned int>(std::time(nullptr)));

  int menu_item = -1;
  while (menu_item != 0) {
    std::cout << "\nМЕНЮ\n"
              << "1. Префиксы бинарного файла\n"
              << "2. Строка матрицы с суммой ближе к нулю\n"
              << "3. Игрушки для 4 и 10 лет\n"
              << "4. Произведение минимума и максимума\n"
              << "5. Количество нечётных чисел\n"
              << "6. Длины строк текста\n"
              << "0. Выход\n";

    menu_item = FileProcessor::GetIntInRange("Выберите задание: ", 0, 6);

    switch (menu_item) {
      case 1: {
        std::string src_path =
            FileProcessor::GetFileName("Имя исходного бинарного файла: ");
        if (src_path.empty()) {
          break;
        }
        std::string dst_path =
            FileProcessor::GetFileName("Имя нового бинарного файла: ");
        if (dst_path.empty()) {
          break;
        }
        int amount =
            FileProcessor::GetIntInRange("Количество чисел (1-100): ", 1, 100);
        int min_limit = 0;
        int max_limit = 0;
        FileProcessor::GetMinMaxRange(5000, min_limit, max_limit);

        if (FileProcessor::CreateRandomBinFile(
            src_path, amount, min_limit, max_limit)) {
          FileProcessor::RunFirstTask(src_path, dst_path);
        }
        break;
      }
      case 2: {
        std::string path =
            FileProcessor::GetFileName("Имя бинарного файла матрицы: ");
        if (path.empty()) {
          break;
        }
        int amount =
            FileProcessor::GetIntInRange("Количество чисел (1-100): ", 1, 100);
        int min_limit = 0;
        int max_limit = 0;
        FileProcessor::GetMinMaxRange(5000, min_limit, max_limit);
        int side =
            FileProcessor::GetIntInRange("Размер матрицы (1-50): ", 1, 50);
        if (amount > side * side) {
          std::cout << "Количество чисел превышает размер матрицы\n";
          amount = FileProcessor::GetIntInRange(
              "Введите количество чисел повторно: ", 1, side * side);
        }
        if (FileProcessor::CreateRandomBinFile(
            path, amount, min_limit, max_limit)) {
          FileProcessor::RunSecondTask(path, side);
        }
        break;
      }
      case 3: {
        std::string path =
            FileProcessor::GetFileName("Имя бинарного файла игрушек: ");
        if (path.empty()) {
          break;
        }
        if (FileProcessor::CreateToysBinFile(path)) {
          FileProcessor::RunThirdTask(path);
        }
        break;
      }
      case 4: {
        std::string path =
            FileProcessor::GetFileName("Имя текстового файла с числами: ");
        if (path.empty()) {
          break;
        }
        int amount =
            FileProcessor::GetIntInRange("Количество чисел (1-100): ", 1, 100);
        int min_limit = 0;
        int max_limit = 0;
        FileProcessor::GetMinMaxRange(5000, min_limit, max_limit);

        if (FileProcessor::CreateColumnTxtFile(
            path, amount, min_limit, max_limit)) {
          FileProcessor::RunFourthTask(path);
        }
        break;
      }
      case 5: {
        std::string path =
            FileProcessor::GetFileName("Имя текстового файла таблицы: ");
        if (path.empty()) {
          break;
        }
        int line_count =
            FileProcessor::GetIntInRange("Количество строк (1-50): ", 1, 50);
        int col_count =
            FileProcessor::GetIntInRange("Чисел в строке (1-50): ", 1, 50);
        int min_limit = 0;
        int max_limit = 0;
        FileProcessor::GetMinMaxRange(5000, min_limit, max_limit);

        if (FileProcessor::CreateMatrixTxtFile(
            path, line_count, col_count, min_limit, max_limit)) {
          FileProcessor::RunFifthTask(path);
        }
        break;
      }
      case 6: {
        std::string src_path = FileProcessor::GetExistingFileName(
            "Имя существующего текстового файла (0 для отмены): ");
        if (!src_path.empty()) {
          std::string dst_path = FileProcessor::GetFileName(
              "Имя выходного файла для длин строк: ");
          if (dst_path.empty()) {
            break;
          }
          FileProcessor::RunSixthTask(src_path, dst_path);
        }
        break;
      }
      case 0:
        std::cout << "Выход\n";
        break;
      default:
        std::cerr << "Ошибка: неизвестное задание\n";
        break;
    }
  }
  return 0;
}
