#pragma once

#include <iostream>
#include <vector>
#include <ostream>
#include <string>
#include <fstream>
#include <chrono>
using namespace std::chrono;

typedef uint64_t id_type;
typedef duration<unsigned long long,std::nano> time_type;

bool zero_check(const char* message,size_t size)
{
	for(size_t i=0;i<size;i++)
		if(message[i])return false;

	return true;
}

bool message_out(const char* message,size_t size)
{
	for(size_t i=0;i<size;i++)
		std::cout<<int(message[i])<<std::endl;

	return true;
}

class table
{
	system_clock::time_point t0=
		system_clock::now();

	std::vector<size_t> sizes;
	std::vector<time_type> starts;
	std::vector<time_type> ends;
	std::vector<char*> bads;
	
public:

	table(int size)//minus means only one meas
	:
		sizes(size>0?size:-size),
		starts(size>0?size:-size),
		ends(size>0?size:0),
		bads(size>0?size:-size)
	{}
	~table(){for(auto e:bads)delete[] e;}

	void reset()
	{
		t0=system_clock::now();
	}

	std::string name()const
	{
		//todo
		const unsigned t=
			std::chrono::duration_cast<std::chrono::seconds>
			(
				t0.time_since_epoch()
			)
			.count();

		return std::to_string(t);
	}

	bool single()const
	{return ends.empty();}

	void start(id_type id)
	{
		starts[id%starts.size()]=
			system_clock::now()-t0;
	}

	void size(id_type id,size_t size)
	{
		sizes[id%sizes.size()]=size;
	}

	void end(id_type id)
	{
		//if "single" then always write to "start"
		if(single())
			starts[id%starts.size()]=
				system_clock::now()-t0;
		else
			ends[id%ends.size()]=
				system_clock::now()-t0;
	}

	void bad(id_type id,const char* packet,size_t size)
	{
		const id_type safe_id=id%bads.size();

		delete[] bads[safe_id];//delete old
		bads[safe_id]=new char[size+sizeof(size)];
		for(id_type i=0;i<size;i++)
			bads[safe_id][i+sizeof(size)]=packet[i];
		
		*reinterpret_cast<size_t*>(bads[safe_id])=size;
	}

	void upload(std::ostream& src)const
	{
		src<<"id\tsize\tstart\tend\tbad\n";

		//[0] contains system info (starts from [1])
		for(size_t i=1;i<starts.size();i++)
		{
			src<<i<<'\t'<<sizes[i]<<'\t'<<starts[i].count()<<'\t';
			if(!single())
				src<<ends[i].count()<<'\t';
			if(bads[i])
			{
				const size_t n=
					*reinterpret_cast<size_t*>(bads[i]);
				for(size_t j=0;j<n;j++)
					src<<int(bads[i][j+sizeof(size_t)])<<' ';
				src<<'\t';
			}
			src<<'\n';
		}
	}

	void print()const{upload(std::cout);}
	void save(const char* path)const
	{
		std::ofstream file(path);
		upload(file);
	}
};
