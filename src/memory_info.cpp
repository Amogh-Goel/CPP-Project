#include "memory_info.h"

#include <windows.h>

namespace system_info {

bool GetMemoryStatus(MemoryStatusInfo& info) {
  MEMORYSTATUSEX status = {};
  status.dwLength = sizeof(status);

  if (!GlobalMemoryStatusEx(&status)) {
    return false;
  }

  info.total_physical = status.ullTotalPhys;
  info.avail_physical = status.ullAvailPhys;
  info.total_page_file = status.ullTotalPageFile;
  info.avail_page_file = status.ullAvailPageFile;
  info.total_virtual = status.ullTotalVirtual;
  info.avail_virtual = status.ullAvailVirtual;
  info.memory_load_percent = status.dwMemoryLoad;
  return true;
}

}  // namespace system_info
