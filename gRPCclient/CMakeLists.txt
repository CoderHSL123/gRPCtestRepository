cmake_minimum_required(VERSION 3.1)

##定义项目名称为 GrpcServer，并指定项目使用的编程语言为 C++（LANGUAGES CXX）。
project(GrpcServer LANGUAGES CXX)

#编译时会自动在 CMakeLists.txt 所在的目录下找头文件（比如你写的 *.h 或 Protobuf 生成的 .pb.h），不用手动加 -I./。
set(CMAKE_INCLUDE_CURRENT_DIR ON)
#指定 C++ 标准为 C++17，并要求编译器必须支持该标准。
set(CMAKE_CXX_STANDARD 17)
#要求编译器必须支持 C++17 标准。
set(CMAKE_CXX_STANDARD_REQUIRED ON)

#假设已经安装好grpc了
##查找系统中的 线程库（pthread），REQUIRED 表示 “必须找到，找不到就报错”。gRPC 内部依赖线程库，所以必须链接它。
find_package(Threads REQUIRED)

set(protobuf_MODULE_COMPATIBLE TRUE)
find_package(Protobuf CONFIG REQUIRED)
message(STATUS "Using protobuf ${Protobuf_VERSION}")

set(_PROTOBUF_LIBPROTOBUF protobuf::libprotobuf)
set(_REFLECTION gRPC::grpc++_reflection)


# Find gRPC installation
# Looks for gRPCConfig.cmake file installed by gRPC's cmake installation.
find_package(gRPC CONFIG REQUIRED)
message(STATUS "Using gRPC ${gRPC_VERSION}")

set(_GRPC_GRPCPP gRPC::grpc++)

# 添加可执行文件和源文件
##用 file(GLOB) 命令自动查找当前目录（CMAKE_CURRENT_SOURCE_DIR 即 CMakeLists.txt 所在目录）下所有 .cpp 文件，将它们的路径存到 SOURCES 变量中。
file(GLOB SOURCES ${CMAKE_CURRENT_SOURCE_DIR}/*.cc)
##类似于上面自动查找当前目录下所有 .cc 文件（通常是 Protobuf 生成的 .pb.cc 和 .grpc.pb.cc 文件），存到 PBSOURCES 变量中。
file(GLOB PBSOURCES ${CMAKE_CURRENT_SOURCE_DIR}/pbFile/*.cc)


add_executable(GrpcClient ${SOURCES}
        ${PBSOURCES})



#指定头文件路径
target_include_directories(GrpcClient PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/pbFile)

##指定可执行文件 GrpcClient 需要链接的库：
##${_REFLECTION}：gRPC 反射库；
##${_GRPC_GRPCPP}：gRPC C++ 核心库；
##${_PROTOBUF_LIBPROTOBUF}：Protobuf 库。
target_link_libraries(GrpcClient
    ${_REFLECTION}
    ${_GRPC_GRPCPP}
    ${_PROTOBUF_LIBPROTOBUF})