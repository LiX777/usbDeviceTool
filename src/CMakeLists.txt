#设置工程包含当前目录，非必须
set(CMAKE_INCLUDE_CURRENT_DIR ON)
#include_directories(${CMAKE_CURRENT_SOURCE_DIR})



# 查找libusb

set(LIBUSB_ROOT "${CMAKE_SOURCE_DIR}/third_party")
set(LIBUSB_INCLUDE_DIR "${LIBUSB_ROOT}/include")
set(LIBUSB_LIBRARY "${LIBUSB_ROOT}/VS2017/MS64/static/libusb-1.0.lib")
#find_path(LIBUSB_INCLUDE_DIR libusb-1.0/libusb.h)
#find_library(LIBUSB_LIBRARY NAMES usb-1.0 libusb-1.0)

if(LIBUSB_INCLUDE_DIR AND LIBUSB_LIBRARY)
    message(STATUS "Found libusb: ${LIBUSB_LIBRARY}")
    set(LIBUSB_LIBRARIES ${LIBUSB_LIBRARY})
    set(LIBUSB_INCLUDE_DIRS ${LIBUSB_INCLUDE_DIR})
else()
    message(FATAL_ERROR "libusb not found! Please install libusb library.")
endif()

# 只收集源文件，不收集生成的文件
file(GLOB CURRENT_HEADERS ./*.h ./*.hpp)
file(GLOB CURRENT_SRCS ./*.cpp)
file(GLOB CURRENT_RC ./*.rc ./*.rcc ./*.qrc)
file(GLOB CURRENT_UI ./*.ui)  # 只收集 .ui 文件，不收集生成的 ui_*.h
#qt5_wrap_u i(WRAP_FILES ${CURRENT_UI})
# 创建源文件组
source_group("Header Files" FILES ${CURRENT_HEADERS})
source_group("Source Files" FILES ${CURRENT_SRCS})
source_group("Resource Files" FILES ${CURRENT_RC})
source_group("UI Files" FILES ${CURRENT_UI}) #${WRAP_FILES}#)


# 对生成的文件进行分组
source_group("Generated\\MOC" REGULAR_EXPRESSION "moc_.*\\.cpp$")
source_group("Generated\\UIC" REGULAR_EXPRESSION "autouic_.*")
source_group("Generated\\Resources" REGULAR_EXPRESSION ".*/qrc_[^/]*\\.cpp$")
source_group("Generated" REGULAR_EXPRESSION ".*autogen.*")



# 创建可执行文件
add_executable(USBProtocolAnalyzer WIN32 ${CURRENT_HEADERS} ${CURRENT_SRCS} ${CURRENT_UI} ${CURRENT_RC} 
)
# 链接库
target_link_libraries(USBProtocolAnalyzer 
    ${QT_LIBS}
    ${LIBUSB_LIBRARIES}
)

# 包含目录
target_include_directories(USBProtocolAnalyzer PRIVATE
    ${LIBUSB_INCLUDE_DIRS}
)

# 在Windows上设置子系统（避免显示控制台窗口）
if(WIN32)
    set_target_properties(USBProtocolAnalyzer PROPERTIES
        WIN32_EXECUTABLE TRUE
    )
endif()