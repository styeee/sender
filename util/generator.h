#pragma once

#include <chrono>
using namespace std::chrono;

typedef unsigned long long id_type;
typedef duration<unsigned long long,std::nano> time_type;

template<typename type>
class generator
{
	id_type cur=1;

	type& cast()
	{
		return
			*static_cast<type*>(this);
	}

	const type& cast()const
	{
        return
			*static_cast<const type*>(this);
    }
public:
	void reset(){cur=1;}
	id_type get_id()const{return cur;}

	bool next(){return cast().next_override(cur);}
	size_t size(){return cast().size_override(cur);}
	time_type delay(){return cast().delay_override(cur);}
};

class gen_empty:public generator<gen_empty>
{
	friend class generator<gen_empty>;

	bool next_override(id_type& cur){return 0;}
	size_t size_override(id_type cur){return 0;}
	time_type delay_override(id_type cur){return 0s;}
};

class gen_test:public generator<gen_test>
{
	friend class generator<gen_test>;

	bool next_override(id_type& cur){return cur++<5;}
	size_t size_override(id_type cur){return cur*2;}
	time_type delay_override(id_type cur){return 1s;}
};

class gen_custom:public generator<gen_custom>
{
	friend class generator<gen_custom>;

	bool next_override(id_type& cur){return cur++<10;}
	size_t size_override(id_type cur){return rand()%10;}
	time_type delay_override(id_type cur){return cur%2?1s:2s;}
};

class gen_param:public generator<gen_param>
{
	friend class generator<gen_param>;

	size_t s;

	bool next_override(id_type& cur){return cur++<10;}
	size_t size_override(id_type cur){return s;}
	time_type delay_override(id_type cur){return cur%2?1s:2s;}
public:
	gen_param(size_t s)
	:
		s(s)
	{}
};

#include <vector>
#include <fstream>
#include <iostream>
#include <string>

class gen_file:public generator<gen_file>
{
	friend class generator<gen_file>;
	
	std::vector<std::pair<size_t,time_type>> self;

	bool next_override(id_type& cur){return cur++<self.size();}
	size_t size_override(id_type cur){return self[cur-1].first;}
	time_type delay_override(id_type cur){return self[cur-1].second;}
public:
	std::pair<int,double> act()
	{
		const int s=size();
		double t=*reinterpret_cast<double*>(&t);
		if(s>=self.size())next();
		return std::make_pair(s,t);
	}

	gen_file(const char* path)
	{
		std::ifstream file(path);
		if(!file)
		{
			std::cout<<"file existnt";
			std::cin.get();
			exit(2);
		}
		
		size_t s;
		size_t t;

		while(file>>s>>t)
			self.emplace_back(s,t);
		
		file.close();
	}
};
