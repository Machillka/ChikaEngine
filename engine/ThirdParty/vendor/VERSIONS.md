# Vendored Third-Party Libraries

Lightweight header-only or single-translation-unit libraries are vendored directly under `engine/ThirdParty/vendor/` with minimal source files and upstream licenses preserved.

| Library | Upstream Repository | Pinned Commit / Version | License | Included Files |
| :--- | :--- | :--- | :--- | :--- |
| `stb` | `https://github.com/nothings/stb` | `f1c79c02822848a9bed4315b12c8c8f3761e1296` | MIT / Public Domain | `stb_image.h`, `stb_image_write.h` |
| `json` | `https://github.com/nlohmann/json` | `5ed07097faa6c50199c4a3b66e5ed37d4fbfccc2` (v3.11.2+) | MIT | `include/nlohmann/json.hpp` |
| `objloader` | `https://github.com/tinyobjloader/tinyobjloader` | `d56555b026c1c7cec0f93f3ec7f1de2ff005c5ad` (v2.0.0rc10+) | MIT | `tiny_obj_loader.h`, `tiny_obj_loader.cc` |
| `tinygltf` | `https://github.com/syoyo/tinygltf` | `d8f3bd93f7bdcb7304017f4354d58f1ab85a5578` | MIT | `tiny_gltf.h`, `json.hpp` (reuses `chika_stb` for stb_image) |
| `volk` | `https://github.com/zeux/volk` | `87f4f07894d9fa44667031d2906dcf32c47b137c` (vulkan-sdk-1.4.341.0+) | MIT | `volk.h`, `volk.c` |
| `VulkanMemoryAllocator` | `https://github.com/GPUOpen-LibrariesAndSDKs/VulkanMemoryAllocator` | `b3cbbb43ea3a506dffe10759e205a41c27c35ae2` (v2.1.0+) | MIT | `include/vk_mem_alloc.h` |
| `SPIRVReflect` | `https://github.com/KhronosGroup/SPIRV-Reflect` | `c90b7b781cdcff63cf1b409ffc7ca0a714e0425e` (vulkan-sdk-1.4.350.0) | Apache-2.0 | `spirv_reflect.h`, `spirv_reflect.c`, `include/spirv/unified1/spirv.h` |
