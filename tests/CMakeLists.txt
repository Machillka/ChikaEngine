add_executable(ChikaCoreBoundaryTests
    unit/CoreBoundaryTests.cpp
)
target_link_libraries(ChikaCoreBoundaryTests PRIVATE ChikaFramework)

add_executable(ChikaObjectPoolTests
    unit/ObjectPoolTests.cpp
)
target_link_libraries(ChikaObjectPoolTests PRIVATE ChikaCore)

add_executable(ChikaPhysicsContractTests
    unit/PhysicsContractTests.cpp
)
target_compile_definitions(ChikaPhysicsContractTests PRIVATE CHIKA_PROJECT_ROOT_DIR="${PROJECT_ROOT_DIR}")
target_link_libraries(ChikaPhysicsContractTests PRIVATE ChikaPhysics)

add_executable(ChikaPhysicsLifecycleTests
    integration/PhysicsLifecycleTests.cpp
)
target_link_libraries(ChikaPhysicsLifecycleTests PRIVATE ChikaEngine)

add_executable(ChikaPhysicsContactTests
    integration/PhysicsContactTests.cpp
)
target_link_libraries(ChikaPhysicsContactTests PRIVATE ChikaPhysics)

add_executable(ChikaPhysicsBroadcastTests
    integration/PhysicsBroadcastTests.cpp
)
target_compile_definitions(ChikaPhysicsBroadcastTests PRIVATE CHIKA_PROJECT_ROOT_DIR="${PROJECT_ROOT_DIR}")
target_link_libraries(ChikaPhysicsBroadcastTests PRIVATE ChikaEngine)

add_executable(ChikaScriptsTests
    unit/ScriptsSystemTests.cpp
)
target_compile_definitions(ChikaScriptsTests PRIVATE CHIKA_PROJECT_ROOT_DIR="${PROJECT_ROOT_DIR}")
target_link_libraries(ChikaScriptsTests PRIVATE ChikaEngine)

add_executable(ChikaColliderAuthoringTests
    integration/ColliderAuthoringTests.cpp
)
target_link_libraries(ChikaColliderAuthoringTests PRIVATE ChikaEngine)

add_executable(ChikaPhysicsMotionTests
    integration/PhysicsMotionTests.cpp
)
target_link_libraries(ChikaPhysicsMotionTests PRIVATE ChikaEngine)

add_executable(ChikaSceneIntegrationTests
    integration/SceneIntegrationTests.cpp
)
target_link_libraries(ChikaSceneIntegrationTests PRIVATE ChikaEngine)

add_executable(ChikaAssetPipelineTests
    integration/AssetPipelineTests.cpp
)
target_link_libraries(ChikaAssetPipelineTests PRIVATE ChikaAsset)
# The live shader recompile assertions only run when glslc is available.
if(CHIKA_GLSLC_EXECUTABLE)
    target_compile_definitions(ChikaAssetPipelineTests PRIVATE CHIKA_HAS_GLSLC=1)
endif()

add_executable(ChikaTextureLoaderTests
    unit/TextureLoaderTests.cpp
)
# TextureLoaderTests writes EXR fixtures directly through the tinyexr API.
target_link_libraries(ChikaTextureLoaderTests PRIVATE ChikaAsset tinyexr::tinyexr)

add_executable(ChikaMeshLoaderTests
    unit/MeshLoaderTests.cpp
)
target_link_libraries(ChikaMeshLoaderTests PRIVATE ChikaAsset)

add_executable(ChikaAnimationLoaderTests
    unit/AnimationLoaderTests.cpp
)
target_link_libraries(ChikaAnimationLoaderTests PRIVATE ChikaAsset)

add_executable(ChikaAnimationHierarchyTests
    unit/AnimationHierarchyTests.cpp
)
target_include_directories(ChikaAnimationHierarchyTests PRIVATE ${PROJECT_ROOT_DIR}/engine/Runtime/Framework/src)
target_link_libraries(ChikaAnimationHierarchyTests PRIVATE ChikaFramework)

add_executable(ChikaEnvironmentProjectionTests
    unit/EnvironmentProjectionTests.cpp
)
target_link_libraries(ChikaEnvironmentProjectionTests PRIVATE ChikaAsset)

add_executable(ChikaAssetJobIntegrationTests
    integration/AssetJobIntegrationTests.cpp
)
target_link_libraries(ChikaAssetJobIntegrationTests PRIVATE ChikaAsset ChikaJobs ChikaProfiler)

add_executable(ChikaRenderBaselineTests
    unit/RenderBaselineTests.cpp
)
target_link_libraries(ChikaRenderBaselineTests PRIVATE ChikaRender)

add_executable(ChikaVulkanSwapchainSyncTests
    unit/VulkanSwapchainSyncTests.cpp
)
target_include_directories(ChikaVulkanSwapchainSyncTests PRIVATE ${PROJECT_ROOT_DIR}/engine/Runtime/RHI/src)
target_link_libraries(ChikaVulkanSwapchainSyncTests PRIVATE ChikaRHI)

