cmake_minimum_required(VERSION 3.22)
project(LogForge VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(logforge src/main.cpp src/cli.cpp src/reader.cpp src/query.cpp src/storage.cpp src/file_io.cpp)
target_include_directories(logforge PRIVATE include)
target_compile_options(logforge PRIVATE -Wall -Wextra)

enable_testing()
add_executable(test_fd tests/test_fd.cpp)
target_include_directories(test_fd PRIVATE include)
target_compile_options(test_fd PRIVATE -Wall -Wextra)
add_test(NAME fd COMMAND test_fd)

add_executable(test_tokenizer tests/test_tokenizer.cpp)
target_include_directories(test_tokenizer PRIVATE include)
target_compile_options(test_tokenizer PRIVATE -Wall -Wextra)
add_test(NAME tokenizer COMMAND test_tokenizer)

add_executable(test_reader tests/test_reader.cpp src/reader.cpp)
target_include_directories(test_reader PRIVATE include)
target_compile_options(test_reader PRIVATE -Wall -Wextra)
add_test(NAME reader COMMAND test_reader)

add_executable(test_query tests/test_query.cpp src/query.cpp)
target_include_directories(test_query PRIVATE include)
target_compile_options(test_query PRIVATE -Wall -Wextra)
add_test(NAME query COMMAND test_query)

add_executable(test_crc32 tests/test_crc32.cpp)
target_include_directories(test_crc32 PRIVATE include)
target_compile_options(test_crc32 PRIVATE -Wall -Wextra)
add_test(NAME crc32 COMMAND test_crc32)

add_executable(test_storage tests/test_storage.cpp src/storage.cpp)
target_include_directories(test_storage PRIVATE include)
target_compile_options(test_storage PRIVATE -Wall -Wextra)
add_test(NAME storage COMMAND test_storage)

add_executable(test_file_io tests/test_file_io.cpp src/file_io.cpp src/storage.cpp)
target_include_directories(test_file_io PRIVATE include)
target_compile_options(test_file_io PRIVATE -Wall -Wextra)
add_test(NAME file_io COMMAND test_file_io)

find_package(Threads REQUIRED)
add_executable(test_queue tests/test_queue.cpp)
target_include_directories(test_queue PRIVATE include)
target_compile_options(test_queue PRIVATE -Wall -Wextra)
target_link_libraries(test_queue PRIVATE Threads::Threads)
add_test(NAME queue COMMAND test_queue)

add_executable(test_indexer tests/test_indexer.cpp src/indexer.cpp src/reader.cpp)
target_include_directories(test_indexer PRIVATE include)
target_compile_options(test_indexer PRIVATE -Wall -Wextra)
target_link_libraries(test_indexer PRIVATE Threads::Threads)
add_test(NAME indexer COMMAND test_indexer)
set_tests_properties(indexer PROPERTIES TIMEOUT 30)

target_sources(logforge PRIVATE src/indexer.cpp)
target_link_libraries(logforge PRIVATE Threads::Threads)

add_executable(test_mapped_file tests/test_mapped_file.cpp)
target_include_directories(test_mapped_file PRIVATE include)
target_compile_options(test_mapped_file PRIVATE -Wall -Wextra)
add_test(NAME mapped_file COMMAND test_mapped_file)
