#pragma once
#include <mm2_common.h>
#include <modules\level\inst.h>
#include <modules\lights\light.h>
#include <modules\effects\damage.h>
#include <modules\vehicle\breakable.h>
#include "aiRailSet.h"

namespace MM2
{
    // Forward declarations
    class aiObstacle;
    class aiObstacleLuaIterator;
    class aiVehicle;
    class aiVehicleSpline;
    class aiVehicleInstance;
    
    // External declarations
    extern class aiPath;
    extern class aiMap;
    extern class aiVehicleInstance;
    extern class dgPhysEntity;
    extern class phBound;
    extern class aiVehicleData;

    // Class definitions
    class aiVehicleInstance : public lvlInstance {
    public:
        static int AmbientHeadlightStyle;
    private:
        aiVehicleSpline* Spline;
        short RandomId;
        byte SignalState;
        short LOD;
        short Variant;
        vehBreakableMgr* BreakableMgr;
        Vector3 HeadlightPosition;
        Vector3 VehiclePosition;
    public:
        mmDamage* Damage;
		bool HasDamageTex;
        bool IsEmergency;
        bool CustomGlowState;
        bool DoubleSidedCulling;
        ltLight** CustomLights;
        Vector3** CustomLightPositions;
        Vector3 ExtraFrontWheelPositions[2];
		Vector3 FndrOffsets[8];
    private:
        Vector3 getSurfaceColorLua(modStatic* model);
    public:
        LEVEL_ALLOCATOR

        AGE_API aiVehicleInstance(aiVehicleSpline* spline, char* basename);

        //properties
        aiVehicleSpline* GetSpline();
        vehBreakableMgr* GetGenBreakableMgr();
        int GetVariant() const;
        
        //overrides
        AGE_API void Reset() override;
        AGE_API Vector3 const& GetPosition() override;
        AGE_API Matrix34 const& GetMatrix(Matrix34& a1) override;
        AGE_API void SetMatrix(Matrix34 const& a1) override;
        AGE_API void SetVariant(int variant) override;
        AGE_API dgPhysEntity* GetEntity() override;
        AGE_API dgPhysEntity* AttachEntity() override;
        AGE_API void Detach() override;
        AGE_API void Draw(int lod) override;
        AGE_API void DrawShadow() override;
        AGE_API void DrawShadowMap() override;
        AGE_API void DrawGlow() override;        
        AGE_API void DrawReflected(float intensity) override;
        AGE_API void DrawReflectedParts(int lod) override;
        AGE_API unsigned int SizeOf() override;
        AGE_API phBound* GetBound(int a1) override;
        
        //members
        aiVehicleData* GetData();
        AGE_API void DrawPart(modStatic* model, const Matrix34& matrix, modShader* shaders, int unused);
        AGE_API void InitBreakable(const char* basename, const char* breakableName, int geomId);
        AGE_API void SetColor();

        //helpers
        void DrawPartReflected(int lod, int geomId, const Matrix34& matrix, modShader* shaders, float intensity, bool reflected);
        void DrawPartShadowed(int lod, int geomId, const Matrix34& matrix, modShader* shaders, float intensity);
        void DrawPart(int lod, int geomId, const Matrix34& matrix, modShader* shaders);
        void DrawPart(modStatic* model, const Matrix34& matrix, modShader* shaders);
        void DrawHeadlights();
        void InitBreakable(const char* basename, const char* breakableName);
        void InitCustomLights(int lightTypeCount);
        void InitCustomLight(int lightType, const char* basename, const char* lightGroup);
        void GetSurfaceColor(modStatic* model, Vector3& outColor);
        int GetSignalClock();
		bool HasDamageTextures();
        Matrix34 GetWheelMatrix(int num);
        Matrix34 GetFenderMatrix(int num);
        Matrix34 GetWheelShadowMatrix(int num, const Matrix34& shadowMatrix);
        Matrix34 GetFenderShadowMatrix(int num, const Matrix34& shadowMatrix);
        ltLight* GetCustomLight(int lightType, int index);
        Vector3 GetCustomLightPosition(int lightType, int index);
        Vector3 GetWheelPosition(int num);
		Vector3 GetFenderOffset(int num) const;
		void SetFenderOffset(int num, const Vector3& offset);

        //lua
        static void BindLua(LuaState L);
    };

    class aiObstacle {
    private:
        aiObstacle* Next;
    private:
        bool luaDrivable() { return Drivable() == TRUE; }
        bool luaInAccident() { return InAccident() == TRUE; }
        Vector3 luaPosition() { Vector3 p = Vector3::ORIGIN; this->Position(p); return p; }
    public:
        aiObstacle(void)                                    {};
        aiObstacle(const aiObstacle&&)                      {};

        aiObstacle* GetNext()                               { return this->Next; }

        virtual BOOL InAccident(void);
        virtual void Position(Vector3& a1)                  PURE;
        virtual float Speed(void)                           PURE;
        virtual float BreakThreshold(void);
        virtual BOOL Drivable(void);
        virtual int CurrentRoadIdx(aiPath** a1, const bool* a2, int* a3)    
                                                            PURE;
        virtual int CurrentRdVert(void)                     
                                                            PURE;
        virtual void PreAvoid(const Vector3& a1, const Vector3& a2, float a3, Vector3& a4, Vector3& a5)
                                                            PURE;
        virtual float IsBlockingTarget(const Vector3& a1, const Vector3& a2, float a3, float a4)  
                                                            PURE;

        //lua
        static void BindLua(LuaState L);
    };

    class aiObstacleLuaIterator : public CppFunctor
    {
    private:
        aiObstacle* obstacle;
    public:
        aiObstacleLuaIterator(aiObstacle* obstacle)
        {
            this->obstacle = obstacle;
        }

        virtual ~aiObstacleLuaIterator()
        {
        }

        virtual int run(lua_State* L) override
        {
            if (this->obstacle)
            {
                LuaState(L).push(this->obstacle);
                this->obstacle = this->obstacle->GetNext();
                return 1;
            }
            else
            {
                return 0;
            }
        }
    };

    class aiVehicle : public aiObstacle {
    private:
        __int16 Id;
        __int16 FID;
        aiVehicle* NextAtStopSign;
    public:
        aiVehicle(void)                                     {};
        ~aiVehicle()                       {};

        int GetId() const;

        void PreAvoid(const Vector3& a1, const Vector3& a2, float a3, Vector3& a4, Vector3& a5) override;
        float IsBlockingTarget(const Vector3& a1, const Vector3& a2, float a3, float a4) override;
        
        virtual void Update(void);
        virtual void Reset(void);
        virtual int Type(void)                              PURE;
        virtual Matrix34 & GetMatrix(void) const            PURE;
        virtual float FrontBumperDistance(void)             PURE;
        virtual float BackBumperDistance(void)              PURE;
        virtual float LSideDistance(void)                   PURE;
        virtual float RSideDistance(void)                   PURE;
        virtual int CurrentLane(void)                       PURE;
        virtual int CurrentRoadId(void)                     PURE;
        virtual void DrawId(void) const                     PURE;
        virtual void ReplayDebug(void);

        //lua
        static void BindLua(LuaState L);
    };

    // Lua initialization

}