cmake_minimum_required(VERSION 3.20)
project(HGA2PDF LANGUAGES CXX)
set(CMAKE_MFC_FLAG 2)

# 检测目标架构
if(CMAKE_SIZEOF_VOID_P EQUAL 8)
    set(TARGET_ARCH "x64")
    set(LIB_SUFFIX "64")
elseif(CMAKE_SIZEOF_VOID_P EQUAL 4)
    set(TARGET_ARCH "x86")
    set(LIB_SUFFIX "")
else()
    message(FATAL_ERROR "Unsupported architecture")
endif()

message(STATUS "Target architecture: ${TARGET_ARCH}")

# 手动添加 MFC 路径
if(MSVC)
    get_filename_component(MSVC_TOOLSET_PATH "${CMAKE_CXX_COMPILER}" DIRECTORY)
    get_filename_component(MSVC_ROOT "${MSVC_TOOLSET_PATH}/../../.." ABSOLUTE)
    set(MFC_INCLUDE_PATH "${MSVC_ROOT}/atlmfc/include")
    
    # 根据架构选择MFC库路径
    if(TARGET_ARCH STREQUAL "x64")
        set(MFC_LIB_PATH "${MSVC_ROOT}/atlmfc/lib/x64")
    else()
        set(MFC_LIB_PATH "${MSVC_ROOT}/atlmfc/lib/x86")
    endif()
    
    include_directories(${MFC_INCLUDE_PATH})
    link_directories(${MFC_LIB_PATH})
    
    # 显式设置给 .rc 文件
    set_source_files_properties(src/HGA2PDF.rc PROPERTIES COMPILE_FLAGS "/I\"${MFC_INCLUDE_PATH}\"")
endif()

# 添加头文件搜索路径
include_directories(${CMAKE_SOURCE_DIR}/3rd/libxl/include_cpp)
include_directories(${CMAKE_SOURCE_DIR}/3rd/pdf/include)

# 根据架构添加不同的库搜索路径
if(TARGET_ARCH STREQUAL "x64")
    # 64位库路径
    link_directories(${CMAKE_SOURCE_DIR}/3rd/libxl/lib64)
    link_directories(${CMAKE_SOURCE_DIR}/3rd/pdf/lib64)
    set(LIBXL_LIB_DIR "${CMAKE_SOURCE_DIR}/3rd/libxl/lib64")
    set(PDF_LIB_DIR "${CMAKE_SOURCE_DIR}/3rd/pdf/lib64")
    set(LIBXL_DLL_DIR "${CMAKE_SOURCE_DIR}/3rd/libxl/bin64")
    set(PDF_DLL_DIR "${CMAKE_SOURCE_DIR}/3rd/pdf/bin64")
else()
    # 32位库路径
    link_directories(${CMAKE_SOURCE_DIR}/3rd/libxl/lib32)
    link_directories(${CMAKE_SOURCE_DIR}/3rd/pdf/lib32)
    set(LIBXL_LIB_DIR "${CMAKE_SOURCE_DIR}/3rd/libxl/lib32")
    set(PDF_LIB_DIR "${CMAKE_SOURCE_DIR}/3rd/pdf/lib32")
    set(LIBXL_DLL_DIR "${CMAKE_SOURCE_DIR}/3rd/libxl/bin32")
    set(PDF_DLL_DIR "${CMAKE_SOURCE_DIR}/3rd/pdf/bin32")
endif()

# 加载源码文件
file(GLOB_RECURSE SRC_FILES
    src/*.cpp
    src/*.h
    src/*.ico
    src/*.rc2
)
file(GLOB RESOURCE_FILES src/*.rc)
file(GLOB RC_FILES src/*.rc)

# 为所有.rc文件设置编译标志
foreach(rc_file ${RC_FILES})
    set_source_files_properties(${rc_file} PROPERTIES COMPILE_FLAGS "/I\"${MFC_INCLUDE_PATH}\"")
endforeach()

# 加入所有源码（含.rc）
add_executable(HGA2PDF WIN32 ${SRC_FILES} ${RESOURCE_FILES})

# 设置宏定义
target_compile_definitions(HGA2PDF PRIVATE 
    WIN32
    _WINDOWS
    UNICODE 
    _UNICODE 
    _AFXDLL
)

# 设置预编译头
target_precompile_headers(HGA2PDF PRIVATE src/pch.h)
target_sources(HGA2PDF PRIVATE src/pch.cpp)

# 设置 Windows 子系统
set_target_properties(HGA2PDF PROPERTIES
    WIN32_EXECUTABLE TRUE
    LINK_FLAGS "/SUBSYSTEM:WINDOWS /ENTRY:wWinMainCRTStartup"
)


target_link_libraries(HGA2PDF PRIVATE
    user32 gdi32 ole32 oleaut32 uuid shell32 comctl32 comdlg32
)

# 根据架构添加不同的第三方库
if(TARGET_ARCH STREQUAL "x64")
    # 64位架构的库
    target_link_libraries(HGA2PDF PRIVATE
        libxl
        hpdf
  
    )
else()
    # 32位架构的库
    target_link_libraries(HGA2PDF PRIVATE
        libxl
        libhpdf

    )
endif()


target_compile_features(HGA2PDF PRIVATE cxx_std_17)

# 根据架构拷贝相应的 DLL 到运行目录
add_custom_command(TARGET HGA2PDF POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_if_different
            ${LIBXL_DLL_DIR}/libxl.dll
            $<TARGET_FILE_DIR:HGA2PDF>
)



if(TARGET_ARCH STREQUAL "x64")
    add_custom_command(TARGET HGA2PDF POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_if_different
                ${PDF_DLL_DIR}/hpdf.dll
                $<TARGET_FILE_DIR:HGA2PDF>
    )

    add_custom_command(TARGET HGA2PDF POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_if_different
            ${PDF_DLL_DIR}/zlibd.dll
            $<TARGET_FILE_DIR:HGA2PDF>
    )

 
    add_custom_command(TARGET HGA2PDF POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_if_different
                ${PDF_DLL_DIR}/libpng16d.dll
                $<TARGET_FILE_DIR:HGA2PDF>
    )
else()
    add_custom_command(TARGET HGA2PDF POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_if_different
            ${PDF_DLL_DIR}/libhpdf.dll
            $<TARGET_FILE_DIR:HGA2PDF>
    )
        add_custom_command(TARGET HGA2PDF POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_if_different
            ${PDF_DLL_DIR}/zlib.dll
            $<TARGET_FILE_DIR:HGA2PDF>
    )
    add_custom_command(TARGET HGA2PDF POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_if_different
                ${PDF_DLL_DIR}/libpng13.dll
                $<TARGET_FILE_DIR:HGA2PDF>
    )
endif()


# 输出构建信息
message(STATUS "Building for: ${TARGET_ARCH}")
message(STATUS "LibXL library directory: ${LIBXL_LIB_DIR}")
message(STATUS "PDF library directory: ${PDF_LIB_DIR}")
message(STATUS "LibXL DLL directory: ${LIBXL_DLL_DIR}")
message(STATUS "PDF DLL directory: ${PDF_DLL_DIR}")
message(STATUS "MFC library directory: ${MFC_LIB_PATH}")