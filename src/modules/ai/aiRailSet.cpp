#include "aiRailSet.h"

using namespace MM2;

aiRailSet::aiRailSet()
{
    hook::Thunk<0x556D50>::Call<void>(this);
}

aiRailSet::~aiRailSet()
{
    hook::Thunk<0x556E10>::Call<void>(this);
}

int aiRailSet::GetRoadSide() const
{
    return this->SideA;
}

float aiRailSet::GetAccelFactor() const
{
    return this->CurAccelFactor;
}

void aiRailSet::SetAccelFactor(float value)
{
    this->CurAccelFactor = value;
}

aiPath* aiRailSet::GetCurrentLink() const
{
    return this->CurLink;
}

int aiRailSet::GetCurrentLane() const
{
    return this->CurLane;
}

int aiRailSet::GetNextLane() const
{
    return this->NextLane;
}

int aiRailSet::GetTargetLane() const
{
    return this->TargetLane;
}

float aiRailSet::GetExheedLimit() const
{
    return this->ExheedLimit;
}

float aiRailSet::GetRoadDist() const
{
    return this->RoadDist;
}

void aiRailSet::SetRoadDist(float dist)
{
    this->RoadDist = dist;
}

aiVehicleSpline* aiRailSet::GetNextAmbient(int lane) const
{
    return this->NextAmbient[lane];
}