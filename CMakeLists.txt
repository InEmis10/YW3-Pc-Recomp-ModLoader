cmake_minimum_required(VERSION 3.20)
project(Yw3ModLoader VERSION 0.0.3 LANGUAGES C CXX) # VERSION : nom du zip de la cible "release"

# Organisation en modules (aucun fichier à lister ici, tout est trouvé automatiquement) :
#
#   sdk/include/        API des mods : yw3mod.h + contrat Clockwork (recomp.h, recomp_module.h)
#   common/             code partagé par launcher et loader (logger) : include/ + src/
#   third_party/minhook détours x64 pour api->hook (lié au loader seulement)
#   third_party/SDL3    en-têtes SDL 3.5.2 pour la surcouche du loader (pas de liaison)
#   launcher/           YW3Mods.exe         include/ = ses en-têtes, src/ = son code
#   loader/             yw3_modloader.dll   include/ = ses en-têtes, src/ = son code
#   mods/<nom>/         mods/<nom>/mod.dll  (tous ses .c/.cpp/.h, dans des sous-dossiers ou non)
#
# Dans chaque module, #include "fichier.h" suffit : include/ et src/ sont dans le chemin de recherche.
# Les mods ne voient que sdk/include : ils joignent le chargeur par Yw3Api (api->log, api->hook...),
# jamais par ses en-têtes.
# Après avoir ajouté ou supprimé un fichier : Tools > CMake > Reload CMake Project.

# Le jeu (Engine.exe et yw3_eur_fr.dll) est en x64 : tout doit l'être aussi.
if(NOT CMAKE_SIZEOF_VOID_P EQUAL 8)
    message(FATAL_ERROR
        "Compilateur 32 bits détecté (${CMAKE_CXX_COMPILER}). "
        "Choisis une toolchain x64 dans Settings > Build, Execution, Deployment > Toolchains.")
endif()

set(CMAKE_C_STANDARD 17)
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Dossier du jeu, pour la cible "deploy"
# Par défaut : %USERPROFILE%\Desktop\YKW3-PC-Builder. Ailleurs : dans CLion, Settings > Build,
# Execution, Deployment > CMake > CMake options : -DYW3_GAME_DIR="D:/Jeux/YKW3-PC-Builder"
file(TO_CMAKE_PATH "$ENV{USERPROFILE}/Desktop/YKW3-PC-Builder" YW3_GAME_DIR_DEFAULT)
set(YW3_GAME_DIR "${YW3_GAME_DIR_DEFAULT}" CACHE PATH "Dossier du jeu (contient Engine.exe)")
if(EXISTS "${YW3_GAME_DIR}/Engine.exe")
    set(YW3_GAME_OK TRUE)
else()
    set(YW3_GAME_OK FALSE)
    message(WARNING
        "Dossier du jeu introuvable : pas d'Engine.exe dans \"${YW3_GAME_DIR}\".\n"
        "Les cibles deploy et play ne marcheront pas. Indique le dossier du jeu dans les options CMake :\n"
        "  -DYW3_GAME_DIR=\"D:/chemin/vers/YKW3-PC-Builder\"\n"
        "(CLion : Settings > Build, Execution, Deployment > CMake > CMake options), puis recharge CMake.\n"
        "La compilation, release et sdk marchent sans lui.")
endif()

set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)

if(MINGW)
    # pas de libgcc/libstdc++ en DLL à poser à côté du jeu
    add_link_options(-static-libgcc -static-libstdc++ -static)
endif()
add_compile_options(-Wall)

# --- sdk : en-têtes seulement, partagés par tous ---
add_library(yw3_sdk INTERFACE)
target_include_directories(yw3_sdk INTERFACE ${CMAKE_SOURCE_DIR}/sdk/include)

