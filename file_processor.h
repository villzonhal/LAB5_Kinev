#ifndef FILE_PROCESSOR_H_
#define FILE_PROCESSOR_H_

#include <string>
#include <vector>

class FileProcessor {
 public:
  static int GetIntInRange(const std::string& message, int min_limit,
                           int max_limit);
  static double GetDoubleInRange(const std::string& message, double min_limit,
                                 double max_limit);
  static std::string GetFileName(const std::string& message);
  static std::string GetExistingFileName(const std::string& message);
  static void GetMinMaxRange(int abs_limit, int& min_limit, int& max_limit);

  static bool CreateRandomBinFile(const std::string& path, int amount,
                                  int min_limit, int max_limit);
  static void ShowBinFile(const std::string& path);
  static void ShowTxtFile(const std::string& path);
  static bool CreateToysBinFile(const std::string& path);
  static bool CreateColumnTxtFile(const std::string& path, int amount,
                                  int min_limit, int max_limit);
  static bool CreateMatrixTxtFile(const std::string& path, int line_count,
                                  int col_count, int min_limit, int max_limit);

  static void RunFirstTask(const std::string& src_path,
                           const std::string& dst_path);
  static void RunSecondTask(const std::string& path, int side);
  static void RunThirdTask(const std::string& path);
  static void RunFourthTask(const std::string& path);
  static void RunFifthTask(const std::string& path);
  static void RunSixthTask(const std::string& src_path,
                           const std::string& dst_path);

 private:
  static int MakeRandomInt(int min_limit, int max_limit);
  static bool ReadBinNumbers(const std::string& path, std::vector<int>& data);
  static bool SaveGrowingBlocks(const std::string& dst_path,
                                const std::vector<int>& data);
  static bool LoadSquareMatrix(const std::string& path,
                               std::vector<std::vector<int>>& table);
  static int FindZeroNearestRow(const std::vector<std::vector<int>>& table,
                                int& nearest_sum);
  static void DisplayMatrix(const std::vector<std::vector<int>>& table);
  static bool FilterToysForAges(const std::string& path,
                                std::vector<std::string>& titles);
  static bool GetMinAndMax(const std::string& path, int& min_num, int& max_num);
  static bool CountOddValues(const std::string& path, int& odd_count);
  static bool SaveLineSizes(const std::string& src_path,
                            const std::string& dst_path, int& total_lines);
};

#endif  // FILE_PROCESSOR_H_
