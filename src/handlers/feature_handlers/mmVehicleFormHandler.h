#pragma once
#include "common.h"
#include "patch.h"
#include "mm2.h"

class mmVehicleFormHandler {
public:
	MM2::mmVehicleForm* Construct();
	void Destruct();
	void Cull();
	void SetShape(LPCSTR basename, LPCSTR lodName, LPCSTR shadowModelName, MM2::Vector3* unknown);
	static void Install();
};