add_executable(ChikaRenderPhase3Tests
    unit/RenderPhase3Tests.cpp
)
target_link_libraries(ChikaRenderPhase3Tests PRIVATE ChikaRender ChikaJobs)

add_executable(ChikaRenderPhase4Tests
    unit/RenderPhase4Tests.cpp
)
target_link_libraries(ChikaRenderPhase4Tests PRIVATE ChikaRender)

add_executable(ChikaEnvironmentResourceTests
    unit/EnvironmentResourceTests.cpp
)
# Writes EXR fixtures directly through the tinyexr API.
target_link_libraries(ChikaEnvironmentResourceTests PRIVATE ChikaRender tinyexr::tinyexr)

add_executable(ChikaRenderGraphSkyboxPassTests
    unit/RenderGraphSkyboxPassTests.cpp
)
target_link_libraries(ChikaRenderGraphSkyboxPassTests PRIVATE ChikaRender)

add_executable(ChikaMaterialParameterTests
    unit/MaterialParameterTests.cpp
)
target_link_libraries(ChikaMaterialParameterTests PRIVATE ChikaRender)

add_executable(ChikaShaderInterfaceTests
    unit/ShaderInterfaceTests.cpp
)
target_link_libraries(ChikaShaderInterfaceTests PRIVATE ChikaAsset)

add_executable(ChikaProjectDescriptorTests
    unit/ProjectDescriptorTests.cpp
)
target_link_libraries(ChikaProjectDescriptorTests PRIVATE ChikaProject)

add_executable(ChikaProfilerTests
    unit/ProfilerTests.cpp
    unit/ProfilerDisabledMacroTests.cpp
)
target_link_libraries(ChikaProfilerTests PRIVATE ChikaProfiler nlohmann_json)

add_executable(ChikaProfilerTimelineModelTests
    unit/ProfilerTimelineModelTests.cpp
    ${PROJECT_ROOT_DIR}/engine/Editor/src/ProfilerTimelineModel.cpp
)
target_include_directories(ChikaProfilerTimelineModelTests PRIVATE ${PROJECT_ROOT_DIR}/engine/Editor/include)
target_link_libraries(ChikaProfilerTimelineModelTests PRIVATE ChikaProfiler)

add_executable(ChikaHierarchyActionTests
    unit/HierarchyActionTests.cpp
    ${PROJECT_ROOT_DIR}/engine/Editor/src/HierarchyActions.cpp
)
target_include_directories(ChikaHierarchyActionTests PRIVATE ${PROJECT_ROOT_DIR}/engine/Editor/include)
target_link_libraries(ChikaHierarchyActionTests PRIVATE ChikaEngine)

add_executable(ChikaJobSystemTests
    unit/JobSystemTests.cpp
)
target_link_libraries(ChikaJobSystemTests PRIVATE ChikaJobs)

add_executable(ChikaJobStressTests
    stress/JobStealingStressTests.cpp
)
target_link_libraries(ChikaJobStressTests PRIVATE ChikaJobs)

if(CHIKA_BUILD_BENCHMARKS)
    add_executable(ChikaBenchmarkTests
        unit/BenchmarkTests.cpp
    )
    target_link_libraries(ChikaBenchmarkTests PRIVATE ChikaBenchmarkCore)
endif()

