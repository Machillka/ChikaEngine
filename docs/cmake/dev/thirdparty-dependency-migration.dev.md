# ThirdParty 依赖链现状分析与迁移方案

## Metadata

- Date: 2026-12-08
- Area: Build / CMake / ThirdParty / Tooling / Docs
- Related files:
  - `.gitmodules`
  - `CMakeLists.txt`
  - `engine/CMakeLists.txt`
  - `engine/ThirdParty/CMakeLists.txt`
  - `engine/ThirdParty/imgui.cmake`
  - `engine/cmake/reflection.cmake`
  - `engine/Runtime/*/CMakeLists.txt`
  - `engine/Runtime/Asset/include/ChikaEngine/ShaderCompiler.hpp`
  - `engine/Runtime/Asset/src/ShaderCompiler.cpp`
  - `pyproject.toml`
  - `engine/tools/reflector/pyproject.toml`
  - `.github/workflows/ci.yml`
  - `docs/cmake/dev/cmake-cleanup.md`
- Status: P0 / P1 implemented (2026-12-08), P2 / P3 planned

## Goal

梳理 ChikaEngine 当前第三方依赖链的真实构成与核心痛点，对比主流开源引擎的做法，并制定可分阶段落地、低风险验证的迁移路线，使项目满足“新机器易于配置与构建、克隆轻量、模块边界清晰”的工程目标。

## Context

### 1. 现状盘点（4 层异构依赖）

首先明确：**项目当前已无 `vcpkg` 依赖**。早期根 `CMakeLists.txt` 中的 `VCPKG_ROOT` 工具链配置已在 `docs/cmake/dev/cmake-cleanup.md` 中移除，目前仅在 `engine/ThirdParty/imguizmo/vcpkg-example` 子模块示例中存在无关文件。

当前真正生效的依赖体系由以下 4 层组成：

1. **15 个 Git Submodule + 1 个历史拷贝目录（`engine/ThirdParty/`）**
   - 实测磁盘占用：`.git/modules` 共 **`799.40 MB`**，`engine/ThirdParty/` 工作区约 **`195 MB`**，合计近 **1 GB**。
   - 详细盘点如下：

| 目录 | 来源方式 | 工作区体积 | 当前构建接入状态 | 代码引用情况 | 备注与问题 |
| :--- | :--- | ---: | :--- | :--- | :--- |
| `tinyexr` | submodule | 44.09 MB | 已接入（自写 `STATIC` 目标） | `Asset`（`exr.h`） | MSVC 需 `_Atomic=` 与 `/FI TinyExrMsvcCompat.h` 兼容处理 |
| `vulkan-headers` | submodule | 36.30 MB | **未接入** | 0 处直接接入 | 与系统 `find_package(Vulkan REQUIRED)` 冲突/重复 |
| `jolt` | submodule | 34.20 MB | 已接入（`add_subdirectory`） | `Physics` | 体积大，含完整历史与测试/示例目录 |
| `tinygltf` | submodule | 24.70 MB | 已接入（`INTERFACE`） | `Asset` | 实现在错命名的 `tiny_glfw_impl.cpp` 中，且自带 `stb_image.h` |
| `json` | submodule | 15.51 MB | 已接入（`INTERFACE`） | Core/Asset/Render 等 19 处 | 实际仅用头文件，但拉取了完整测试与文档仓库 |
| `imgui` | submodule | 8.09 MB | 条件接入（`CHIKA_BUILD_EDITOR`） | `Editor` | 使用 `docking` 分支，硬链接 `Vulkan::Vulkan` |
| `SPIRVReflect` | submodule | 7.07 MB | 已接入（`spirv-reflect-static`） | `Asset` | 实际只需要极少核心源文件，仓库含大量测试 `.yaml` |
| `stb` | submodule | 5.00 MB | 已接入（`INTERFACE`） | `Asset` | `stb_image_impl.cpp` 为空，实现混在 `tiny_glfw_impl.cpp` |
| `imguizmo` | submodule | 4.88 MB | **未接入** | 0 处 | 死依赖，未出现在任何 CMake 文件中 |
| `glfw` | submodule | 4.74 MB | 已接入（`add_subdirectory`） | `Platform`/`Editor` | 已关闭示例/测试/文档构建 |
| `VulkanMemoryAllocator` | submodule | 4.00 MB | 已接入（`add_subdirectory`） | `RHI`（`vma_Impl.cpp`） | 当前静态链接 `Vulkan::Vulkan` |
| `pybind11` | submodule + `pyproject.toml` | 3.45 MB | 已接入（`module` + `embed`） | `Scripts` 等 8 处 | 同时在根 `pyproject.toml` 声明，存在重复 |
| `fmt` | submodule | 2.98 MB | 已接入（`add_subdirectory`） | `Core` 等 | 已关闭文档/测试/安装目标 |
| `objloader` | submodule | 2.35 MB | 已接入（`add_subdirectory`） | `Asset` | 仅单头文件级需求 |
| `volk` | submodule | 0.52 MB | **未接入** | 0 处 | 死依赖，本应用于解除 Vulkan SDK 硬依赖 |
| `glad` | 直接入库 | 0.48 MB | **未接入** | 0 处 | 历史 OpenGL 后端残留 |

