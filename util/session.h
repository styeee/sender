#pragma once

#include <thread>//sleep_for
#include <algorithm>//swap
#include "generator.h"
#include "meas.h"

template<typename gen_type=gen_empty>
class session
{
    gen_type gen;
    table meas;

    node& self;

public:

    template<typename... args>
    session(node& self,int size,args...e)
    :
        self(self),
        gen(e...),
        meas(size)
    {}

    template<typename Gen>
    session(node& self,int size,gen_type&& gen)
    :
        self(self),
        gen(std::forward<gen_type>(gen)),
        meas(size)
    {}

    bool error(int err)const
    {
        //todo
        return !err;
    }

    void send(table& other)
    {
        gen.reset();
        meas.reset();

        while(true)
        {
            std::this_thread::sleep_for(gen.delay());
            
            const id_type id=gen.get_id();
            const size_t size=gen.size();
            const int err=self.send(id,size);

            meas.start(id);
            meas.size(id,size);

            if(!error(err))
            {
                std::cout<<"trans error";
                std::cin.get();
                exit(1);
            }

            if(!gen.next())break;
        }
        self.send(0,0);

        std::swap(meas,other);
    }

    void recv(table& other)
    {
        while(true)
        {
            id_type id;
            size_t size;
            int err=self.recv(id,size);

            if(!err)
            {
                meas.end(id);
                meas.size(id,size);
            }

            if(!id)break;
        }

        std::swap(meas,other);
    }
};
