#pragma once
#include <mm2_common.h>
#include "aiVehicle.h"

namespace MM2
{
    // Forward declarations
    class aiPath;

    // External declarations
    extern class aiIntersection;
    extern class aiPedestrian;

    // Class definitions

    class aiPath {
    public:
        static const int FLAG_DIVIDED = 0x1;
        static const int FLAG_ALLEYWAY = 0x2;
        static const int FLAG_FREEWAY = 0x4;
        static const int FLAG_FLAT = 0x8;
    private:
		int field_0;
		int field_4;
		short numSections;
		short id;
		short flags;
		short numRooms;
		short* rooms;
		float halfWidth;
		float baseSpeedLimit;
		short numPedestrians;
		aiPedestrian* pedestrians;
		int numSharpTurns;
		Matrix34** sharpTurns;
		int field_2C;
		aiPath* nextAmbientPath;
        aiPath* nextPedestrianPath;
		short lNumLanes;
		short lNumCableCars;
		short lNumSubways;
		short lNumSidewalks;
        short lAmbientType;
		float* lLaneDistances;
		float* lOuterDistances;
		float lLaneLengths[10];
		Vector3* lLaneVertices;
		Vector3* lCableCarVertices;
		Vector3* lSubwayVertices;
		Vector3* lBoundaryVertices;
		short* lAmbientsCount;
		aiVehicleSpline** lSplines;
		aiVehicleSpline** lAmbients;
		aiObstacle** lVehicles;
		aiObstacle** lBangers;
		aiObstacle** lPedestrians;
		short rNumLanes;
		short rNumCableCars;
		short rNumSubways;
		short rNumSidewalks;
		short rAmbientType;
		float* rLaneDistances;
		float* rOuterDistances;
		float rLaneLengths[10];
		Vector3* rLaneVertices;
		Vector3* rCableCarVertices;
		Vector3* rSubwayVertices;
		Vector3* rBoundaryVertices;
		short* rAmbientsCount;
		aiVehicleSpline** rSplines;
		aiVehicleSpline** rAmbients;
		aiObstacle** rVehicles;
		aiObstacle** rBangers;
		aiObstacle** rPedestrians;
        float* rSectionDist;
		Vector3* sectionVerts;
		Vector3* sectionOriX;
		Vector3* sectionOriY;
		Vector3* sectionOriZ;
		Vector3* tangent;
		aiIntersection* lIntersection;
        short lInterUnk1;
        short lInterVehicleRule;
        short lInterRoadIdx;
		short lInterUnk4;
        Vector3 lInterTrafficLightOrigin;
        Vector3 lInterTrafficLightAxis;
		aiIntersection* rIntersection;
		short rInterUnk1;
		short rInterVehicleRule;
		short rInterRoadIdx;
		short rInterUnk4;
		Vector3 rInterTrafficLightOrigin;
		Vector3 rInterTrafficLightAxis;
        short allwaysGo;
        short allwaysStop;
    private:
        //lua stuff
        std::tuple<int, float> luaIsPosOnRoad(Vector3 const& pos, float margin) const;
        Vector3 centerPositionLua(float distanceAlongPath);
        int GetBangers(lua_State* L, int section, int side);
        int GetVehicles(lua_State* L, int section, int side);
        int GetPedestrians(lua_State* L, int section, int side);
    public:
        aiPath(void)                                        DONOTCALL;
        aiPath(const aiPath &&)                             DONOTCALL;

        float GetBaseSpeedLimit() const;
        int GetId() const;
        int GetFlags() const;
        aiIntersection* GetIntersection(int num) const;
		aiVehicleSpline* GetAmbient(int lane, int side) const;
		int GetAmbientCount(int lane, int side) const;
        int GetSidewalkCount(int side) const;
        int GetLaneCount(int side) const;
        float GetLaneDistances(int lane, int side) const;
        Vector3 GetCableCarVertex(int section, int side) const;
        Vector3 GetSubwayVertex(int section, int side) const;
        Vector3 GetLaneVertex(int section, int lane, int side) const;
        Vector3 GetSidewalkVertex(int section, int lane, int side) const;
        Vector3 GetCenterVertex(int section) const;
        Vector3 GetSideDirection(int section) const;
        Vector3 GetUpDirection(int section) const;
        Vector3 GetForwardDirection(int section) const;
        Vector3 GetTangent(int section) const;
        Vector3 GetLeftBoundary(int section) const;
        Vector3 GetRightBoundary(int section) const;
        float GetWidth() const;
        int GetRoomCount() const;
        int GetRoomId(int index) const;
        aiPedestrian* GetPedestrians();
        void RemovePedestrian(aiPedestrian* ped);

        /*
            aiPath
        */
        //AGE_API float SharpTurnAngle(int turnIndex, bool oppositeWinding) const;
        //AGE_API const Vector3 & SharpTurnCenter(int turnIndex, bool oppositeWinding) const;
        //AGE_API float SharpTurnDir(int turnIndex, bool oppositeWinding) const;
        //AGE_API const Vector3& SharpTurnStartDir(int turnIndex, bool oppositeWinding) const;
        //AGE_API const Vector3& SharpTurnEndDir(int turnIndex, bool oppositeWinding) const;
        

        AGE_API void AddAmbVehicle(aiVehicleSpline* spline, int lane, float dist, int side);
        AGE_API void RemoveAmbVehicle(aiVehicleSpline* spline, int lane, int side);
        AGE_API float CenterDist(Vector3 const& pos) const;
        AGE_API float CenterLength(int startIdx, int endIdx) const;
        AGE_API void CenterPosition(float distanceAlongPath, Vector3& outPos);
        AGE_API int CenterIndex(float distance) const;
        AGE_API void ClearAmbients();
        AGE_API void ClearPeds();
        AGE_API bool HasCableCarLine(int roadSide) const;
        AGE_API bool HasSubwayLine(int roadSide) const;
        AGE_API float GetHeading(float distanceWithinSection, int section, int roadSide) const;
        AGE_API int IsPosOnRoad(Vector3 const& pos, float margin, float* outDistanceFromCenter) const;
        AGE_API int NumVehiclesAfterDist(int lane, float distanceAlongPath, int roadSide) const;
        AGE_API int NumVerts() const;
        AGE_API int Index(Vector3 const& pos) const;
        AGE_API int Lane(Vector3 const& pos, int roadSide) const;
        AGE_API void UpdatePedestrians();
        AGE_API void UpdateAmbients();
        AGE_API int RoadVertice(Vector3 const& position, int side) const;
        AGE_API float SubSectionLength(int sectionBegin, int sectionEnd, int side);
        AGE_API bool Direction(Matrix34 const& matrix) const;
        AGE_API bool IsOneWay() const;
        void Draw() const;
        void DrawNormals() const;
        void DrawId() const;

        static void BindLua(LuaState L);
    };

    ASSERT_SIZEOF(aiPath, 0x164);
}