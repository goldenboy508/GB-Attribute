cmake_minimum_required(VERSION 3.10.0)
project(attribute VERSION 0.1.0 LANGUAGES C CXX)

#设置c++标准
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED TRUE)

#设置编译选项
add_compile_options(/W4)

#设置编译以输出目录
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY_DEBUG ${CMAKE_SOURCE_DIR})
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY_RELEASE ${CMAKE_SOURCE_DIR})


#添加可执行文件
add_executable(attribute 
                    main.cpp
                    src/attribute_system/attribute_registry.cpp
                    src/attribute_system/attribute_manager.cpp
                    src/attribute_system/modifier_manager.cpp
                    )



