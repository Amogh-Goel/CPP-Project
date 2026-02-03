#include "disk_info.h"

#include <windows.h>

namespace system_info {

bool GetDiskSpace(const std::wstring& root_path, DiskSpaceInfo& info) {
  ULARGE_INTEGER free_bytes_available = {};
  ULARGE_INTEGER total_bytes = {};
  ULARGE_INTEGER total_free_bytes = {};

  if (!GetDiskFreeSpaceExW(root_path.c_str(), &free_bytes_available, &total_bytes,
                           &total_free_bytes)) {
    return false;
  }

  info.free_bytes_available = free_bytes_available.QuadPart;
  info.total_bytes = total_bytes.QuadPart;
  info.total_free_bytes = total_free_bytes.QuadPart;
  return true;
}

}  // namespace system_info