2. **系统级 Vulkan SDK 与 `glslc`（硬前置）**
   - 编译期：`engine/ThirdParty/CMakeLists.txt` 调用 `find_package(Vulkan REQUIRED)`，强制要求各平台预装 Vulkan SDK / `libvulkan-dev` / `vulkan-loader` + `molten-vk`。
   - 运行与测试期：`ShaderCompiler`（`engine/Runtime/Asset/src/ShaderCompiler.cpp`）通过 `std::system("glslc ...")` 调用外部 `glslc`，因此 `PATH` 必须可用 `glslc`（CI 与 `Chika.AssetPipeline` 测试均依赖它）。

3. **双套 `uv` + Python 环境（配置期与构建期强耦合）**
   - 根 `pyproject.toml` 与 `.python-version` 锁定 Python `>=3.14`；每次 CMake Configure 都会同步执行 `uv sync --locked`（`CMakeLists.txt`）并要求 `Python3::Python`（`Development.Embed`）及 Windows 下的 `python314.dll` 拷贝。
   - `engine/tools/reflector/pyproject.toml` 维护了第二套 `uv.lock`（依赖 `libclang`、`jinja2`、`libcst`），在编译期对每个含 `MCLASS` 的头文件通过 `uv run --project engine/tools/reflector parser.py` 执行 AST 解析。

4. **构建生成器隐式约束**
   - `engine/tools/reflector/parser.py` 依赖构建目录下的 `compile_commands.json`，导致实际被绑定在 Ninja / Makefile 生成器，无法直接使用 Visual Studio / Xcode 多配置生成器。

### 2. 核心痛点总结

1. **仓库体量与网络成本失衡**：15 个 submodule 产生近 1 GB 磁盘占用与脆弱的递归克隆链路，且其中 4 个目录完全未接入。
2. **Vulkan 处于半迁移状态**：拉取了 `volk` 与 `vulkan-headers` 子模块，却未启用，仍强依赖本机 Vulkan SDK，两头付出成本。
3. **`ChikaThirdParty` 巨型 `INTERFACE` 耦合**：11 个 Runtime 模块（含 `ChikaCore`、`ChikaTime`、`ChikaInput`）全部 `PUBLIC` 链接同一个 `ChikaThirdParty`，导致纯 Core 单元测试也被迫传递依赖 Vulkan、GLFW、Jolt 与 Python Embed；同时 `$<TARGET_OBJECTS:ChikaThirdPartyObjects>` 挂在 `INTERFACE` 上不利于多目标链接治理。
4. **Python / `uv` 工具链门槛过高**：`>=3.14` 版本激进、双套 `uv.lock` 重复维护、Configure 强联网同步导致离线或弱网环境配置脆弱。

