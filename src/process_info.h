#pragma once

#include <string>
#include <vector>

namespace system_info {

struct ProcessInfo {
  std::wstring name;
  unsigned long pid;
};

std::vector<ProcessInfo> EnumerateProcesses();

}  // namespace system_info
