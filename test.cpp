#include "util/node.h"
#include "util/session.h"
#include "util/generator.h"
#include "util/meas.h"

#include <thread>
#include <sstream>
#include <fstream>
#include <gtest/gtest.h>

TEST(test_net,node)
{
    std::thread tc([]()
    {
        std::this_thread::sleep_for(std::chrono::milliseconds(1000));
        node net("127.0.0.1","127.0.0.2",11111);

        int err=net.send(5,10);

        EXPECT_EQ(err,0);
    });

    std::thread ts([]()
    {
        node net("127.0.0.2","127.0.0.1",11111);
        
        id_type id;
        size_t size;
        int err=net.recv(id,size);

        EXPECT_EQ(err,0);
        EXPECT_EQ(id,5);
        EXPECT_EQ(size,10);
    });

    tc.join();
    ts.join();
}

TEST(test_net,session)
{
    std::stringstream o1;
    std::stringstream o2;

    std::thread th1([&]()
    {
        node net("127.0.0.1","127.0.0.2",11111);
        session<gen_test> s(net,-5);
        table res(-100);
        s.send(res);

        res.upload(o1);
    });

    std::thread th2([&]()
    {
        node net("127.0.0.2","127.0.0.1",11111);
        session<gen_test> s(net,-5);
        table res(-100);
        s.recv(res);

        res.upload(o2);
    });

    th1.join();
    th2.join();

    EXPECT_EQ(o1.str().size(),o2.str().size());
}

int main(int argc,char** argv)
{
    testing::InitGoogleTest(&argc,argv);
    return RUN_ALL_TESTS();
}
