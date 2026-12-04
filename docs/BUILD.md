# Build — Visual Studio 2022

1. Install Visual Studio 2022 and select **Desktop development with C++**.
2. Install CMake 3.24+ and vcpkg.
3. Install dependencies:

   ```powershell
   vcpkg install curl:x64-windows nlohmann-json:x64-windows
   ```

4. Configure from the repository root:

   ```powershell
   cmake -S . -B build -A x64 -DCMAKE_TOOLCHAIN_FILE="$env:VCPKG_ROOT/scripts/buildsystems/vcpkg.cmake"
   ```

5. Build:

   ```powershell
   cmake --build build --config Release
   ```

You can also open the repository folder in Visual Studio 2022 via **File → Open → Folder**.