# Donne à `target` le code du module `dir` : include/ en PUBLIC, src/ (ou le dossier lui-même) en PRIVATE
function(yw3_module target dir)
    file(GLOB_RECURSE files CONFIGURE_DEPENDS
        ${dir}/*.c ${dir}/*.cpp ${dir}/*.h ${dir}/*.hpp)
    target_sources(${target} PRIVATE ${files})
    if(IS_DIRECTORY ${dir}/include)
        target_include_directories(${target} PUBLIC ${dir}/include)
    endif()
    if(IS_DIRECTORY ${dir}/src)
        target_include_directories(${target} PRIVATE ${dir}/src)
    else()
        target_include_directories(${target} PRIVATE ${dir})
    endif()
    target_link_libraries(${target} PRIVATE yw3_sdk)
endfunction()

# --- third_party/minhook : détours x64 (BSD-2, v1.3.4), pour api->hook ---
add_library(minhook STATIC
    ${CMAKE_SOURCE_DIR}/third_party/minhook/src/buffer.c
    ${CMAKE_SOURCE_DIR}/third_party/minhook/src/hook.c
    ${CMAKE_SOURCE_DIR}/third_party/minhook/src/trampoline.c
    ${CMAKE_SOURCE_DIR}/third_party/minhook/src/hde/hde64.c)
target_include_directories(minhook PUBLIC ${CMAKE_SOURCE_DIR}/third_party/minhook/include)
target_compile_options(minhook PRIVATE -w) # code tiers : pas d'avertissements

# --- common : code partagé par launcher et loader (logger...), compilé dans chacun ---
add_library(yw3_common STATIC)
# numéro de version unique (project(... VERSION)) : lanceur, chargeur, zips release et sdk, notes de version
target_compile_definitions(yw3_common PUBLIC YW3_VERSION="${PROJECT_VERSION}")
yw3_module(yw3_common ${CMAKE_SOURCE_DIR}/common)
target_link_libraries(yw3_common PUBLIC shell32) # shell32 : CommandLineToArgvW (lecture de la ROM)

# --- launcher : YW3Mods.exe, lance Engine.exe et injecte le chargeur ---
add_executable(YW3Mods)
yw3_module(YW3Mods ${CMAKE_SOURCE_DIR}/launcher)
target_link_libraries(YW3Mods PRIVATE yw3_common)
if(MINGW)
    target_link_options(YW3Mods PRIVATE -municode) # point d'entrée wmain (arguments en UTF-16)
endif()

# --- loader : yw3_modloader.dll, chargée dans Engine.exe ---
add_library(yw3_modloader SHARED)
yw3_module(yw3_modloader ${CMAKE_SOURCE_DIR}/loader)
target_link_libraries(yw3_modloader PRIVATE yw3_common minhook)
# en-têtes SDL 3.5.2 (types seulement) : les fonctions viennent du SDL3.dll du jeu via GetProcAddress
target_include_directories(yw3_modloader PRIVATE ${CMAKE_SOURCE_DIR}/third_party/SDL3/include)
set_target_properties(yw3_modloader PROPERTIES PREFIX "")

# --- mods : un par dossier de mods/, cible mod_<nom>, sortie bin/mods/<nom>/mod.dll ---
set(DEPLOY_MODS)
set(MOD_TARGETS)
file(GLOB MOD_DIRS LIST_DIRECTORIES true CONFIGURE_DEPENDS ${CMAKE_SOURCE_DIR}/mods/*)
foreach(mod_dir ${MOD_DIRS})
    if(NOT IS_DIRECTORY ${mod_dir})
        continue()
    endif()
    get_filename_component(mod ${mod_dir} NAME)
    file(GLOB_RECURSE mod_code CONFIGURE_DEPENDS ${mod_dir}/*.c ${mod_dir}/*.cpp)
    list(APPEND DEPLOY_MODS COMMAND ${CMAKE_COMMAND} -E make_directory ${YW3_GAME_DIR}/Data/mods/yw3/${mod})
    if(mod_code) # mod de code : cible mod_<nom> ; sans code, seulement des données (patches\, include\...)
        add_library(mod_${mod} SHARED)
        yw3_module(mod_${mod} ${mod_dir})
        set_target_properties(mod_${mod} PROPERTIES
            PREFIX "" OUTPUT_NAME "mod"
            RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin/mods/${mod}
            ARCHIVE_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/lib/mods/${mod}) # libmod.dll.a : un dossier par mod
        list(APPEND DEPLOY_MODS
            COMMAND ${CMAKE_COMMAND} -E copy $<TARGET_FILE:mod_${mod}> ${YW3_GAME_DIR}/Data/mods/yw3/${mod})
        list(APPEND MOD_TARGETS mod_${mod})
    endif()
    if(IS_DIRECTORY ${mod_dir}/gui) # images du mod (PNG faits par l'auteur, jamais extraits du jeu)
        list(APPEND DEPLOY_MODS
            COMMAND ${CMAKE_COMMAND} -E copy_directory ${mod_dir}/gui ${YW3_GAME_DIR}/Data/mods/yw3/${mod}/gui)
    endif()
    # données du mod, appliquées par le jeu (et le lanceur pour patches\) au lancement
    foreach(part romfs include loose textures patches)
        if(IS_DIRECTORY ${mod_dir}/${part})
            list(APPEND DEPLOY_MODS
                COMMAND ${CMAKE_COMMAND} -E copy_directory ${mod_dir}/${part} ${YW3_GAME_DIR}/Data/mods/yw3/${mod}/${part})
        endif()
    endforeach()
    if(EXISTS ${mod_dir}/info.json) # nom, auteur, version, description : lus par le chargeur
        list(APPEND DEPLOY_MODS
            COMMAND ${CMAKE_COMMAND} -E copy ${mod_dir}/info.json ${YW3_GAME_DIR}/Data/mods/yw3/${mod})
    endif()
endforeach()

# --- release : zip à distribuer, dans <build>/release/YW3ModLoader-<version>.zip ---
# Contient seulement le lanceur, le chargeur, installer.ps1 et LISEZMOI.txt : aucun fichier du jeu,
# aucun mod. Pour distribuer, compile en Release (profil CLion « Release ») : fichiers plus petits.
set(YW3_RELEASE_NAME YW3ModLoader-${PROJECT_VERSION})
set(YW3_RELEASE_ROOT ${CMAKE_BINARY_DIR}/release)
set(YW3_RELEASE_DIR ${YW3_RELEASE_ROOT}/${YW3_RELEASE_NAME})
add_custom_target(release
    COMMAND ${CMAKE_COMMAND} -E rm -rf ${YW3_RELEASE_ROOT}
    COMMAND ${CMAKE_COMMAND} -E make_directory ${YW3_RELEASE_DIR}
    COMMAND ${CMAKE_COMMAND} -E copy $<TARGET_FILE:YW3Mods> $<TARGET_FILE:yw3_modloader> ${YW3_RELEASE_DIR}
    COMMAND ${CMAKE_COMMAND} -E copy ${CMAKE_SOURCE_DIR}/data/packaging/installer.ps1
            ${CMAKE_SOURCE_DIR}/data/packaging/LISEZMOI.txt ${YW3_RELEASE_DIR}
    COMMAND ${CMAKE_COMMAND} -E chdir ${YW3_RELEASE_ROOT}
            ${CMAKE_COMMAND} -E tar cf ${YW3_RELEASE_NAME}.zip --format=zip ${YW3_RELEASE_NAME}
    DEPENDS YW3Mods yw3_modloader
    COMMENT "Paquet : ${YW3_RELEASE_ROOT}/${YW3_RELEASE_NAME}.zip")

# --- sdk : zip pour les moddeurs, dans <build>/sdk/YW3ModSDK-<version>.zip ---
# En-têtes de l'API (sdk/include), mods d'exemple, CMakeLists autonome et SDK.md (data/packaging/sdk),
# et le chargeur compilé (chargeur/ : le même contenu que le zip de release), pour tester ses mods.
# Rien du jeu : yw3_gui_paths.h et yw3_addrs.h ne contiennent que des chemins et des adresses.
set(YW3_SDK_MODS exemple test_argent carte_log) # mods de mods/ copiés comme exemples
set(YW3_SDK_NAME YW3ModSDK-${PROJECT_VERSION})
set(YW3_SDK_ROOT ${CMAKE_BINARY_DIR}/sdk)
set(YW3_SDK_DIR ${YW3_SDK_ROOT}/${YW3_SDK_NAME})
set(YW3_SDK_COPY_MODS)
foreach(mod ${YW3_SDK_MODS})
    list(APPEND YW3_SDK_COPY_MODS
        COMMAND ${CMAKE_COMMAND} -E copy_directory ${CMAKE_SOURCE_DIR}/mods/${mod} ${YW3_SDK_DIR}/mods/${mod})
endforeach()
add_custom_target(sdk
    COMMAND ${CMAKE_COMMAND} -E rm -rf ${YW3_SDK_ROOT}
    COMMAND ${CMAKE_COMMAND} -E copy_directory ${CMAKE_SOURCE_DIR}/sdk/include ${YW3_SDK_DIR}/include
    COMMAND ${CMAKE_COMMAND} -E copy ${CMAKE_SOURCE_DIR}/data/packaging/sdk/CMakeLists.txt
            ${CMAKE_SOURCE_DIR}/data/packaging/sdk/SDK.md ${YW3_SDK_DIR}
    ${YW3_SDK_COPY_MODS}
    COMMAND ${CMAKE_COMMAND} -E make_directory ${YW3_SDK_DIR}/chargeur
    COMMAND ${CMAKE_COMMAND} -E copy $<TARGET_FILE:YW3Mods> $<TARGET_FILE:yw3_modloader>
            ${CMAKE_SOURCE_DIR}/data/packaging/installer.ps1 ${CMAKE_SOURCE_DIR}/data/packaging/LISEZMOI.txt
            ${YW3_SDK_DIR}/chargeur
    COMMAND ${CMAKE_COMMAND} -E chdir ${YW3_SDK_ROOT}
            ${CMAKE_COMMAND} -E tar cf ${YW3_SDK_NAME}.zip --format=zip ${YW3_SDK_NAME}
    DEPENDS YW3Mods yw3_modloader
    COMMENT "SDK : ${YW3_SDK_ROOT}/${YW3_SDK_NAME}.zip")

# --- deploy : copie dans le dossier du jeu (la "Target" de ta configuration CLion "play") ---
if(YW3_GAME_OK)
    add_custom_target(deploy
        COMMAND ${CMAKE_COMMAND} -E copy $<TARGET_FILE:YW3Mods> $<TARGET_FILE:yw3_modloader> ${YW3_GAME_DIR}
        ${DEPLOY_MODS}
        DEPENDS YW3Mods yw3_modloader ${MOD_TARGETS}
        COMMENT "Copie vers ${YW3_GAME_DIR}")
else()
    # rien n'est copié : un message clair plutôt que des fichiers posés dans un mauvais dossier
    add_custom_target(deploy
        COMMAND ${CMAKE_COMMAND} -E echo "ERREUR : pas d'Engine.exe dans \"${YW3_GAME_DIR}\"."
        COMMAND ${CMAKE_COMMAND} -E echo "Indique le dossier du jeu : -DYW3_GAME_DIR=\"D:/chemin/vers/YKW3-PC-Builder\" dans les options CMake, puis recharge CMake."
        COMMAND ${CMAKE_COMMAND} -E false)
endif()