add_test(NAME Chika.CoreBoundary COMMAND ChikaCoreBoundaryTests)
add_test(NAME Chika.ObjectPool COMMAND ChikaObjectPoolTests)
add_test(NAME Chika.PhysicsContract COMMAND ChikaPhysicsContractTests)
add_test(NAME Chika.PhysicsLifecycle COMMAND ChikaPhysicsLifecycleTests)
add_test(NAME Chika.PhysicsContact COMMAND ChikaPhysicsContactTests)
add_test(NAME Chika.PhysicsBroadcast COMMAND ChikaPhysicsBroadcastTests)
add_test(NAME Chika.Scripts COMMAND ChikaScriptsTests)
add_test(NAME Chika.ColliderAuthoring COMMAND ChikaColliderAuthoringTests)
add_test(NAME Chika.PhysicsMotion COMMAND ChikaPhysicsMotionTests)
add_test(NAME Chika.SceneIntegration COMMAND ChikaSceneIntegrationTests)
add_test(NAME Chika.AssetPipeline COMMAND ChikaAssetPipelineTests)
add_test(NAME Chika.TextureLoader COMMAND ChikaTextureLoaderTests)
add_test(NAME Chika.MeshLoader COMMAND ChikaMeshLoaderTests)
add_test(NAME Chika.AnimationLoader COMMAND ChikaAnimationLoaderTests)
add_test(NAME Chika.AnimationHierarchy COMMAND ChikaAnimationHierarchyTests)
add_test(NAME Chika.EnvironmentProjection COMMAND ChikaEnvironmentProjectionTests)
add_test(NAME Chika.AssetJobs COMMAND ChikaAssetJobIntegrationTests)
add_test(NAME Chika.RenderBaseline COMMAND ChikaRenderBaselineTests)
add_test(NAME Chika.VulkanSwapchainSync COMMAND ChikaVulkanSwapchainSyncTests)
add_test(NAME Chika.RenderPhase3 COMMAND ChikaRenderPhase3Tests)
add_test(NAME Chika.RenderPhase4 COMMAND ChikaRenderPhase4Tests)
add_test(NAME Chika.EnvironmentResource COMMAND ChikaEnvironmentResourceTests)
add_test(NAME Chika.RenderGraphSkyboxPass COMMAND ChikaRenderGraphSkyboxPassTests)
add_test(NAME Chika.MaterialParameter COMMAND ChikaMaterialParameterTests)
add_test(NAME Chika.ShaderInterface COMMAND ChikaShaderInterfaceTests)
add_test(NAME Chika.ProjectDescriptor COMMAND ChikaProjectDescriptorTests)
add_test(NAME Chika.Profiler COMMAND ChikaProfilerTests)
add_test(NAME Chika.ProfilerTimelineModel COMMAND ChikaProfilerTimelineModelTests)
add_test(NAME Chika.HierarchyAction COMMAND ChikaHierarchyActionTests)
add_test(NAME Chika.JobSystem COMMAND ChikaJobSystemTests)
add_test(NAME Chika.JobSystem.IdleWake COMMAND ChikaJobSystemTests idle-wake)
add_test(NAME Chika.JobSystem.ShutdownCancel COMMAND ChikaJobSystemTests shutdown-cancel)
add_test(NAME Chika.JobSystem.ShutdownDrain COMMAND ChikaJobSystemTests shutdown-drain)
add_test(NAME Chika.JobSystem.ShutdownRace COMMAND ChikaJobSystemTests shutdown-race)
add_test(NAME Chika.JobStress COMMAND ChikaJobStressTests)
set_tests_properties(Chika.JobSystem Chika.JobSystem.IdleWake Chika.JobSystem.ShutdownCancel Chika.JobSystem.ShutdownDrain Chika.JobSystem.ShutdownRace PROPERTIES TIMEOUT 10)
set_tests_properties(Chika.JobStress PROPERTIES LABELS "stress" TIMEOUT 120)
if(CHIKA_BUILD_BENCHMARKS)
    add_test(NAME Chika.Benchmark COMMAND ChikaBenchmarkTests)
endif()
add_test(
    NAME Chika.RuntimeBoundary
    COMMAND ${CMAKE_COMMAND}
        -DPROJECT_ROOT_DIR=${PROJECT_ROOT_DIR}
        -P ${CMAKE_CURRENT_SOURCE_DIR}/cmake/RuntimeBoundaryCheck.cmake
)

set_tests_properties(Chika.CoreBoundary Chika.ObjectPool Chika.PhysicsContract Chika.PhysicsLifecycle Chika.PhysicsBroadcast Chika.Scripts Chika.ColliderAuthoring Chika.PhysicsMotion Chika.SceneIntegration Chika.AssetPipeline Chika.TextureLoader Chika.MeshLoader Chika.AnimationLoader Chika.AnimationHierarchy Chika.EnvironmentProjection Chika.AssetJobs Chika.RenderBaseline Chika.VulkanSwapchainSync Chika.RenderPhase3 Chika.RenderPhase4 Chika.EnvironmentResource Chika.RenderGraphSkyboxPass Chika.MaterialParameter Chika.ShaderInterface Chika.ProjectDescriptor Chika.Profiler Chika.ProfilerTimelineModel Chika.HierarchyAction Chika.JobSystem Chika.JobSystem.IdleWake Chika.JobSystem.ShutdownCancel Chika.JobSystem.ShutdownDrain Chika.JobSystem.ShutdownRace Chika.RuntimeBoundary PROPERTIES
    WORKING_DIRECTORY "${PROJECT_ROOT_DIR}"
)
set_tests_properties(Chika.PhysicsContract Chika.PhysicsLifecycle Chika.PhysicsContact Chika.PhysicsBroadcast Chika.ColliderAuthoring Chika.PhysicsMotion PROPERTIES LABELS "physics")
set_tests_properties(Chika.PhysicsBroadcast PROPERTIES ENVIRONMENT "PYTHONDONTWRITEBYTECODE=1")
set_tests_properties(Chika.Scripts PROPERTIES ENVIRONMENT "PYTHONHOME=/invalid/chika-python-home;PYTHONPATH=/invalid/chika-python-path;PYTHONDONTWRITEBYTECODE=1")
if(CHIKA_BUILD_BENCHMARKS)
    set_tests_properties(Chika.Benchmark PROPERTIES WORKING_DIRECTORY "${PROJECT_ROOT_DIR}")
endif()

if(CHIKA_BUILD_GAME AND CHIKA_ENABLE_RUNTIME_SMOKE_TESTS)
    add_test(NAME Chika.GameSmoke COMMAND ChikaGame --smoke-frames 3)
    set_tests_properties(Chika.GameSmoke PROPERTIES
        WORKING_DIRECTORY "${PROJECT_ROOT_DIR}"
        LABELS "smoke"
        TIMEOUT 30
    )
endif()
