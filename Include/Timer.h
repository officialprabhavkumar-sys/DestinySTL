#pragma once

#include <chrono>
#include <iostream>

namespace destiny
{
	class ScopedTimer
	{
		std::chrono::steady_clock::time_point pvt_Start;

	public:
		ScopedTimer() noexcept
			: pvt_Start(std::chrono::steady_clock::now())
		{}

		~ScopedTimer() noexcept
		{
			long long microseconds = std::chrono::duration_cast<std::chrono::microseconds>(std::chrono::steady_clock::now() - pvt_Start).count();

			if (microseconds < 1000)
			{
				std::cout << microseconds << "us\n";
			}
			else if (microseconds < 1000000)
			{
				std::cout << microseconds / 1000.0 << "ms\n";
			}
			else
			{
				std::cout << microseconds / 1000000.0 << "s\n";
			}
		}
	};

	class Timer
	{
		std::chrono::steady_clock::time_point pvt_Start;
		std::chrono::duration<double> pvt_Duration;
		bool pvt_Stopped;
		bool pvt_cout_when_destroyed;

	public:
		Timer(bool cout_when_destroyed = false) noexcept
			: pvt_Start(std::chrono::steady_clock::now()), pvt_Duration(0.0), pvt_Stopped(false), pvt_cout_when_destroyed(cout_when_destroyed)
		{}

		~Timer() noexcept
		{
			if (pvt_cout_when_destroyed)
			{
				std::cout << GetDuration() << "\n";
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

			if (microseconds < 1000)
			{
				std::cout << microseconds << "us\n";
			}
			else if (microseconds < 1000000)
			{
				std::cout << microseconds / 1000.0 << "ms\n";
			}
			else
			{
				std::cout << microseconds / 1000000.0 << "s\n";
			}
		}
	};
}