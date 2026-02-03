#include <windows.h>

#include <iomanip>
#include <iostream>
#include <string>

#include "disk_info.h"
#include "memory_info.h"
#include "process_info.h"
#include "system_utils.h"

int wmain(int argc, wchar_t* argv[]) {
  std::wcout << L"Windows System Utility (CLI)" << std::endl;
  std::wcout << L"----------------------------------------" << std::endl;

  std::wstring drive = L"C:\\";
  if (argc > 1 && argv[1] != nullptr) {
    drive = argv[1];
    if (drive.back() != L'\\') {
      drive.push_back(L'\\');
    }
  }

  system_info::DiskSpaceInfo disk_info = {};
  if (system_info::GetDiskSpace(drive, disk_info)) {
    std::wcout << L"Disk Space (" << drive << L")" << std::endl;
    std::wcout << L"  Total: "
               << system_utils::FormatBytes(disk_info.total_bytes) << std::endl;
    std::wcout << L"  Free:  "
               << system_utils::FormatBytes(disk_info.total_free_bytes) << std::endl;
    std::wcout << L"  Free Available: "
               << system_utils::FormatBytes(disk_info.free_bytes_available) << std::endl;
  } else {
    std::wcout << L"Disk Space (" << drive << L"): Unable to query." << std::endl;
  }

  system_info::MemoryStatusInfo memory_info = {};
  if (system_info::GetMemoryStatus(memory_info)) {
    std::wcout << std::endl << L"Memory Status" << std::endl;
    std::wcout << L"  Load: " << memory_info.memory_load_percent << L"%"
               << std::endl;
    std::wcout << L"  Total Physical: "
               << system_utils::FormatBytes(memory_info.total_physical) << std::endl;
    std::wcout << L"  Available Physical: "
               << system_utils::FormatBytes(memory_info.avail_physical) << std::endl;
    std::wcout << L"  Total Page File: "
               << system_utils::FormatBytes(memory_info.total_page_file) << std::endl;
    std::wcout << L"  Available Page File: "
               << system_utils::FormatBytes(memory_info.avail_page_file) << std::endl;
    std::wcout << L"  Total Virtual: "
               << system_utils::FormatBytes(memory_info.total_virtual) << std::endl;
    std::wcout << L"  Available Virtual: "
               << system_utils::FormatBytes(memory_info.avail_virtual) << std::endl;
  } else {
    std::wcout << L"Memory Status: Unable to query." << std::endl;
  }

  std::wcout << std::endl << L"Running Processes" << std::endl;
  std::wcout << L"  PID       Name" << std::endl;
  std::wcout << L"  --------  ------------------------------" << std::endl;

  auto processes = system_info::EnumerateProcesses();
  for (const auto& process : processes) {
    std::wcout << L"  " << std::setw(8) << process.pid << L"  " << process.name
               << std::endl;
  }

  std::wcout << std::endl << L"Total processes: " << processes.size() << std::endl;
  return 0;
}
