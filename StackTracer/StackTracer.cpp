#include "StackTracer.h"

#include <Windows.h>
#include <iostream>

StackInfo::StackInfo()
{
	thread_id = std::this_thread::get_id();

	SYSTEM_INFO info;
	GetSystemInfo(&info);
	alloc_reserve_size = info.dwAllocationGranularity;
	alloc_page_size = info.dwPageSize;

	size_t low = 0;
	size_t high = 0;
	GetCurrentThreadStackLimits(&low, &high);
	stack_limit_low = reinterpret_cast<void*>(low);
	stack_limit_high = reinterpret_cast<void*>(high);
}

void Function()
{
	auto& info = StackInfo::GetStackInfo();
}

int main()
{
	auto& info = StackInfo::GetStackInfo();

	std::thread thread(StackInfo::GetStackInfo);

	thread.join();

	

	return 0;
}