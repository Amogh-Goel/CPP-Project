#pragma once

#include <string>

namespace system_info {

struct DiskSpaceInfo {
  unsigned long long free_bytes_available;
  unsigned long long total_bytes;
  unsigned long long total_free_bytes;
};

bool GetDiskSpace(const std::wstring& root_path, DiskSpaceInfo& info);

}  // namespace system_info
