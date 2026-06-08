#pragma once
#include <thread>
#include <Windows.h>

class StackInfo
{
private:
	StackInfo();
	~StackInfo() = default;

	StackInfo(const StackInfo& other) = delete;
	StackInfo(StackInfo&& other) noexcept = delete;

	StackInfo& operator = (const StackInfo& other) = delete;
	StackInfo& operator = (StackInfo&& other) noexcept = delete;

private:
	std::thread::id thread_id = {};
	size_t alloc_reserve_size = 0;
	size_t alloc_page_size = 0;
	size_t page_count = 0;
	void* stack_limit_low = 0;
	void* stack_limit_high = 0;
	void* rsp = nullptr;

public:

private:

public:
	static const StackInfo& GetStackInfo()
	{
		thread_local StackInfo stack_info = {};
		CONTEXT context;
		RtlCaptureContext(&context);
		stack_info.rsp = reinterpret_cast<void*>(context.Rsp);
		return stack_info;
	}

};