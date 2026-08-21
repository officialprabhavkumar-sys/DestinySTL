#pragma once

#include <stdexcept>

namespace destiny
{
	namespace shared_detail
	{
		inline long long VerifyAndNormalizeIndex(long long index, size_t length)
		{
			long long signed_view_len = static_cast<long long>(length);
			index = index < 0 ? signed_view_len + index : index;

			if (index >= signed_view_len || index < 0)
			{
				throw std::out_of_range("Index out of range.");
			}

			return index;
		}
	}
}