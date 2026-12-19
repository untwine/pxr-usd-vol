configure_file(
    pxr/usdVol/pxr.h.in
    ${CMAKE_CURRENT_BINARY_DIR}/pxr/usdVol/pxr.h
    @ONLY
)

add_library(usdVol
    pxr/usdVol/field3DAsset.cpp
    pxr/usdVol/fieldAsset.cpp
    pxr/usdVol/fieldBase.cpp
    pxr/usdVol/openVDBAsset.cpp
    pxr/usdVol/particleField.cpp
    pxr/usdVol/particleField3DGaussianSplat.cpp
    pxr/usdVol/particleFieldKernelBaseAPI.cpp
    pxr/usdVol/particleFieldKernelConstantSurfletAPI.cpp
    pxr/usdVol/particleFieldKernelGaussianEllipsoidAPI.cpp
    pxr/usdVol/particleFieldKernelGaussianSurfletAPI.cpp
    pxr/usdVol/particleFieldOpacityAttributeAPI.cpp
    pxr/usdVol/particleFieldOrientationAttributeAPI.cpp
    pxr/usdVol/particleFieldPositionAttributeAPI.cpp
    pxr/usdVol/particleFieldPositionBaseAPI.cpp
    pxr/usdVol/particleFieldRadianceBaseAPI.cpp
    pxr/usdVol/particleFieldScaleAttributeAPI.cpp
    pxr/usdVol/particleFieldSphericalHarmonicsAttributeAPI.cpp
    pxr/usdVol/tokens.cpp
    pxr/usdVol/volume.cpp
    pxr/usdVol/volumeFieldAsset.cpp
    pxr/usdVol/volumeFieldBase.cpp
)

target_include_directories(usdVol
    PUBLIC
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}>
        $<BUILD_INTERFACE:${CMAKE_CURRENT_BINARY_DIR}>
        $<INSTALL_INTERFACE:${CMAKE_INSTALL_INCLUDEDIR}>
)

# Compile features can only raise the effective standard, so this can't be
# undercut by a toolchain file that pre-sets CMAKE_CXX_STANDARD lower.
target_compile_features(usdVol PUBLIC cxx_std_17)

target_link_libraries(usdVol
    PUBLIC
        pxr::tf
        pxr::usd
        pxr::usdGeom
)

if(SKBUILD AND APPLE)
    set_target_properties(usdVol PROPERTIES INSTALL_RPATH "@loader_path")
elseif(SKBUILD AND NOT WIN32)
    set_target_properties(usdVol PROPERTIES INSTALL_RPATH "$ORIGIN")
elseif(NOT WIN32)
    set_target_properties(usdVol PROPERTIES INSTALL_RPATH_USE_LINK_PATH TRUE)
endif()

if(BUILD_PYTHON_BINDINGS)
    target_sources(usdVol
        PRIVATE
            pxr/usdVol/moduleDeps.cpp
    )

    target_link_libraries(usdVol
        PUBLIC
            pxr::boost-python
    )

    add_subdirectory(python)
endif()

if (ENABLE_PRECOMPILED_HEADERS)
    target_precompile_headers(usdVol
        PRIVATE
            pxr/usdVol/pch.h
    )
endif()

if(MSVC)
    target_compile_options(usdVol PRIVATE /bigobj)
endif()

set_target_properties(usdVol
    PROPERTIES
        POSITION_INDEPENDENT_CODE ON
        OUTPUT_NAME "PxrUsdVol"
)

target_compile_definitions(usdVol
    PRIVATE
        USDVOL_EXPORTS=1
        MFB_PACKAGE_MODULE=UsdVol
        MFB_PACKAGE_NAME=usdVol
        MFB_ALT_PACKAGE_NAME=usdVol
)

if(SKBUILD)
    set(_lib_prefix "../../.libs/")
    set(_build_dir "../pluginfo/usdVol/resources")
