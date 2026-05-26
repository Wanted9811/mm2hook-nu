#pragma once
#include <mm2_common.h>

namespace MM2
{
    // Forward declarations
    class aiRailSet;

    // External declarations
    extern class aiPath;
    extern class aiVehicleSpline;

    // Class definitions
    class aiRailSet {
    private:
        float BackBumperDist;
        float FrontBumperDist;
        float LSideDist;
        float RSideDist;
        short EnterInt;
        short field_12;
        float RoadDist;
        float ResumeDist;
        float SubSectionDist;
        float TurnDist;
        float LaneRandomness;
        short WaitCount;
        short SSIdx;
        short CurLane;
        short NextLane;
        short TargetLane;
        short field_32;
        int RailType;
        aiPath* NextLink;
        aiPath* CurLink;
        short SideA;
        short SideB;
        float CurAccelFactor;
        float ExheedLimit;
        float TargetVelocity;
        float CarReactDist;
        float VehicleAccelFactor;
        float SeparationDist;
        float IntersectionReactDist;
        Vector4 field_60;
        Vector4 field_70;
        aiVehicleSpline* NextAmbient[4];
        aiVehicleSpline* PrevAmbient[4];
    public:
        aiRailSet();
        ~aiRailSet();

        int GetRoadSide() const;
        float GetAccelFactor() const;
        void SetAccelFactor(float value);
        aiPath* GetCurrentLink() const;
        int GetCurrentLane() const;
        int GetNextLane() const;
        int GetTargetLane() const;
        float GetExheedLimit() const;
        float GetRoadDist() const;
        void SetRoadDist(float dist);
        aiVehicleSpline* GetNextAmbient(int lane) const;
    };

	ASSERT_SIZEOF(aiRailSet, 0xA0);
}