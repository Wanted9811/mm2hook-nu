#include <modules\mmeffects.h>
using namespace MM2;

/*
	mmVehicleForm
*/
declfield(mmVehicleForm::SphMapTex)(0x6B1D7C);

int mmVehicleForm::ShowDamageToggleKey = DIK_D;
int mmVehicleForm::HeadlightsToggleKey = DIK_L;
int mmVehicleForm::HazardLightsToggleKey = DIK_SLASH;
int mmVehicleForm::LeftTurnSignalToggleKey = DIK_COMMA;
int mmVehicleForm::RightTurnSignalToggleKey = DIK_PERIOD;
int mmVehicleForm::SirenLightsToggleKey = DIK_K;
int mmVehicleForm::BrakeLightsToggleKey = DIK_B;
int mmVehicleForm::ReverseLightsToggleKey = DIK_R;

bool mmVehicleForm::ShowDamage = false;
bool mmVehicleForm::BrakeLightsState = false;
bool mmVehicleForm::ReverseLightsState = false;
bool mmVehicleForm::SirenLightsState = false;

float mmVehicleForm::FrontWheelsAngle = 0.0f;
