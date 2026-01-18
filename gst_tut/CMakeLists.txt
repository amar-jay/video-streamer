cmake_minimum_required(VERSION 3.10)
project(GStreamerProject C)

#intellisense
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

find_package(PkgConfig REQUIRED)

# This sets GST_INCLUDE_DIRS, GST_LIBRARIES, and GST_CFLAGS_OTHER
pkg_check_modules(GST REQUIRED gstreamer-1.0)
pkg_check_modules(GLIB2 REQUIRED glib-2.0)

# 3. Create your executable
add_executable(gst_tut src/main.c)

# Manually apply the flags to your executable
target_include_directories(gst_tut PRIVATE ${GST_INCLUDE_DIRS} ${GLIB2_INCLUDE_DIRS})
target_link_libraries(gst_tut PRIVATE ${GST_LIBRARIES} ${GLIB2_LIBRARIES})
target_compile_options(gst_tut PRIVATE ${GST_CFLAGS_OTHER})
