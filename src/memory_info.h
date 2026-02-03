#pragma once

namespace system_info {

struct MemoryStatusInfo {
  unsigned long long total_physical;
  unsigned long long avail_physical;
  unsigned long long total_page_file;
  unsigned long long avail_page_file;
  unsigned long long total_virtual;
  unsigned long long avail_virtual;
  unsigned long memory_load_percent;
};

bool GetMemoryStatus(MemoryStatusInfo& info);

}  // namespace system_info