### 3. 业界开源引擎做法对比

| 方案代表 | 依赖管理方式 | 对 Vulkan / SDK 处理 | 对 ChikaEngine 的适配度 |
| :--- | :--- | :--- | :--- |
| **Godot Engine** | 裁剪最小源码直接入库 `thirdparty/`，不用 submodule | 内置 `vulkan-headers` + `volk`，**无需安装 Vulkan SDK 即可编译** | **高（适合轻量库与 Vulkan 解耦思路）**：开箱体验极佳，但重型库手动升级成本偏高。 |
| **Unreal Engine** | 自托管预编译二进制 + 引导脚本按需下载 | 统一随二进制依赖包分发 | **低**：需要自建 CDN/二进制打包基建，不适合学习型开源项目。 |
| **现代 C++ 混合路线（Piccolo / bgfx / The Forge / 现代 CMake）** | 极小单头文件库直接裁剪入库 + 中大型库用 `CPM.cmake` / `FetchContent`（Release tarball + SHA256 + `CPM_SOURCE_CACHE`） | 标配 `volk` + `Vulkan-Headers` 动态加载；预编译 `.spv` 入库，`glslc` 降级为可选工具 | **最高（推荐主路线）**：彻底告别 800 MB submodule 历史，保持纯 CMake 零额外包管理器门槛。 |
| **包管理器路线（vcpkg Manifest `vcpkg.json` / Conan 2）** | 声明式清单 + `CMakePresets.json` + 二进制缓存 | 由包管理器统一拉取 `vulkan-headers`/`volk`/`vma`/`glfw`/`jolt` 等 | **中（备选演进路线）**：当未来重型 C/C++ 依赖超过 20 个时更具优势；当前对 `tinyexr v3`、`imgui docking` 等非标准分支不够灵活。 |

## Migration Plan

按投入产出比与风险隔离原则，分为 **P0 → P1 → P2 → P3** 四个独立阶段，每个阶段均可单独提交并通过全量构建与 CTest 验收。

### Phase P0：清理死依赖与拆解 `ChikaThirdParty` 耦合

- **目标**：消除历史残留，建立清晰的模块级三方依赖边界。
- **变更清单**：
  1. 移除未接入目录：`engine/ThirdParty/glad`、`engine/ThirdParty/imguizmo`（从 `.gitmodules` 与 git index 清理）。
  2. 清理包装文件：删除空文件 `engine/ThirdParty/stb_image_impl.cpp`；将 `engine/ThirdParty/tiny_glfw_impl.cpp` 更名为 `tinygltf_impl.cpp`（并明确 `stb` 头文件唯一来源，避免与 `tinygltf` 内置 `stb_image.h` 混用）。
  3. 将 `ChikaThirdPartyObjects` 从 `OBJECT` + `INTERFACE` 注入改为独立的 `STATIC` 包装目标（如 `ChikaThirdPartyImpl` 或按库拆分为 `chika_stb`、`chika_tinygltf`、`chika_vma`）。
  4. 拆解 `ChikaThirdParty` 巨型接口，使各 Runtime 模块按需声明 `PRIVATE`/`PUBLIC` 依赖：
     - `ChikaCore`：`fmt::fmt`、`nlohmann_json`
     - `ChikaAsset`：`tinyobjloader`、`tinygltf`、`stb`、`tinyexr::tinyexr`、`spirv-reflect-static`
     - `ChikaPlatform`：`glfw`
     - `ChikaRHI`：Vulkan 目标、`GPUOpen::VulkanMemoryAllocator`
     - `ChikaPhysics`：`Jolt`
     - `ChikaScripts`：`pybind11::embed` / `pybind11::module`
     - `ChikaEditor`：`imgui`（保持仅 Editor 依赖）
- **验收标准**：
  - 全量 `cmake --build` 与既有 CTest 通过；`ChikaObjectPoolTests`、`ChikaJobSystemTests` 等基础测试不再传递链接 Vulkan / Jolt / GLFW / Python。

