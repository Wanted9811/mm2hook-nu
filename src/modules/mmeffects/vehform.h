#pragma once
#include <mm2_common.h>
#include <modules\node\node.h>
#include <modules\effects\damage.h>
#include <modules\lights\light.h>
#include <modules\vehicle\siren.h>

namespace MM2
{
    // Forward declarations
    class mmVehicleForm;
    
    // External declarations
    extern class modStatic;
    extern class modShader;
    extern class gfxTexture;
    
    enum LightType
    {
        Headlight,
        Taillight,
        ReverseLight,
        BrakeLight
    };

    // Class definitions
    class mmVehicleForm : public asNode {
    public:
		//constants
        static const int MAX_MODELS_COUNT = 128;
        static const int MAX_WHEELS_COUNT = 8;

        //keybinds
        static int ShowDamageToggleKey;
        static int HeadlightsToggleKey;
        static int HazardLightsToggleKey;
        static int LeftTurnSignalToggleKey;
        static int RightTurnSignalToggleKey;
        static int SirenLightsToggleKey;
        static int BrakeLightsToggleKey;
        static int ReverseLightsToggleKey;

		//states
        static bool ShowDamage;
        static bool BrakeLightsState;
        static bool ReverseLightsState;
        static bool SirenLightsState;

        //options
        static float FrontWheelsAngle;
    private:
        modStatic* BodyModel;
        modStatic* ShadowModel;
        modStatic** WheelModels;
        modShader** pShaders;
        Vector3* WheelPositions;
        int MiscModelCount;
        modStatic** MiscModels;
        Vector3* MiscModelPositions;
        int Variant;
        int* pVariant;
        int ShadingColor;
        int ShadersCount;
        // These are unused fields by default, but we're gonna use them for extra options and rendering purposes
		char** MiscModelNames;
        Matrix34* MiscModelMatrices;
        ltLight** CustomLights;
        vehSiren* Siren;
        modShader** DamageShaders;
        modStatic* BodyDamageModel;
        bool HasDamageTextures;
        int WheelCount;
    private:
        static hook::Type<gfxTexture*> SphMapTex;
    public:
        int GetVariant();
        Matrix34 GetMatrix();
		modShader* GetShader(int variant);
        modStatic* GetModel(int index);
        Matrix34 GetModelMatrix(int index);
		Vector3 GetModelPosition(int index);
		int GetModelId(const char* modelName) const;
		int GetModelCount(const char* modelGroup) const;
        bool IsDamageVisible() const;
    public:
        ANGEL_ALLOCATOR

        AGE_API mmVehicleForm();
        AGE_API ~mmVehicleForm();

        /*
            asNode virtuals
        */
        virtual AGE_API void Cull() override;
        virtual AGE_API void Update() override;

        AGE_API void SetShape(LPCSTR basename, LPCSTR lodName, LPCSTR shadowModelName, Vector3* unknown);

        /*
			Custom additions
        */
        void InitCustomLights(int lightTypeCount);
        void InitCustomLight(int lightType, const char* lightGroup);
		void DrawReflected(modStatic* model, modShader* shaders, const Matrix34& matrix, bool reflected = true);
		void DrawHeadlights(bool rotate);
		void DrawTaillights();
        void DrawReverseLights();
        void DrawBrakeLights();
		void DrawSirenlights();
        void DrawGlow();

        static void BindLua(LuaState L);
    };

    // Lua initialization

}