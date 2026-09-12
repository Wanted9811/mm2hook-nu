#include "mmVehicleFormHandler.h"

using namespace MM2;

/*
	mmVehicleFormHandler
*/

mmVehicleForm* mmVehicleFormHandler::Construct()
{
	auto form = reinterpret_cast<mmVehicleForm*>(this);
	new(form) mmVehicleForm();
	return form;
}

void mmVehicleFormHandler::Destruct()
{
	auto form = reinterpret_cast<mmVehicleForm*>(this);
	form->mmVehicleForm::~mmVehicleForm();
}

void mmVehicleFormHandler::Cull()
{
	auto form = reinterpret_cast<mmVehicleForm*>(this);
	form->mmVehicleForm::Cull();
}

void mmVehicleFormHandler::SetShape(LPCSTR basename, LPCSTR lodName, LPCSTR shadowModelName, Vector3* unknown)
{
	auto form = reinterpret_cast<mmVehicleForm*>(this);
	form->mmVehicleForm::SetShape(basename, lodName, shadowModelName, unknown);
}

void mmVehicleFormHandler::Install() {
	ConfigValue<int> cfgShowDamageToggleKey("ShowDamageToggleKey", 32);
	ConfigValue<int> cfgHeadlightsToggleKey("HeadlightsToggleKey", 38);
	ConfigValue<int> cfgHazardLightsToggleKey("HazardLightsToggleKey", 53);
	ConfigValue<int> cfgLeftTurnSignalToggleKey("LeftTurnSignalToggleKey", 51);
	ConfigValue<int> cfgRightTurnSignalToggleKey("RightTurnSignalToggleKey", 52);
	ConfigValue<int> cfgSirenLightsToggleKey("SirenLightsToggleKey", 37);
	ConfigValue<int> cfgBrakeLightsToggleKey("BrakeLightsToggleKey", 48);
	ConfigValue<int> cfgReverseLightsToggleKey("ReverseLightsToggleKey", 19);
	ConfigValue<float> cfgFrontWheelsAngle("FrontWheelsAngle", 0.0f);

	mmVehicleForm::ShowDamageToggleKey = cfgShowDamageToggleKey.Get();
	mmVehicleForm::HeadlightsToggleKey = cfgHeadlightsToggleKey.Get();
	mmVehicleForm::HazardLightsToggleKey = cfgHazardLightsToggleKey.Get();
	mmVehicleForm::LeftTurnSignalToggleKey = cfgLeftTurnSignalToggleKey.Get();
	mmVehicleForm::RightTurnSignalToggleKey = cfgRightTurnSignalToggleKey.Get();
	mmVehicleForm::SirenLightsToggleKey = cfgSirenLightsToggleKey.Get();
	mmVehicleForm::BrakeLightsToggleKey = cfgBrakeLightsToggleKey.Get();
	mmVehicleForm::ReverseLightsToggleKey = cfgReverseLightsToggleKey.Get();
	mmVehicleForm::FrontWheelsAngle = cfgFrontWheelsAngle.Get();

	InstallCallback("mmVehicleForm::Construct", "Placement new for mmVehicleForm.",
		&Construct, {
			cb::push(0x4F58F2), // VehicleSelectBase::InitCarSelection
		}
	);

	InstallCallback("mmVehicleForm::Destruct", "Placement delete for mmVehicleForm.",
		&Destruct, {
			cb::push(0x4F58ED), // VehicleSelectBase::InitCarSelection
			cb::push(0x4F7A16), // mmVehicleForm::`vector deleting destructor'
			cb::call(0x4F7A3D), // mmVehicleForm::`vector deleting destructor'
			cb::call(0x5343F6), // mmVehicleForm::`scalar deleting destructor'
		}
	);

	InstallVTableHook("mmVehicleForm::Cull",
		&Cull, {
			0x5B5390,
		}
	);

	InstallCallback("mmVehicleForm::SetShape", "Use our SetShape function.",
		&SetShape, {
			cb::call(0x4F5B70),
		}
	);
}