### Phase P1：启用 `volk` + `Vulkan-Headers`，移除编译期 Vulkan SDK 硬前置

- **目标**：新机器无需安装 Vulkan SDK 即可完成配置、编译和所有非 GPU 单元测试。
- **变更清单**：
  1. 接入 `Vulkan-Headers`（导出 `Vulkan::Headers`）与 `volk`（导出 `volk::volk_headers` / `volk` 静态库），移除 `engine/ThirdParty/CMakeLists.txt` 中的 `find_package(Vulkan REQUIRED)`。
  2. RHI 层（`engine/Runtime/RHI`）改为 `#include <volk.h>`，在 `VulkanRHIDevice` 初始化流程中按标准三段式调用 `volkInitialize()` → `volkLoadInstance()` → `volkLoadDevice()`。
  3. VMA 开启 `VMA_DYNAMIC_VULKAN_FUNCTIONS=1` 且 `VMA_STATIC_VULKAN_FUNCTIONS=0`，通过 `VmaVulkanFunctions` 传入 `vkGetInstanceProcAddr` / `vkGetDeviceProcAddr`。
  4. ImGui Vulkan 后端启用 `IMGUI_IMPL_VULKAN_USE_VOLK`（或使用 `ImGui_ImplVulkan_LoadFunctions` 回调），解除 `engine/ThirdParty/imgui.cmake` 对 `Vulkan::Vulkan` 的静态链接。
  5. `glslc` 降级为可选工具：CMake 使用 `find_program(CHIKA_GLSLC_EXECUTABLE glslc)` 探测并透传能力标记；`Chika.AssetPipeline` 中仅在检测到 `glslc` 时运行实时 Shader 重编断言，其余资源管线测试无 `glslc` 也可通过。
  6. 同步简化 `.github/workflows/ci.yml`：Linux/macOS/Windows 的常规编译与非渲染单测步骤不再强制下载安装完整 LunarG Vulkan SDK（仅在需要跑真实 GPU / Validation Layer Smoke 时启用）。
- **验收标准**：
  - 在未设置 `VULKAN_SDK` 且系统未安装 Vulkan 开发包的环境中，`cmake -S . -B build -G Ninja` 与全量构建、`ctest` 均通过。
  - 在有 Vulkan 驱动与 Validation Layer 的本地环境中，`ChikaEditor` 与 `ChikaGame` 启动、Forward/Deferred 渲染与关闭流程 0 Validation Error。

### Phase P2：替换 Git Submodule（混合裁剪 Vendoring + `CPM.cmake`）并引入 `CMakePresets.json`

- **目标**：消除 800 MB `.git/modules` 克隆负担，实现声明式版本锁定与跨项目源码缓存。
- **变更清单**：
  1. **轻量库直接裁剪入库**（放于 `engine/ThirdParty/vendor/`，总计预计 < 5 MB，保留上游 `LICENSE` 与 `VERSIONS.md` 记录来源版本）：
     - `stb`（仅保留实际使用的 `stb_image.h`、`stb_image_write.h`）
     - `nlohmann/json`（仅保留官方 single-header `json.hpp`）
     - `tinyobjloader`（单头文件）
     - `tinygltf`（核心头文件，显式复用统一 `stb`）
     - `volk`（`volk.h` + `volk.c`）
     - `VulkanMemoryAllocator`（单头文件 `vk_mem_alloc.h`）
     - `SPIRV-Reflect`（仅保留核心 `spirv_reflect.h/.c` + SPIR-V 头文件）
  2. **中大型库迁移到 `CPM.cmake`**（通过 `engine/cmake/CPM.cmake` + 固定 Release Archive URL 与 `URL_HASH SHA256`，支持 `CPM_SOURCE_CACHE` 全局缓存）：
     - `glfw`
     - `fmt`
     - `jolt`（`JoltPhysics`）
     - `pybind11`
     - `vulkan-headers`
     - `tinyexr`（锁定指定 commit tarball，保留当前 C11 最小编译封装；或评估直接裁剪最小 `src/` + `deps/zstd/` 入库）
     - `imgui`（仅在 `CHIKA_BUILD_EDITOR=ON` 时拉取，锁定 `docking` 对应 commit tarball）
  3. 逐步清空 `.gitmodules`，更新 `.github/workflows/ci.yml`（移除 `submodules: recursive`，接入 `CPM_SOURCE_CACHE` CI 缓存）与 `docs/cmake/ref/build-after-pull.md`。
  4. 在仓库根目录新增 `CMakePresets.json`，提供统一的 `debug`、`release`、`game-only` 等跨平台配置预设。