else()
    set(_lib_prefix "../../")
    set(_build_dir "usd/usdVol/resources")
endif()

set(PLUG_INFO_LIBRARY_PATH "${_lib_prefix}$<TARGET_FILE_NAME:usdVol>")
configure_file(pxr/usdVol/plugInfo.json plugInfo.json @ONLY)

file(
    GENERATE
    OUTPUT "$<TARGET_FILE_DIR:usdVol>/usd/usdVol/resources/plugInfo_$<CONFIG>.json"
    INPUT "${CMAKE_CURRENT_BINARY_DIR}/plugInfo.json"
)

# The schema registry reads generatedSchema.usda next to plugInfo.json.
add_custom_command(TARGET usdVol POST_BUILD
    COMMAND "${CMAKE_COMMAND}" -E copy_if_different
        "${CMAKE_CURRENT_SOURCE_DIR}/pxr/usdVol/generatedSchema.usda"
        "$<TARGET_FILE_DIR:usdVol>/usd/usdVol/resources/generatedSchema.usda"
)

install(
    FILES "$<TARGET_FILE_DIR:usdVol>/usd/usdVol/resources/plugInfo_$<CONFIG>.json"
    DESTINATION "${CMAKE_INSTALL_LIBDIR}/${_build_dir}"
    RENAME plugInfo.json
)

install(
    FILES pxr/usdVol/generatedSchema.usda
    DESTINATION "${CMAKE_INSTALL_LIBDIR}/${_build_dir}"
)

install(
    FILES pxr/usdVol/schema.usda
    DESTINATION "${CMAKE_INSTALL_LIBDIR}/${_build_dir}/usdVol"
)

target_sources(usdVol
    PUBLIC
        FILE_SET public_headers
        TYPE HEADERS
        BASE_DIRS
            ${CMAKE_CURRENT_SOURCE_DIR}
            ${CMAKE_CURRENT_BINARY_DIR}
        FILES
            ${CMAKE_CURRENT_BINARY_DIR}/pxr/usdVol/pxr.h
            pxr/usdVol/api.h
            pxr/usdVol/field3DAsset.h
            pxr/usdVol/fieldAsset.h
            pxr/usdVol/fieldBase.h
            pxr/usdVol/openVDBAsset.h
            pxr/usdVol/particleField.h
            pxr/usdVol/particleField3DGaussianSplat.h
            pxr/usdVol/particleFieldKernelBaseAPI.h
            pxr/usdVol/particleFieldKernelConstantSurfletAPI.h
            pxr/usdVol/particleFieldKernelGaussianEllipsoidAPI.h
            pxr/usdVol/particleFieldKernelGaussianSurfletAPI.h
            pxr/usdVol/particleFieldOpacityAttributeAPI.h
            pxr/usdVol/particleFieldOrientationAttributeAPI.h
            pxr/usdVol/particleFieldPositionAttributeAPI.h
            pxr/usdVol/particleFieldPositionBaseAPI.h
            pxr/usdVol/particleFieldRadianceBaseAPI.h
            pxr/usdVol/particleFieldScaleAttributeAPI.h
            pxr/usdVol/particleFieldSphericalHarmonicsAttributeAPI.h
            pxr/usdVol/tokens.h
            pxr/usdVol/volume.h
            pxr/usdVol/volumeFieldAsset.h
            pxr/usdVol/volumeFieldBase.h
)

install(
    TARGETS usdVol EXPORT ${PROJECT_NAME}
    FILE_SET public_headers
    RUNTIME DESTINATION ${CMAKE_INSTALL_LIBDIR}
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    ARCHIVE DESTINATION ${CMAKE_INSTALL_LIBDIR}
)

install(EXPORT ${PROJECT_NAME}
    FILE pxr-usd-vol-targets.cmake
    NAMESPACE pxr::
    DESTINATION ${CMAKE_INSTALL_DATAROOTDIR}/cmake/pxr-usd-vol
)
