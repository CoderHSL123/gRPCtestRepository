#include <iostream>
#include <string>
#include <grpcpp/grpcpp.h>
#include <memory>

#include "hello.grpc.pb.h"
#include "hello.pb.h"

using grpc::ClientContext;
using grpc::Channel;
using grpc::Status;


using hello::HelloRequest;
using hello::HelloReply;
using hello::Greeter;

class FCClient
{
public:
    FCClient(std::shared_ptr<Channel> channel)
    : stub_(Greeter::NewStub(channel))
    {

    }
    std::string SayHello(std::string name)
    {
        ClientContext context;
        HelloReply reply;
        HelloRequest request;
        request.set_message(name);
        stub_->SayHello(&context,request,&reply);
        return reply.message();
    }
private:
    std::unique_ptr<Greeter::Stub> stub_;

};

//函数版本实现
void gRPCclient()
{
    std::shared_ptr<Channel> channel =grpc::CreateChannel("0.0.0.0:50051", grpc::InsecureChannelCredentials());
    std::unique_ptr<Greeter::Stub> stub = Greeter::NewStub(channel);
    ClientContext context;
    HelloReply reply;
    HelloRequest request;
    request.set_message("HSL");
    stub->SayHello(&context,request,&reply);

    std::cout<<"Reply from server: "<<reply.message()<<std::endl;

}

#define CLASS_VERSION 0
int main()
{
    #if CLASS_VERSION
    std::string server_address("0.0.0.0:50051");
    auto channel = grpc::CreateChannel(server_address, grpc::InsecureChannelCredentials());
    FCClient client(channel);
    std::string reply = client.SayHello("HSL");
    std::cout<<"Reply from server: "<<reply<<std::endl;

    #else
    gRPCclient();

    #endif

}