- **验收标准**：
  - 全新 `git clone` 仓库体积显著下降（无需 `--recursive`）。
  - 首次 `cmake --preset debug` 可自动校验 SHA256 并拉取依赖；配置 `CPM_SOURCE_CACHE` 后二次全新构建目录支持完全离线配置。

### Phase P3：收敛 Python 与反射工具链门槛

- **目标**：统一 Python 依赖锁定、降低版本门槛、解耦 Configure 强制联网。
- **变更清单**：
  1. 合并根 `pyproject.toml` 与 `engine/tools/reflector/pyproject.toml`（消除双套 `uv.lock` 与重复的 `pybind11` 声明），将 `requires-python` 评估放宽至更主流版本（如 `>=3.12`）。
  2. 优化根 `CMakeLists.txt` 中的 `uv sync` 策略：支持在 `.venv` 已满足锁文件或显式开启离线参数（如 `CHIKA_UV_OFFLINE=ON`）时避免每次 Configure 触发联网校验。
  3. 评估为脚本层增加 `CHIKA_ENABLE_SCRIPTING` 构建开关，使不关注 Python 脚本的开发者可以进一步轻量化构建。
  4. 记录反射器对 `compile_commands.json` + `libclang` 的生成器限制，后续按需演进为直接由 CMake 传递编译参数文件（response file），解除对 Ninja 生成器的单一绑定。

## Risks and Open Decisions

1. **`tinyexr v3` 归属策略**：`tinyexr` 当前使用了上游尚未稳定发布的 v3 源码布局且需要 MSVC 兼容补丁；在 P2 阶段需确认是按固定 commit tarball 拉取，还是裁剪最小 C 源文件直接 vendor（后者更利于稳定维护 MSVC 兼容）。
2. **`CPM.cmake` vs `vcpkg.json` 长期取舍**：若未来短期内计划引入大量重型二进制/系统依赖（如 `Assimp`、`Freetype`、`OpenAL`/`miniaudio`、`shaderc`、`Slang`），可在 P2 改走 `vcpkg` Manifest Mode + `CMakePresets.json`；若保持当前精简学习型定位，优先采用 P2 推荐的混合裁剪 + `CPM.cmake` 方案。
3. **无驱动 CI 边界**：P1 移除编译期 Vulkan SDK 依赖后，常规 PR CI 负责编译 + CPU/Mock RHI 测试；真实 Vulkan Validation Layer 回归仍需在具备 Vulkan 运行环境的机器或独立手工/自托管 Runner 上执行。

## Verification

- 本次仅新增设计文稿，未修改任何源码或 CMake 配置。
- 已基于当前仓库实测核对 `.gitmodules`、`CMakeLists.txt`、`engine/ThirdParty/CMakeLists.txt`、`.github/workflows/ci.yml`、各模块链接关系与 `.git/modules` 磁盘占用数据。

## Next Steps

1. 确认 P2 的最终取舍（混合裁剪 + `CPM.cmake` 或 `vcpkg` Manifest Mode）以及 `tinyexr v3` 处理方式。
2. 按顺序实施 **P0**（清理死依赖、拆解 `ChikaThirdParty`）并跑通全量测试。
3. 实施 **P1**（接入 `volk` + `vulkan-headers`，可选化 `glslc`），完成无 Vulkan SDK 环境构建验收。
4. 推进 **P2** 与 **P3**，同步更新构建文档与 CI 配置。
