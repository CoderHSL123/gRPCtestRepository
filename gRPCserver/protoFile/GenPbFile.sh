protoc hello.proto --cpp_out=. --grpc_out=. --plugin=protoc-gen-grpc=$(which grpc_cpp_plugin)
#cpp_out是生成C++代码的目录
#grpc_out是生成gRPC代码的目录
#plugin是指定gRPC插件的路径