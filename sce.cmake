# Included by Flycast's CMakeLists.txt (CMAKE_PROJECT_flycast_INCLUDE)

set(SCE ON)

# The compiler does not link with OpenMP by itself for the consoles
find_library(OpenMP_omp_LIBRARY omp REQUIRED)
foreach(lang C CXX)
    set(OpenMP_${lang}_FLAGS -fopenmp)
    set(OpenMP_${lang}_LIB_NAMES omp)
endforeach()

find_package(PkgConfig REQUIRED)
pkg_check_modules(EGL REQUIRED egl)

# SDL2main has main(), which calls the SDL_main() of sce_main.cpp, which calls
# Flycast's own. SDL would otherwise rename that one too.
set_source_files_properties(core/linux-dist/main.cpp PROPERTIES
    COMPILE_DEFINITIONS "main=flycast_main;SDL_MAIN_HANDLED")

# Three functions are in sce_vmem.cpp instead
set_source_files_properties(core/linux/posix_vmem.cpp PROPERTIES
    COMPILE_DEFINITIONS "mmap=sce_mmap;reset_mem=posix_reset_mem;ondemand_page=posix_ondemand_page")

# When the target is there. build.sh puts sce_sys/ in the source directory.
function(sce_add_pkg)
    target_sources(flycast PRIVATE
        ${CMAKE_CURRENT_FUNCTION_LIST_DIR}/sce_main.cpp
        ${CMAKE_CURRENT_FUNCTION_LIST_DIR}/sce_vmem.cpp)

    # Flycast asks the computer that builds it for the page size
    get_target_property(definitions flycast COMPILE_DEFINITIONS)
    list(FILTER definitions EXCLUDE REGEX "^PAGE_SIZE=")
    list(APPEND definitions PAGE_SIZE=16384)
    set_target_properties(flycast PROPERTIES COMPILE_DEFINITIONS "${definitions}")

    set(package flycast
        TITLE "Flycast"
        # Settings, saves and states (MiB)
        DOWNLOAD_DATA_SIZE 1024
        ASSETS sce_sys
        MODULES libEGL.so.1 libGL.so.1 libgallium-${EGL_VERSION}.so libvulkan.so.1
    )
    if(ORBIS)
        orbis_add_pkg(${package}
            TITLE_ID FLYH00001
            VERSION 02.71
            # 0x2 | 0x10000 (7 CPU mode) | 0x800000 (PS4 Pro mode)
            ATTRIBUTE 8454146
        )
    else()
        prospero_add_pkg(${package}
            TITLE_ID FLYH50001
            VERSION 02.007.001
        )
    endif()
endfunction()
cmake_language(DEFER CALL sce_add_pkg)
