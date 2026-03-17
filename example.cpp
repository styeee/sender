#include "util/node.h"
#include "util/session.h"
#include "util/generator.h"
#include "util/meas.h"

#include <thread>
#include <mutex>
std::mutex mutex_cout;
#include <fstream>
#include <iostream>
#include <stdlib.h>//atoi

int main(int argc,char** argv)
{
    const unsigned size=argc>1?atoi(argv[1]):100+1;
    const char* path=argc>2?argv[2]:"output.txt";
    const char* local=argc>3?argv[3]:"127.0.0.1";
    const char* remote=argc>4?argv[4]:"127.0.0.2";
    const unsigned short port=argc>5?atoi(argv[5]):11111;
    const char* instruction=argc>6?argv[6]:nullptr;

    table res(-size);
    node net(local,remote,11111);

    if(instruction)
    {
        session<gen_file> sender(net,-size,gen_file(instruction));
        std::cout<<"sending"<<std::endl;
        sender.send(res);
    }
    else
    {
        session<> receiver(net,-size);
        std::cout<<"receiving"<<std::endl;
        receiver.recv(res);
    }

    std::ofstream file(path);
    res.upload(file);

    return 0;
}
