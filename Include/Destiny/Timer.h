#pragma once

#include <chrono>
#include <iostream>

#include "Destiny/String.h"
#include "Destiny/Utilities.h"
#include "Destiny/Allocator.h"

namespace destiny
{
	template<typename Allocator = DefaultAllocator>
	class ScopedTimer
	{
		destiny::String<Allocator> pvt_TimerName;
		std::chrono::steady_clock::time_point pvt_Start;

	public:
		ScopedTimer(const char* timer_name) noexcept
			: pvt_TimerName(timer_name), pvt_Start(std::chrono::steady_clock::now())
		{}

		template<typename OtherAllocator = Allocator>
		ScopedTimer(destiny::String<OtherAllocator> timer_name = {}) noexcept
			: pvt_TimerName(utilities::AsRValue(timer_name)), pvt_Start(std::chrono::steady_clock::now())
		{}

		~ScopedTimer() noexcept
		{
			long long microseconds = std::chrono::duration_cast<std::chrono::microseconds>(std::chrono::steady_clock::now() - pvt_Start).count();

			std::cout << "ScopedTimer " << "\"" << pvt_TimerName.GetCString() << "\" : ";

			if (microseconds < 1000)
			{
				std::cout << microseconds << "us";
			}
			else if (microseconds < 1000000)
			{
				std::cout << microseconds / 1000.0 << "ms";
			}
			else
			{
				std::cout << microseconds / 1000000.0 << "s";
			}

			std::cout << "\n";
		}
	};

	template<typename Allocator = DefaultAllocator>
	class Timer
	{
		destiny::String<Allocator> pvt_TimerName;
		std::chrono::steady_clock::time_point pvt_Start;
		std::chrono::duration<double> pvt_Duration;
		bool pvt_Stopped;
		bool pvt_cout_when_destroyed;

	public:
		Timer(const char* timer_name) noexcept
			: pvt_TimerName(timer_name), pvt_Start(std::chrono::steady_clock::now())
		{}

		template<typename OtherAllocator = Allocator>
		Timer(destiny::String<OtherAllocator> timer_name = {}, bool cout_when_destroyed = false) noexcept
			: pvt_TimerName(utilities::AsRValue(timer_name)), pvt_Start(std::chrono::steady_clock::now()), pvt_Duration(0.0), pvt_Stopped(false), pvt_cout_when_destroyed(cout_when_destroyed)
		{}

		~Timer() noexcept
		{
			if (pvt_cout_when_destroyed)
			{
				PrintDuration();
			}
		}

		void Start() noexcept
		{
			pvt_Start = std::chrono::steady_clock::now();
			pvt_Stopped = false;
		}

		void Stop() noexcept
		{
			if (pvt_Stopped)
			{
				return;
			}

			pvt_Stopped = true;
			pvt_Duration = std::chrono::duration<double>(std::chrono::steady_clock::now() - pvt_Start);
		}

		double GetDuration() const noexcept
		{
			if (pvt_Stopped)
			{
				return pvt_Duration.count();
			}

			return std::chrono::duration<double>(std::chrono::steady_clock::now() - pvt_Start).count();
		}

		long long GetMilliSeconds() const noexcept
		{
			if (pvt_Stopped)
			{
				return std::chrono::duration_cast<std::chrono::milliseconds>(pvt_Duration).count();
			}

			return std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::steady_clock::now() - pvt_Start).count();
		}

		long long GetMicroSeconds() const noexcept
		{
			if (pvt_Stopped)
			{
				return std::chrono::duration_cast<std::chrono::microseconds>(pvt_Duration).count();
			}

			return std::chrono::duration_cast<std::chrono::microseconds>(std::chrono::steady_clock::now() - pvt_Start).count();
		}

		void PrintDuration() const noexcept
		{
			long long microseconds = std::chrono::duration_cast<std::chrono::microseconds>(std::chrono::steady_clock::now() - pvt_Start).count();

			std::cout << "Timer " << "\"" << pvt_TimerName.GetCString() << "\" : ";

			if (microseconds < 1000)
			{
				std::cout << microseconds << "us";
			}
			else if (microseconds < 1000000)
			{
				std::cout << microseconds / 1000.0 << "ms";
			}
			else
			{
				std::cout << microseconds / 1000000.0 << "s";
			}

			std::cout << "\n";
		}
	};
}