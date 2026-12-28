add_executable(Kodar
    "Kodar.cpp"
    "Kodar.h"
    "../Scanner/Scanner.cpp"
    "../Scanner/Token.cpp"
)

target_include_directories(Kodar PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/../Scanner")
target_compile_features(Kodar PRIVATE cxx_std_20)
