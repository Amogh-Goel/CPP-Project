# CPP-Project

Windows System Utility showcasing Win32 API usage for process enumeration, disk
space monitoring, and memory status reporting. Includes both a CLI and a basic
GUI application, each built with C++17 and Unicode-aware Win32 APIs.

## Features
- Process enumeration via ToolHelp32 snapshot APIs.
- Disk space monitoring via `GetDiskFreeSpaceExW`.
- Memory status retrieval via `GlobalMemoryStatusEx`.
- CLI utility for formatted system output.
- Win32 GUI application with a message loop and periodic refresh.

## Project Structure
```
src/
  cli_main.cpp        # Console entry point (wmain)
  gui_main.cpp        # GUI entry point (wWinMain)
  process_info.*      # Process enumeration
  disk_info.*         # Disk space info
  memory_info.*       # Memory status info
  system_utils.*      # Formatting helpers
```

## Build (Visual Studio, Windows x64)
1. Create a new empty Visual Studio solution and add the `src/` files to the
   project.
2. For the CLI build:
   - Set Subsystem to **Console (/SUBSYSTEM:CONSOLE)**.
   - Set the entry point to `wmain`.
3. For the GUI build:
   - Set Subsystem to **Windows (/SUBSYSTEM:WINDOWS)**.
   - Set the entry point to `wWinMain`.
4. Ensure **C++ Language Standard** is set to **C++17**.

You can also create two separate projects in the same solution (one console,
one Windows GUI) that share the common source files.
