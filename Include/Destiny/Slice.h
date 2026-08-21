#pragma once

#include "Destiny/Optional.h"
#include "Destiny/Utilities.h"

#include <stdexcept>

namespace destiny
{
	struct ResolvedSlice
	{
		long long pub_Start;
		long long pub_Stop;
		long long pub_Step;

		ResolvedSlice()
			: pub_Start(0), pub_Stop(0), pub_Step(0)
		{}

		ResolvedSlice(long long start, long long stop, long long step)
			: pub_Start(start), pub_Stop(stop), pub_Step(step)
		{}

		long long Length() const noexcept // Returns 0 if pub_Start, pub_Stop and pub_Step not set.
		{
			long long abs_step = std::abs(pub_Step);

			return pub_Step > 0 ? ((pub_Stop - pub_Start) + pub_Step - 1) / pub_Step : ((pub_Start - pub_Stop) + abs_step - 1) / abs_step;
		}

		bool IsEmpty() const noexcept // Returns 0 if pub_Start, pub_Stop and pub_Step not set.
		{
			return (((pub_Step > 0) && (pub_Start >= pub_Stop)) || ((pub_Step < 0) && (pub_Stop >= pub_Start)));
		}
	};

	class Slice
	{
		destiny::Optional<long long> pvt_Start;
		destiny::Optional<long long> pvt_Stop;
		destiny::Optional<long long> pvt_Step;

	public:
		Slice(destiny::Optional<long long> start_optional = {}, destiny::Optional<long long> stop_optional = {}, destiny::Optional<long long> step_optional = {})
			: pvt_Start(start_optional), pvt_Stop(stop_optional), pvt_Step(step_optional)
		{}

		Slice(const Slice& other)
			: pvt_Start(other.pvt_Start), pvt_Stop(other.pvt_Stop), pvt_Step(other.pvt_Step)
		{}

		ResolvedSlice Normalize(long long total_elements) const /*
			Note : If step is 0, throws error.
			Note : If slice is default initialized, step is set to 0 by default, will throw.

			Normalizes based on the following rules:
			1. If start is absent : If step is positive start is set to 0 else start is set to (total_elements - 1).

			2. If stop is abset : If step is positive stop is set to total_elements else stop is set to -1.

			3. If start is present:
			i. if start is less than 0, start is set to (total_elements + start).
			ii. start is clamped to:  min : 0, max : if step is positive max is total_elements else max is (total_elements - 1).

			4. If stop is present:
			i. if stop is less than 0, stop is set to (total_elements + stop).
			ii. stop is clamped to : min : if step is positive min is 0 else -1, max is total_elements.
			*/
		{
			long long step = pvt_Step.ValueOr(1);

			if (step == 0)
				throw std::invalid_argument("Step cannot be zero.");

			long long start;
			long long stop;

			long long min = 0;

			if (pvt_Start.HasValue())
			{
				start = pvt_Start.Value() < 0 ? total_elements + pvt_Start.Value() : pvt_Start.Value();
				start = destiny::utilities::Clamp(min, step > 0 ? total_elements : total_elements - 1, start);
			}
			else
			{
				start = step > 0 ? 0 : total_elements - 1;
			}

			if (pvt_Stop.HasValue())
			{
				stop = pvt_Stop.Value() < 0 ? total_elements + pvt_Stop.Value() : pvt_Stop.Value();
				stop = destiny::utilities::Clamp(step > 0 ? min : min - 1, total_elements, stop);
			}
			else
			{
				stop = step > 0 ? total_elements : -1;
			}

			return ResolvedSlice(start, stop, step);
		}
	};
}