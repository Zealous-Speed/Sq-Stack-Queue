# Sq

CMake 工坊生成的 C17 控制台项目。在已配置 C 编译器的终端，从项目根目录运行：

```powershell
cmake -S . -B build -DCMAKE_BUILD_TYPE=Debug
cmake --build build --config Debug
.\bin\Debug\app.exe
```

头文件放在 include，源文件放在 src，数据文件放在 data。添加源文件后，将其路径加入 CMakeLists.txt 的 add_executable 列表。

