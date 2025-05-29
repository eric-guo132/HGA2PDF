cmake_minimum_required(VERSION 3.20)
project(HGA2PDF LANGUAGES CXX)

set(CMAKE_MFC_FLAG 2)

# 手动添加 MFC 路径
if(MSVC)
    get_filename_component(MSVC_TOOLSET_PATH "${CMAKE_CXX_COMPILER}" DIRECTORY)
    get_filename_component(MSVC_ROOT "${MSVC_TOOLSET_PATH}/../../.." ABSOLUTE)

    set(MFC_INCLUDE_PATH "${MSVC_ROOT}/atlmfc/include")
    set(MFC_LIB_PATH "${MSVC_ROOT}/atlmfc/lib/x64")

    include_directories(${MFC_INCLUDE_PATH})
    link_directories(${MFC_LIB_PATH})

    # 显式设置给 .rc 文件
    set_source_files_properties(src/HGA2PDF.rc PROPERTIES COMPILE_FLAGS "/I\"${MFC_INCLUDE_PATH}\"")

    # 或全局设置
    # set(CMAKE_RC_FLAGS "${CMAKE_RC_FLAGS} /I\"${MFC_INCLUDE_PATH}\"")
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

# 链接基本库
target_link_libraries(HGA2PDF PRIVATE
    user32 gdi32 ole32 oleaut32 uuid shell32 comctl32 comdlg32
)

target_compile_features(HGA2PDF PRIVATE cxx_std_17)
