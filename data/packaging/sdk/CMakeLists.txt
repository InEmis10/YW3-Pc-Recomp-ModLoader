cmake_minimum_required(VERSION 3.20)
project(Yw3Mods C CXX)

# Kit de développement des mods de Yo-kai Watch 3 PC (YW3ModLoader).
#
#   mods/<nom>/      un mod par dossier : tous ses .c / .cpp (sous-dossiers compris) -> mod.dll
#                    + info.json, apparences.txt, placements.json, gui/, romfs/, include/, loose/, textures/, patches/, images/ (copiés par « deploy »)
#   include/         l'API : #include "yw3mod.h"
#
# Cibles : mod_<nom> (compile un mod), deploy (copie tous les mods dans le jeu).
# Après avoir ajouté un mod, un fichier ou un dossier de données : recharge le projet CMake.
#
# Compilateur : MinGW-w64 x64 (MSYS2 UCRT64, par ex.) ou clang. Le jeu est en 64 bits.

if(NOT CMAKE_SIZEOF_VOID_P EQUAL 8)
    message(FATAL_ERROR "Compilateur 32 bits (${CMAKE_C_COMPILER}) : il faut une chaîne de compilation x64.")
endif()

set(CMAKE_C_STANDARD 17)
set(CMAKE_CXX_STANDARD 20)

# Dossier du jeu (celui qui contient Engine.exe), pour « deploy ».
# Dans CLion : Settings > Build > CMake > CMake options : -DYW3_GAME_DIR="D:/Jeux/YKW3-PC"
set(YW3_GAME_DIR "" CACHE PATH "Dossier de Yo-kai Watch 3 PC (contient Engine.exe)")

if(MINGW)
    # pas de libgcc / libstdc++ en DLL : le mod.dll doit marcher seul chez les joueurs
    add_link_options(-static-libgcc -static-libstdc++ -static)
endif()
add_compile_options(-Wall)

set(DEPLOY_MODS)
set(MOD_TARGETS)
file(GLOB MOD_DIRS LIST_DIRECTORIES true CONFIGURE_DEPENDS ${CMAKE_SOURCE_DIR}/mods/*)
foreach(mod_dir ${MOD_DIRS})
    if(NOT IS_DIRECTORY ${mod_dir})
        continue()
    endif()
    get_filename_component(mod ${mod_dir} NAME)
    set(dst ${YW3_GAME_DIR}/Data/mods/yw3/${mod})
    list(APPEND DEPLOY_MODS COMMAND ${CMAKE_COMMAND} -E make_directory ${dst})

    file(GLOB_RECURSE mod_code CONFIGURE_DEPENDS ${mod_dir}/*.c ${mod_dir}/*.cpp)
    if(mod_code) # sinon : mod de données seulement, rien à compiler
        file(GLOB_RECURSE mod_headers CONFIGURE_DEPENDS ${mod_dir}/*.h ${mod_dir}/*.hpp)
        add_library(mod_${mod} SHARED ${mod_code} ${mod_headers})
        target_include_directories(mod_${mod} PRIVATE ${CMAKE_SOURCE_DIR}/include ${mod_dir})
        set_target_properties(mod_${mod} PROPERTIES
            PREFIX "" OUTPUT_NAME "mod"
            RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/mods/${mod}
            LIBRARY_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/mods/${mod}
            ARCHIVE_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/lib/${mod})
        list(APPEND DEPLOY_MODS COMMAND ${CMAKE_COMMAND} -E copy $<TARGET_FILE:mod_${mod}> ${dst})
        list(APPEND MOD_TARGETS mod_${mod})
    endif()

    foreach(part gui romfs include loose textures patches images)
        if(IS_DIRECTORY ${mod_dir}/${part})
            list(APPEND DEPLOY_MODS COMMAND ${CMAKE_COMMAND} -E copy_directory ${mod_dir}/${part} ${dst}/${part})
        endif()
    endforeach()
    foreach(file info.json apparences.txt placements.json)
        if(EXISTS ${mod_dir}/${file})
            list(APPEND DEPLOY_MODS COMMAND ${CMAKE_COMMAND} -E copy ${mod_dir}/${file} ${dst})
        endif()
    endforeach()
endforeach()

if(YW3_GAME_DIR AND EXISTS ${YW3_GAME_DIR}/Engine.exe)
    add_custom_target(deploy ${DEPLOY_MODS}
        DEPENDS ${MOD_TARGETS}
        COMMENT "Copie des mods vers ${YW3_GAME_DIR}/Data/mods/yw3")
else()
    add_custom_target(deploy
        COMMAND ${CMAKE_COMMAND} -E echo "YW3_GAME_DIR n'est pas le dossier du jeu (pas d'Engine.exe) : voir CMakeLists.txt"
        COMMAND ${CMAKE_COMMAND} -E false)
endif()
