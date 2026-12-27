cmake_minimum_required(VERSION 3.21)
project(AMUpdater CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(SDL3 CONFIG REQUIRED)
find_package(SDL3_image CONFIG REQUIRED)
find_package(SDL3_ttf CONFIG REQUIRED)
find_package(CURL CONFIG REQUIRED)
find_package(OpenSSL REQUIRED)
find_package(nlohmann_json CONFIG REQUIRED)
find_package(SimpleIni CONFIG REQUIRED)
find_package(bit7z CONFIG REQUIRED)

# resource_init.cpp is not part of the original vcxproj, so it is left out.
add_executable(AMUpdater WIN32 main.cpp)

target_compile_definitions(AMUpdater PRIVATE UNICODE _UNICODE NOMINMAX)
# Some headers rely on these being included indirectly.
target_compile_options(AMUpdater PRIVATE /utf-8 /FIfilesystem /FIsstream)

target_link_libraries(AMUpdater PRIVATE
  SDL3::SDL3
  SDL3_image::SDL3_image
  SDL3_ttf::SDL3_ttf
  CURL::libcurl
  OpenSSL::Crypto
  nlohmann_json::nlohmann_json
  SimpleIni::SimpleIni
  bit7z::bit7z
)
