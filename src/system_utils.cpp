#include "system_utils.h"

#include <iomanip>
#include <sstream>

namespace system_utils {

std::wstring FormatBytes(unsigned long long bytes) {
  static const wchar_t* kUnits[] = {L"B", L"KB", L"MB", L"GB", L"TB"};
  double size = static_cast<double>(bytes);
  size_t unit_index = 0;

  while (size >= 1024.0 && unit_index < (std::size(kUnits) - 1)) {
    size /= 1024.0;
    ++unit_index;
  }

  std::wostringstream stream;
  stream << std::fixed << std::setprecision(2) << size << L" " << kUnits[unit_index];
  return stream.str();
}

}  // namespace system_utils
