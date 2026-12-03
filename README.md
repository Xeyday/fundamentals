# Xeyday.Fundamentals

Fundamental types, constants, target environment detection, intrinsics, compiler abstractions and CMake support.

## CMake targets

The library is distributed as source files. No standalone static or shared library is produced.

| Target | Availability |
| --- | --- |
| `xeyday::fundamentals` | Headers and, when enabled, the C++20 named module |
| `xeyday::fundamentals::headers` | Always |
| `xeyday::fundamentals::module` | When `XEYDAY_FUNDAMENTALS_ENABLE_CXX20_MODULE` is enabled |

Named module support is opt-in (`OFF` by default). Enable it before adding the project, or pass `-DXEYDAY_FUNDAMENTALS_ENABLE_CXX20_MODULE=ON` to CMake. The consuming toolchain and generator must support C++20 named modules.

Use the headers target to avoid the module's C++20 requirement. Use the module target to import `xeyday.fundamentals`. The module exports the C++ entities from `xeyday_types.hpp`; preprocessor macros still require explicit header inclusion. The module target builds the BMI and any compiler-generated object code when needed.

Keep configuration-dependent definitions (such as `XEYDAY_PATH_BUFFER_SIZE` and the UTF-8 character type) consistent between a named module and its consumers when mixing headers and imports.

