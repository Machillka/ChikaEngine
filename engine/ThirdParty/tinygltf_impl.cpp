/*!
 * @file tinygltf_impl.cpp
 * @author Machillka (machillka2007@gmail.com)
 * @brief tinygltf 的唯一实现翻译单元（由 tiny_glfw_impl.cpp 更名而来）。
 *
 * tinygltf 默认会包含它自带的 `stb_image.h` / `stb_image_write.h`。这里用
 * `TINYGLTF_NO_INCLUDE_STB_IMAGE*` 关闭内置头文件，改为复用 `chika_stb`
 * 提供的同一份 stb 实现，避免项目内同时存在两个 stb_image.h 版本。
 * @version 0.1
 * @date 2026-12-08
 *
 * @copyright Copyright (c) 2026
 *
 */

// 只引入 stb 声明；实现由 chika_stb（stb_impl.cpp）提供。
#include <stb_image.h>
#include <stb_image_write.h>

#define TINYGLTF_NO_INCLUDE_STB_IMAGE
#define TINYGLTF_NO_INCLUDE_STB_IMAGE_WRITE
#define TINYGLTF_IMPLEMENTATION

#include <tiny_gltf.h>
