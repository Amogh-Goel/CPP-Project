#define NOMINMAX

#include <windows.h>

#include <algorithm>
#include <string>
#include <vector>

#include "disk_info.h"
#include "memory_info.h"
#include "process_info.h"
#include "system_utils.h"

namespace {

constexpr wchar_t kWindowClassName[] = L"SystemUtilityWindow";
constexpr UINT_PTR kRefreshTimerId = 1;
constexpr UINT kRefreshIntervalMs = 5000;

std::wstring BuildStatusText() {
  std::wstring output = L"Windows System Utility (GUI)\r\n";
  output += L"----------------------------------------\r\n";

  system_info::DiskSpaceInfo disk_info = {};
  if (system_info::GetDiskSpace(L"C:\\", disk_info)) {
    output += L"Disk Space (C:\\)\r\n";
    output += L"  Total: " + system_utils::FormatBytes(disk_info.total_bytes) + L"\r\n";
    output += L"  Free:  " + system_utils::FormatBytes(disk_info.total_free_bytes) +
              L"\r\n";
    output += L"  Free Available: " +
              system_utils::FormatBytes(disk_info.free_bytes_available) + L"\r\n";
  } else {
    output += L"Disk Space (C:\\): Unable to query.\r\n";
  }

  system_info::MemoryStatusInfo memory_info = {};
  if (system_info::GetMemoryStatus(memory_info)) {
    output += L"\r\nMemory Status\r\n";
    output += L"  Load: " + std::to_wstring(memory_info.memory_load_percent) +
              L"%\r\n";
    output += L"  Total Physical: " +
              system_utils::FormatBytes(memory_info.total_physical) + L"\r\n";
    output += L"  Available Physical: " +
              system_utils::FormatBytes(memory_info.avail_physical) + L"\r\n";
    output += L"  Total Page File: " +
              system_utils::FormatBytes(memory_info.total_page_file) + L"\r\n";
    output += L"  Available Page File: " +
              system_utils::FormatBytes(memory_info.avail_page_file) + L"\r\n";
    output += L"  Total Virtual: " +
              system_utils::FormatBytes(memory_info.total_virtual) + L"\r\n";
    output += L"  Available Virtual: " +
              system_utils::FormatBytes(memory_info.avail_virtual) + L"\r\n";
  } else {
    output += L"\r\nMemory Status: Unable to query.\r\n";
  }

  auto processes = system_info::EnumerateProcesses();
  output += L"\r\nRunning Processes: " + std::to_wstring(processes.size()) +
            L"\r\n";

  size_t max_preview = std::min<size_t>(processes.size(), 10);
  for (size_t i = 0; i < max_preview; ++i) {
    output += L"  ";
    output += std::to_wstring(processes[i].pid);
    output += L"  ";
    output += processes[i].name;
    output += L"\r\n";
  }

  if (processes.size() > max_preview) {
    output += L"  ...\r\n";
  }

  return output;
}

LRESULT CALLBACK WindowProc(HWND hwnd, UINT message, WPARAM wparam,
                            LPARAM lparam) {
  static std::wstring status_text;

  switch (message) {
    case WM_CREATE:
      status_text = BuildStatusText();
      SetTimer(hwnd, kRefreshTimerId, kRefreshIntervalMs, nullptr);
      return 0;
    case WM_TIMER:
      if (wparam == kRefreshTimerId) {
        status_text = BuildStatusText();
        InvalidateRect(hwnd, nullptr, TRUE);
      }
      return 0;
    case WM_PAINT: {
      PAINTSTRUCT ps = {};
      HDC hdc = BeginPaint(hwnd, &ps);
      RECT rect = {};
      GetClientRect(hwnd, &rect);
      DrawTextW(hdc, status_text.c_str(),
                static_cast<int>(status_text.size()), &rect,
                DT_LEFT | DT_TOP | DT_NOPREFIX);
      EndPaint(hwnd, &ps);
      return 0;
    }
    case WM_DESTROY:
      KillTimer(hwnd, kRefreshTimerId);
      PostQuitMessage(0);
      return 0;
    default:
      return DefWindowProcW(hwnd, message, wparam, lparam);
  }
}

}  // namespace

int WINAPI wWinMain(HINSTANCE instance, HINSTANCE, PWSTR, int command_show) {
  WNDCLASSW wc = {};
  wc.lpfnWndProc = WindowProc;
  wc.hInstance = instance;
  wc.lpszClassName = kWindowClassName;
  wc.hCursor = LoadCursorW(nullptr, IDC_ARROW);

  if (!RegisterClassW(&wc)) {
    return 0;
  }

  HWND hwnd = CreateWindowExW(0, kWindowClassName,
                              L"Windows System Utility", WS_OVERLAPPEDWINDOW,
                              CW_USEDEFAULT, CW_USEDEFAULT, 640, 520, nullptr,
                              nullptr, instance, nullptr);
  if (!hwnd) {
    return 0;
  }

  ShowWindow(hwnd, command_show);

  MSG msg = {};
  while (GetMessageW(&msg, nullptr, 0, 0)) {
    TranslateMessage(&msg);
    DispatchMessageW(&msg);
  }

  return static_cast<int>(msg.wParam);
}
