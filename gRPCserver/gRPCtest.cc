#include <iostream>
#include <grpcpp/grpcpp.h>
#include <memory>
#include <sys/eventfd.h>
#include <thread>
#include <sys/select.h>
#include <unistd.h>
#include <signal.h>
#include "hello.grpc.pb.h"
#include "hello.pb.h"


using grpc::ServerContext;
using grpc::Server;
using grpc::ServerBuilder;
using grpc::Status;
using hello::HelloRequest;
using hello::HelloReply;

using hello::Greeter;


 std::unique_ptr<Server> server;
 int evtfd;


class GreeterServiceImpl final:public Greeter::Service
{
public:
    ::grpc::Status SayHello(ServerContext* context, const HelloRequest* request, HelloReply* response)
    {
        std::string prefix("Hello ");
        response->set_message(prefix + request->message());
        return Status::OK;
    }
};


void RunServer()
{

    std::string server_address("0.0.0.0:50051");
    GreeterServiceImpl service;
    ServerBuilder builder;
    builder.AddListeningPort(server_address,grpc::InsecureServerCredentials());
    //注册服务
    builder.RegisterService(&service);
    //利用builder构建server

    server = builder.BuildAndStart();
    std::cout<<"Server listening on "<<server_address<<std::endl;


    std::thread t([&](){
        server->Wait();
    });


    /*
               int select(int nfds, fd_set *_Nullable restrict readfds,
                  fd_set *_Nullable restrict writefds,
                  fd_set *_Nullable restrict exceptfds,
                  struct timeval *_Nullable restrict timeout);
    
    */
   fd_set set;
   while(1)
   {

        FD_ZERO(&set);
        FD_SET(evtfd,&set);
        int select_ret = select(evtfd+1,&set,NULL,NULL,NULL);
        if (select_ret<0)
        {
            if (select_ret==-1 && errno==EINTR)
            {
                continue;
            }
            else
            {

                perror("select error");
                exit(EXIT_FAILURE);
            }
        }
        if (FD_ISSET(evtfd,&set))
        {
            uint64_t _one;
            int ret = ::read(evtfd,&_one,sizeof(uint64_t));
            if (sizeof(uint64_t)!=ret)
            {
                perror("wakeup error");
                exit(EXIT_FAILURE);
            }
            break;
        }

   }
   
    server->Shutdown();
   t.join();

}


int main()
{   evtfd = eventfd(0, 0);
    //注册信号量，当收到SIGINT（Ctrl+C）或SIGTERM（终止信号）时，调用使用eventfd来优雅地关闭服务器。
    signal(SIGINT, [](int sig) {
        std::cout << "Received signal " << sig << ". Shutting down server." << std::endl;
        uint64_t _one = 1;
        int ret = ::write(evtfd,&_one,sizeof(uint64_t));
        if (sizeof(uint64_t)!=ret)
        {
            perror("wakeup error");
            exit(EXIT_FAILURE);
        }
    });
    signal(SIGTERM, [](int sig) {
        std::cout << "Received signal " << sig << ". Shutting down server." << std::endl;
        uint64_t _one = 1;
        int ret = ::write(evtfd,&_one,sizeof(uint64_t));
        if (sizeof(uint64_t)!=ret)
        {
            perror("wakeup error");
            exit(EXIT_FAILURE);
        }
    });

    RunServer();


    return 0;
}