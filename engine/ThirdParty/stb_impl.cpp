/*!
 * @file stb_impl.cpp
 * @author Machillka (machillka2007@gmail.com)
 * @brief stb_image / stb_image_write 的唯一实现翻译单元。
 *
 * `stb` 子模块是 ChikaEngine 中 stb 头文件的唯一来源：tinygltf 通过
 * `TINYGLTF_NO_INCLUDE_STB_IMAGE` / `TINYGLTF_NO_INCLUDE_STB_IMAGE_WRITE`
 * 复用这里的实现，不再编译它自带的 `stb_image.h` 副本。
 * @version 0.1
 * @date 2026-12-08
 *
 * @copyright Copyright (c) 2026
 *
 */

#define STB_IMAGE_IMPLEMENTATION
#define STB_IMAGE_WRITE_IMPLEMENTATION

#include <stb_image.h>
#include <stb_image_write.h>
