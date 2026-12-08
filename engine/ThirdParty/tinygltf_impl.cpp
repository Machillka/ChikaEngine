/*!
 * @file tinygltf_impl.cpp
 * @author Machillka (machillka2007@gmail.com)
 * @brief Single translation unit for tinygltf implementation (renamed from tiny_glfw_impl.cpp).
 *
 * Disables tinygltf's bundled stb_image headers via TINYGLTF_NO_INCLUDE_STB_IMAGE*
 * and reuses the single stb implementation provided by chika_stb.
 * @version 0.1
 * @date 2026-12-08
 *
 * @copyright Copyright (c) 2026
 *
 */

// Include stb declarations only; implementation lives in chika_stb (stb_impl.cpp).
#include <stb_image.h>
#include <stb_image_write.h>

#define TINYGLTF_NO_INCLUDE_STB_IMAGE
#define TINYGLTF_NO_INCLUDE_STB_IMAGE_WRITE
#define TINYGLTF_IMPLEMENTATION

#include <tiny_gltf.h>
