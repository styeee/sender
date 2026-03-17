#pragma once

#include <asio.hpp>
#include <vector>
#include <tuple>
#include <stdlib.h>//atoi

typedef unsigned long long id_type;

class node
{
    asio::io_context context;
    asio::ip::udp::socket self;
    std::vector<char> buffer;

    id_type& get_id()
    {
        return 
            *reinterpret_cast<id_type*>(buffer.data());
    }
    
public:

    node
    (
        const char* local,
        const char* remote,
        unsigned short port,
        size_t max_packet_size=1024
    )
    :
        self(context),
        buffer(max_packet_size)
    {
        self.open(asio::ip::udp::v4());

        self.bind
        (
            asio::ip::udp::endpoint
            (
                asio::ip::address::from_string(local),
                port
            )
        );

        self.connect
        (
            asio::ip::udp::endpoint
            (
                asio::ip::address::from_string(remote),
                port
            )
        );
    }

    node(int argc,char** argv)
    :
        node
        (
            argc>1?argv[1]:"0.0.0.0",
            argc>2?argv[2]:"0.0.0.0",
            argc>3?atoi(argv[3]):0,
            argc>4?atoi(argv[4]):1024
        )
    {}

    void zero_code()
    {
        //todo
    }

    bool error(asio::error_code ec)
    {
        //todo
        return false;
    }

    int recv(id_type& id,size_t& size)
    {
        asio::error_code ec;

        buffer.resize(buffer.capacity());

        const auto size_r=
        self.receive
        (
            asio::buffer(buffer),
            0,
            ec
        );

        if(size_r<sizeof(id_type))
            return 1;
        
        size=size_r-sizeof(id);
        id=get_id();

        return 0;//error
    }
    std::pair<id_type,size_t> recv_spec()
    {
        id_type id;
        size_t size;
        recv(id,size);
        return std::make_pair(id,size);
    }

    int send(id_type id,size_t size)
    {
        asio::error_code ec;

        buffer.resize(size+sizeof(id_type));
        get_id()=id;

        self.send
        (
            asio::buffer(buffer),
            0,
            ec
        );

        //todo
        error(ec);
        return 0;//error
    }
};
