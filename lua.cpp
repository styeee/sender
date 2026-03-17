#include <string>
#include <iostream>
#include <thread>

#include <raylib.h>
#define NOGDI
#define NOUSER

#include <lua.hpp>
#include <LuaBridge/LuaBridge.h>

#include "util/meas.h"
#include "util/node.h"
#include "util/generator.h"
#include "util/session.h"

void register_meas(lua_State* lua)
{
    luabridge::getGlobalNamespace(lua)
        .beginClass<table>("meas")
            .addConstructor<void(*)(int)>()
            .addFunction("start",&table::start)
            .addFunction("stop",&table::end)
            .addFunction("reset",&table::reset)
            .addFunction("size",&table::size)
            .addFunction("print",&table::print)
            .addFunction("save",&table::save)
        .endClass()
    ;
}

void register_node(lua_State* lua)
{
    luabridge::getGlobalNamespace(lua)
        .beginClass<node>("node")
            .addConstructor<void(*)
            (
                const char*,
                const char*,
                unsigned short,
                size_t
            )>()
            .addFunction("send",&node::send)
            .addFunction("recv",&node::recv_spec)

        .endClass()
    ;
}

void register_gen(lua_State* lua)
{
    luabridge::getGlobalNamespace(lua)
        .beginClass<gen_file>("gen_file")
        .addConstructor<void(*)(const char*)>()
        .addFunction("act",&gen_file::act)
        .addFunction("reset",&gen_file::reset)
        .endClass()
    ;
}

void register_sender(lua_State* lua)
{
    luabridge::getGlobalNamespace(lua)
        .beginClass<session<gen_file>>("sender")
        .addConstructor<void(*)(node&,int,gen_file&)>()
        .addFunction("send",&session<gen_file>::send)
        .endClass()
    ;
}

void register_receiver(lua_State* lua)
{
    luabridge::getGlobalNamespace(lua)
        .beginClass<session<>>("receiver")
        .addConstructor<void(*)(node&,int)>()
        .addFunction("recv",&session<>::recv)
        .endClass()
    ;
}

void interpreter(lua_State* lua)
{
    while(true)
    {
        std::string script;
        std::getline(std::cin,script);
        if(script=="exit")break;

        if(luaL_dostring(lua,script.c_str()))
        {
            std::cout<<lua_tostring(lua,-1)<<std::endl;
            lua_pop(lua,1);
        }
    }
}

void preload(lua_State* lua)
{
    lua_register(lua,"cls",
        [](lua_State*){std::system("cls");return 0;}
    );
}
    
int main(int argc,char** argv)
{
    lua_State* lua=luaL_newstate();
    luaL_openlibs(lua);
    register_meas(lua);
    register_node(lua);
    register_gen(lua);
    register_sender(lua);
    register_receiver(lua);
    preload(lua);
    if(argc>1)
    {
        std::cout<<argv[1]<<':'<<std::endl;
        std::cout<<std::ifstream(argv[1]).rdbuf();
        luaL_dofile(lua,argv[1]);
    }
    interpreter(lua);
    lua_close(lua);

    return 0;
}
