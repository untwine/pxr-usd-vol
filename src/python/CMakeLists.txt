add_library(pyUsdVol SHARED
    module.cpp
    wrapField3DAsset.cpp
    wrapFieldAsset.cpp
    wrapFieldBase.cpp
    wrapOpenVDBAsset.cpp
    wrapParticleField.cpp
    wrapParticleField3DGaussianSplat.cpp
    wrapParticleFieldKernelBaseAPI.cpp
    wrapParticleFieldKernelConstantSurfletAPI.cpp
    wrapParticleFieldKernelGaussianEllipsoidAPI.cpp
    wrapParticleFieldKernelGaussianSurfletAPI.cpp
    wrapParticleFieldOpacityAttributeAPI.cpp
    wrapParticleFieldOrientationAttributeAPI.cpp
    wrapParticleFieldPositionAttributeAPI.cpp
    wrapParticleFieldPositionBaseAPI.cpp
    wrapParticleFieldRadianceBaseAPI.cpp
    wrapParticleFieldScaleAttributeAPI.cpp
    wrapParticleFieldSphericalHarmonicsAttributeAPI.cpp
    wrapTokens.cpp
    wrapVolume.cpp
    wrapVolumeFieldAsset.cpp
    wrapVolumeFieldBase.cpp
)

set_target_properties(pyUsdVol
    PROPERTIES
        PREFIX ""
        OUTPUT_NAME _usdVol
        RUNTIME_OUTPUT_DIRECTORY "$<CONFIG>/pxr/UsdVol"
        LIBRARY_OUTPUT_DIRECTORY "$<CONFIG>/pxr/UsdVol"
        ARCHIVE_OUTPUT_DIRECTORY "$<CONFIG>/pxr/UsdVol"
        POSITION_INDEPENDENT_CODE ON
)

target_include_directories(pyUsdVol
    PUBLIC
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}>
        $<INSTALL_INTERFACE:${CMAKE_INSTALL_INCLUDEDIR}>
)

target_link_libraries(pyUsdVol
    PUBLIC
        usdVol
        pxr::boost-python
)

if(NOT WIN32)
    set(_rpath_prefix "$ORIGIN")
    if(APPLE)
        set(_rpath_prefix "@loader_path")
    endif()

    if(SKBUILD)
        set(_pyUsdVol_rpath "${_rpath_prefix}/../.libs")
    else()
        file(RELATIVE_PATH _pyUsdVol_libdir_rel
            "${CMAKE_INSTALL_PREFIX}/${CMAKE_INSTALL_PYTHON_LIBDIR}/pxr/UsdVol"
            "${CMAKE_INSTALL_PREFIX}/${CMAKE_INSTALL_LIBDIR}"
        )
        set(_pyUsdVol_rpath "${_rpath_prefix}/${_pyUsdVol_libdir_rel}")
    endif()

    set_target_properties(pyUsdVol PROPERTIES INSTALL_RPATH "${_pyUsdVol_rpath}")
    if(NOT SKBUILD)
        set_target_properties(pyUsdVol PROPERTIES INSTALL_RPATH_USE_LINK_PATH TRUE)
    endif()
endif()

if(WIN32)
    set_target_properties(pyUsdVol PROPERTIES SUFFIX ".pyd")
elseif(APPLE)
    set_target_properties(pyUsdVol PROPERTIES SUFFIX ".so")
endif()

if(MSVC)
    target_compile_options(pyUsdVol PRIVATE /bigobj)
endif()

target_compile_definitions(
    pyUsdVol
    PRIVATE
        BOOST_BIND_GLOBAL_PLACEHOLDERS
        BOOST_PYTHON_NO_PY_SIGNATURES
        MFB_PACKAGE_MODULE=UsdVol
        MFB_PACKAGE_NAME=usdVol
        MFB_ALT_PACKAGE_NAME=usdVol
)

file(
    GENERATE
    OUTPUT "$<TARGET_FILE_DIR:pyUsdVol>/__init__.py"
    INPUT "__init__.py"
)

install(
    TARGETS pyUsdVol EXPORT ${PROJECT_NAME}
    LIBRARY DESTINATION ${CMAKE_INSTALL_PYTHON_LIBDIR}/pxr/UsdVol
    RUNTIME DESTINATION ${CMAKE_INSTALL_PYTHON_LIBDIR}/pxr/UsdVol
)
install(
    FILES __init__.py
    DESTINATION ${CMAKE_INSTALL_PYTHON_LIBDIR}/pxr/UsdVol
)
