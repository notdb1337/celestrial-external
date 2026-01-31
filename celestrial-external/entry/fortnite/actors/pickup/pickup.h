#pragma once
#include <windows.h>
#include <cstdint>

#include <entry/fortnite/sdk/offsets/offsets.h>
#include <entry/fortnite/sdk/structs/structs.h>
#include <entry/fortnite/sdk/matrix/matrix.h>
#include <entry/fortnite/sdk/math/math.h>
#include <entry/fortnite/sdk/enums/enums.h>

namespace actors::pickup {
	std::string get_item_name( sdk::structs::pickup current_pickup );
}