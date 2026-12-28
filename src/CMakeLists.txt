configure_file(config.hpp.in ${CMAKE_CURRENT_BINARY_DIR}/generated/uincampus/config.hpp @ONLY)

add_library(uincampus_core
    calculs.cpp
    matricule.cpp
    etudiant.cpp
    administratif.cpp
    enseignant.cpp
    personne.cpp
    note.cpp
    evaluation.cpp
    semestre.cpp
    promotion.cpp
    regles.cpp
    saisie.cpp
    ue.cpp
    version.cpp
)

add_library(uin::core ALIAS uincampus_core)

target_include_directories(uincampus_core
    PUBLIC ${PROJECT_SOURCE_DIR}/include
    PRIVATE ${CMAKE_CURRENT_BINARY_DIR}/generated
)

target_compile_features(uincampus_core PUBLIC cxx_std_20)
target_link_libraries(uincampus_core PRIVATE uincampus_options)

include(FetchContent)
FetchContent_Declare(json URL https://github.com/nlohmann/json/releases/download/v3.11.3/json.tar.xz SYSTEM)
FetchContent_MakeAvailable(json)
target_sources(uincampus_core PRIVATE persistence.cpp)
target_link_libraries(uincampus_core PRIVATE nlohmann_json::nlohmann_json)
