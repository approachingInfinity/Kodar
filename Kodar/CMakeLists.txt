add_executable(Kodar
    "Kodar.cpp"
    "Kodar.h"
    "../Scanner/Scanner.cpp"
    "../Scanner/Token.cpp"
)

target_include_directories(Kodar PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/../Scanner")