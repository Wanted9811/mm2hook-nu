#include "aiVehicle.h"
#include "aiMap.h"
#include <modules\gfx\rstate.h>
#include <modules\city\citylevel.h>
#include <modules\mmcityinfo\state.h>

namespace MM2
{
    /*
        aiVehicleInstance
    */

    const float BlurSpeed = 20.0f;

    // Properties
    aiVehicleSpline* aiVehicleInstance::GetSpline()
    {
        return this->Spline;
    }

    vehBreakableMgr* aiVehicleInstance::GetGenBreakableMgr()
    {
        return this->BreakableMgr;
    }

    int aiVehicleInstance::GetVariant() const
    {
        return this->Variant;
    }

    void aiVehicleInstance::DrawPartReflected(int lod, int geomId, const Matrix34& matrix, modShader* shaders, float intensity, bool reflected)
    {
        if (reflected)
        {
            auto model = this->GetGeom(lod, geomId);
            if (model != nullptr)
            {
                auto reflectionMap = lvlLevel::GetSingleton()->GetEnvMap(this->GetRoomId(), this->GetPosition(), intensity);
                if (reflectionMap != nullptr)
                {
                    modShader::BeginEnvMap(reflectionMap, matrix);
                    model->DrawEnvMapped(shaders, reflectionMap, intensity);
                    modShader::EndEnvMap();
                }
            }
        }
    }

    void aiVehicleInstance::DrawPartShadowed(int lod, int geomId, const Matrix34& matrix, modShader* shaders, float intensity)
    {
        auto model = this->GetGeom(lod, geomId);
        if (model != nullptr)
        {
            gfxRenderState::SetWorldMatrix(matrix);
            model->DrawShadowed(shaders, intensity);
        }
    }

    void aiVehicleInstance::DrawPart(modStatic* model, const Matrix34& matrix, modShader* shaders)
    {
        gfxRenderState::SetWorldMatrix(matrix);
        model->Draw(shaders);
    }

    void aiVehicleInstance::DrawPart(int lod, int geomId, const Matrix34& matrix, modShader* shaders)
    {
        auto model = this->GetGeom(lod, geomId);
        if (model != nullptr)
            DrawPart(model, matrix, shaders);
    }

    void aiVehicleInstance::DrawHeadlights()
    {
        modStatic* headlight0 = this->GetGeomEntry(this->GetGeomId("headlight0"));
        if (headlight0 == nullptr || this->CustomGlowState)
            return;

        ltLight::DrawGlowBegin();

        auto light = (*aiVehicleManager::Instance)->GetSharedLight();
        auto lightPos = this->HeadlightPosition;

        Matrix34 vehicleMatrix = this->Spline->GetMatrix();
        light->Direction = Vector3(-vehicleMatrix.m20, -vehicleMatrix.m21, -vehicleMatrix.m22);

        //draw HEADLIGHT0
        light->Position = vehicleMatrix.Transform(lightPos);
        light->DrawGlow(static_cast<Vector3>(gfxRenderState::GetCameraMatrix().GetRow(3)));

        //draw HEADLIGHT1
        modStatic* headlight1 = this->GetGeomEntry(this->GetGeomId("headlight1"));
        if (headlight1 != nullptr)
        {
            lightPos.X *= -1.0f;
            light->Position = vehicleMatrix.Transform(lightPos);
            light->DrawGlow(static_cast<Vector3>(gfxRenderState::GetCameraMatrix().GetRow(3)));
        }

        ltLight::DrawGlowEnd();
    }

    void aiVehicleInstance::InitBreakable(const char* basename, const char* breakableName)
    {
        int geomId = this->GetGeomId(breakableName);
        if (geomId < 0)
            return;

        InitBreakable(basename, breakableName, geomId);
    }

    void aiVehicleInstance::InitCustomLights(int lightTypeCount)
    {
        if (this->CustomLights)
        {
            for (int i = 0; i < lightTypeCount; ++i)
            {
                if (this->CustomLights[i])
                {
                    delete[] this->CustomLights[i];
                    this->CustomLights[i] = nullptr;
                }
            }
            delete[] this->CustomLights;
            this->CustomLights = nullptr;
        }
        if (this->CustomLightPositions)
        {
            for (int i = 0; i < lightTypeCount; ++i)
            {
                if (this->CustomLightPositions[i])
                {
                    delete[] this->CustomLightPositions[i];
                    this->CustomLightPositions[i] = nullptr;
                }
            }
            delete[] this->CustomLightPositions;
            this->CustomLightPositions = nullptr;
        }
        if (lightTypeCount > 0)
        {
            this->CustomLights = new ltLight * [lightTypeCount];
            this->CustomLightPositions = new Vector3 * [lightTypeCount];
        }
    }

    void aiVehicleInstance::InitCustomLight(int lightType, const char* basename, const char* lightGroup)
    {
        Matrix34 outMatrix = Matrix34::I;

        int lightCount = this->GetGeomCount(lightGroup);
        if (lightCount > 0)
        {
            this->CustomLights[lightType] = new ltLight[lightCount];
            this->CustomLightPositions[lightType] = new Vector3[lightCount];

            for (int i = 0; i < lightCount; i++)
            {
                string_buf<32> lightName("%s%d", lightGroup, i);
                auto lightGeom = this->GetGeom(3, this->GetGeomId(lightName));
                if (lightGeom == nullptr)
                    continue;

                GetPivot(outMatrix, basename, lightName);
                this->CustomLights[lightType][i].Type = 1;
                this->CustomLights[lightType][i].SpotExponent = 3.0f;
                this->GetSurfaceColor(lightGeom, this->CustomLights[lightType][i].Color);
                this->CustomLights[lightType][i].EnableElectric = true;
                this->CustomLightPositions[lightType][i] = outMatrix.GetRow(3);
            }
        }
    }

    Vector3 aiVehicleInstance::getSurfaceColorLua(modStatic* model)
    {
        Vector3 outColor = Vector3::ORIGIN;
        GetSurfaceColor(model, outColor);
        return outColor;
    }

    void aiVehicleInstance::GetSurfaceColor(modStatic* model, Vector3& outColor)
    {
        if (model == nullptr)
            return;

		auto shaders = this->GetShader(this->Variant);
		outColor = static_cast<Vector3>(shaders[model->GetShaderIndex(0)].GetMaterial()->Diffuse);
    }

    int aiVehicleInstance::GetSignalClock()
    {
        return (aiVehicleManager::SignalClock + (int)this->RandomId) & 8;
	}

    bool aiVehicleInstance::HasDamageTextures()
    {
        auto shaders = this->GetShader(this->Variant);
        for (int i = 0; i < this->GetShaderCount(); i++)
        {
			auto shader = &shaders[i];
            if (shader != nullptr && shader->GetTexture() != nullptr)
            {
                if (shader->GetTextureName() != NULL)
                {
					char textureName[128];
					strcpy_s(textureName, shader->GetTextureName());

					char* find = strrchr(textureName, '_');
                    if (!find || _strcmpi(find, "_dmg"))
                    {
                        strcat_s(textureName, "_dmg");

                        gfxTexture* damageTexture = gfxGetTexture(textureName);
                        if (damageTexture)
                        {
                            return true;
                        }
                    }
				}
            }
        }
		return false;
    }

    Matrix34 aiVehicleInstance::GetWheelMatrix(int num)
    {
        Matrix34 whlMatrix = Matrix34::I;

        auto active = (aiVehicleActive*)this->GetEntity();
        if (active != nullptr)
        {
            if (num < 4)
            {
                return active->GetWheel(num)->GetMatrix();
            }
            else
            {
                int id = (num < 6) ? (num - 2) : (num - 6);
                auto wheel = active->GetWheel(id);
                whlMatrix.Set(wheel->GetMatrix());
                whlMatrix.SetRow(3, whlMatrix.GetRow(3) + this->Spline->GetMatrix().Transform3x3(this->GetWheelPosition(num) - wheel->GetPosition()));
            }
        }
        else
        {
            whlMatrix.SetRow(3, this->GetWheelPosition(num));
            whlMatrix.RotateX(-this->Spline->GetTireRotation());
            whlMatrix.Dot(this->Spline->GetMatrix());
        }
        
        return whlMatrix;
    }

    Matrix34 aiVehicleInstance::GetFenderMatrix(int num)
    {
        Matrix34 fndrMatrix = Matrix34::I;

        Matrix34 carMatrix = this->Spline->GetMatrix();
        fndrMatrix.SetRow(1, carMatrix.GetRow(1));

        Matrix34 whlMatrix = this->GetWheelMatrix(num);
        fndrMatrix.SetRow(0, whlMatrix.GetRow(0));

        fndrMatrix.m20 = fndrMatrix.m12 * fndrMatrix.m01 - fndrMatrix.m11 * fndrMatrix.m02;
        fndrMatrix.m21 = fndrMatrix.m02 * fndrMatrix.m10 - fndrMatrix.m12 * fndrMatrix.m00;
        fndrMatrix.m22 = fndrMatrix.m11 * fndrMatrix.m00 - fndrMatrix.m01 * fndrMatrix.m10;

        fndrMatrix.SetRow(3, fndrMatrix.Transform3x3(this->FndrOffsets[num]) + whlMatrix.GetRow(3));

        return fndrMatrix;
    }

    Matrix34 aiVehicleInstance::GetWheelShadowMatrix(int num, const Matrix34& shadowMatrix)
    {
        Matrix34 whlShadowMatrix = Matrix34::I;

        auto active = (aiVehicleActive*)this->GetEntity();
        if (active != nullptr)
        {
            if (num < 4)
            {
                whlShadowMatrix.SetRow(3, active->GetWheel(num)->GetPosition());
            }
            else
            {
                int id = (num < 6) ? (num - 2) : (num - 6);
                auto wheel = active->GetWheel(id);
                whlShadowMatrix.SetRow(3, wheel->GetPosition());
                whlShadowMatrix.SetRow(3, whlShadowMatrix.GetRow(3) + (this->GetWheelPosition(num) - wheel->GetPosition()));
            }
        }
        else
        {
            whlShadowMatrix.SetRow(3, this->GetWheelPosition(num));
            whlShadowMatrix.RotateX(-this->Spline->GetTireRotation());
        }

        whlShadowMatrix.Dot(shadowMatrix);
        return whlShadowMatrix;
    }

    Matrix34 aiVehicleInstance::GetFenderShadowMatrix(int num, const Matrix34& shadowMatrix)
    {
        Matrix34 fndrShadowMatrix = Matrix34::I;
        fndrShadowMatrix.SetRow(3, FndrOffsets[num] + this->GetWheelPosition(num));
        fndrShadowMatrix.Dot(shadowMatrix);
        return fndrShadowMatrix;
    }

    ltLight* aiVehicleInstance::GetCustomLight(int lightType, int index)
    {
        if (this->CustomLights == nullptr || this->CustomLights[lightType] == nullptr)
            return nullptr;
        return &this->CustomLights[lightType][index];
    }

    Vector3 aiVehicleInstance::GetCustomLightPosition(int lightType, int index)
    {
        if (this->CustomLightPositions == nullptr || this->CustomLightPositions[lightType] == nullptr)
            return Vector3::ORIGIN;
        return this->CustomLightPositions[lightType][index];
    }

    Vector3 aiVehicleInstance::GetWheelPosition(int num)
    {
        if (num < 0 || num >= 8)
            return Vector3::ORIGIN;

        if (num < 6)
            return this->GetData()->GetWheelPosition(num);
        else
            return this->ExtraFrontWheelPositions[num - 6];
    }

    Vector3 aiVehicleInstance::GetFenderOffset(int num) const
    {
        if (num < 0 || num >= 8)
            return Vector3::ORIGIN;
        return this->FndrOffsets[num];
	}

    void aiVehicleInstance::SetFenderOffset(int num, const Vector3& offset)
    {
        if (num < 0 || num >= 8)
            return;
        this->FndrOffsets[num] = offset;
	}

    AGE_API aiVehicleInstance::aiVehicleInstance(aiVehicleSpline* spline, char* basename) : lvlInstance()
    {
        this->Spline = spline;

        if (lvlInstance::BeginGeom(basename, "body", 5))
        {
            lvlInstance::AddGeoms(basename, 1);
            lvlInstance::EndGeom();
        }

        this->SetFlag(0xD8);
        this->RandomId = this->GetRandId();
        this->SignalState = 0;
        this->SetSubType(aiVehicleManager::Instance->AddVehicleDataEntry(basename));
        this->IsEmergency = vehCarAudioContainer::IsEmergency(basename);
		this->HasDamageTex = this->HasDamageTextures();
        this->SetColor();
        this->PreLoadShader(this->Variant);

        //create breakables
        this->BreakableMgr = new vehBreakableMgr();
        this->BreakableMgr->SetImpactThreshold(2500.0f);
        this->BreakableMgr->SetLastOneShotEjectVelocity(11.0f);
        this->BreakableMgr->SetEjectVelocity(4.0f);
        this->BreakableMgr->SetVariant(this->Variant);
        this->BreakableMgr->Init(&this->Spline->GetMatrix());

        InitBreakable(basename, "break0");
        InitBreakable(basename, "break1");
        InitBreakable(basename, "break2");
        InitBreakable(basename, "break3");
        InitBreakable(basename, "break01");
        InitBreakable(basename, "break12");
        InitBreakable(basename, "break23");
        InitBreakable(basename, "break03");

        if (this->GetGeomIndex() != 0)
        {
            modStatic* headlight0 = lvlInstance::GetGeomEntry(this->GetGeomId("headlight0"));
            if (headlight0 != nullptr)
            {
                Matrix34 outMatrix;
                GetPivot(outMatrix, basename, "headlight0");
                this->HeadlightPosition = Vector3(outMatrix.m30, outMatrix.m31, outMatrix.m32);
            }
        }

        if (this->HasDamageTex)
        {
            //init Damage
            if (this->Damage != nullptr)
            {
                // delete old Damage
                delete this->Damage;
                this->Damage = nullptr;
            }

            if (this->GetGeomIndex() != 0)
            {
                auto bodyEntry = this->GetGeomBase();
                if (bodyEntry->GetHighLOD() != nullptr)
                {
                    this->Damage = new mmDamage();
                    this->Damage->Init(bodyEntry->GetHighLOD(), bodyEntry->pShaders[this->Variant], bodyEntry->numShaders);
                }
            }
        }

        //load extra front wheel positions
        for (int i = 0; i < 2; i++)
        {
            string_buf<16> whl("whl%d", i + 6);
            auto whlGeom = this->GetGeom(3, this->GetGeomId(whl));
            if (whlGeom == nullptr)
                continue;

            Matrix34 outMatrix = Matrix34::I;
            GetPivot(outMatrix, basename, whl);
            this->ExtraFrontWheelPositions[i] = outMatrix.GetRow(3);
        }

		//load FNDR offsets
        for (int i = 0; i < 8; i++)
        {
            string_buf<16> fndr("fndr%d", i);
			auto fndrGeom = this->GetGeom(3, this->GetGeomId(fndr));
            if (fndrGeom == nullptr)
				continue;

			Vector3 wheelPos = this->GetWheelPosition(i);
            Matrix34 outMatrix = Matrix34::I;
            GetPivot(outMatrix, basename, fndr);
            this->FndrOffsets[i] = outMatrix.GetRow(3) - wheelPos;
            if (i < 2) this->FndrOffsets[i].Y += 0.025f; // Same as in vanilla
		}

        // Hook to allow for custom car initialization
        MM2Lua::OnInitInstance(this, basename, 1);
    }

    //overrides
    AGE_API void aiVehicleInstance::Reset()
    {
        this->SignalState = 0;
        if (this->BreakableMgr != nullptr)
            this->BreakableMgr->Reset();
    }

    AGE_API Vector3 const& aiVehicleInstance::GetPosition()              { return hook::Thunk<0x553030>::Call<Vector3 const&>(this); };
    AGE_API Matrix34 const& aiVehicleInstance::GetMatrix(Matrix34& a1)   { return hook::Thunk<0x553020>::Call<Matrix34 const&>(this, &a1); };
    AGE_API void aiVehicleInstance::SetMatrix(Matrix34 const & a1)       { hook::Thunk<0x553010>::Call<void>(this, a1); }
    
    AGE_API void aiVehicleInstance::SetVariant(int variant)
    {
        this->Variant = static_cast<short>(variant);
        this->GetGenBreakableMgr()->SetVariant(variant);
        this->PreLoadShader(variant);

        if (Damage)
        {
            auto bodyEntry = this->GetGeomBase();
            if (bodyEntry->GetHighLOD() != nullptr)
            {
                delete Damage;
                Damage = new mmDamage();
                Damage->Init(bodyEntry->GetHighLOD(), bodyEntry->pShaders[variant], bodyEntry->numShaders);
            }
        }
    }

    AGE_API dgPhysEntity* aiVehicleInstance::GetEntity()                 { return hook::Thunk<0x552F50>::Call<dgPhysEntity*>(this); };
    AGE_API dgPhysEntity* aiVehicleInstance::AttachEntity()              { return hook::Thunk<0x552FB0>::Call<dgPhysEntity*>(this); };
    AGE_API void aiVehicleInstance::Detach()                             { hook::Thunk<0x552F80>::Call<void>(this); }
        
    AGE_API void aiVehicleInstance::Draw(int lod)
    {
        if (lod < 0 || lod > 3)
            return;
        if (this->GetGeomIndex() == 0)
            return;

        //get shaders
        auto shaders = this->GetShader(this->Variant);

		//get clean shaders if we have damage textures
        if (this->HasDamageTex)
        {
			shaders = this->Damage->GetCleanShaders();
        }

        //get cull mode
        auto prevCullMode = gfxRenderState::GetCullMode();
        if (DoubleSidedCulling)
            gfxRenderState::SetCullMode(D3DCULL_NONE);

        //setup renderer
        Matrix34 vehicleMatrix = this->Spline->GetMatrix();
        gfxRenderState::SetWorldMatrix(vehicleMatrix);

        //draw the body
        modStatic* bodyGeom = this->GetGeom(lod, 0);
        if (bodyGeom != nullptr)
            bodyGeom->DrawNoGlass(shaders);

        //draw breakables
        this->BreakableMgr->Draw(vehicleMatrix, shaders, 3);

        //draw plights
        if (aiMap::GetInstance()->showHeadlights)
            //plighton
            DrawPart(3, this->GetGeomId("plighton"), vehicleMatrix, shaders);
        else
            //plightoff
            DrawPart(3, this->GetGeomId("plightoff"), vehicleMatrix, shaders);

        //draw wheels and fenders (only in H LOD)
        if (lod == 3)
        {
			//FNDR0-7
            for (int i = 0; i < 8; i++)
            {
				string_buf<16> fndr("fndr%d", i);
                int fndrId = this->GetGeomId(fndr);
                auto fndrGeom = this->GetGeom(3, fndrId);
                if (fndrGeom != nullptr)
                {
                    DrawPart(3, fndrId, this->GetFenderMatrix(i), shaders);
				}
            }

            //(S)WHL0-7
            for (int i = 0; i < 8; i++)
            {
                string_buf<16> swhl("swhl%d", i);
                string_buf<16> whl("whl%d", i);
                int swhlId = this->GetGeomId(swhl);
                int whlId = this->GetGeomId(whl);
                auto swhlGeom = this->GetGeom(3, swhlId);
                if (this->Spline->GetSpeed() >= BlurSpeed && swhlGeom != nullptr && vehCarModel::EnableSpinningWheels)
                {
                    DrawPart(3, swhlId, this->GetWheelMatrix(i), shaders);
                }
                else
                {
                    DrawPart(3, whlId, this->GetWheelMatrix(i), shaders);
                }
            }
        }

        // Hook to allow for custom car drawing
        MM2Lua::OnDraw(this, lod, 1);

        // Set back previous cull mode
        if (DoubleSidedCulling)
            gfxRenderState::SetCullMode(prevCullMode);
    }

    AGE_API void aiVehicleInstance::DrawShadow()
    {
        Matrix34 shadowMatrix = Matrix34();
        Matrix34 vehicleMatrix = this->Spline->GetMatrix();

        //get shaders
        auto shaders = this->GetShader(this->Variant);

        if (vehCarModel::Enable3DShadows <= 2
            || MMSTATE->TimeOfDay == 3
            || MMSTATE->WeatherType != 0
            || lvlLevel::GetSingleton()->GetRoomInfo(this->GetRoomId())->Flags & static_cast<int>(RoomFlags::Subterranean))
        {
            // draw drop shadow
            modStatic* shadow = this->GetGeom(3, this->GetGeomId("shadow"));
            if (shadow != nullptr)
            {
                if (lvlInstance::ComputeShadowMatrix(shadowMatrix, this->GetRoomId(), vehicleMatrix))
                {
                    gfxRenderState::SetWorldMatrix(shadowMatrix);
                    shadow->Draw(shaders);
                }
            }
            return;
        }

        auto timeWeather = cityLevel::GetCurrentLighting();

        bool prevLighting = gfxRenderState::SetLighting(true);

        //invert model faces
        auto prevCullMode = gfxRenderState::GetCullMode();
        gfxRenderState::SetCullMode(D3DCULL_CCW);

        //get clean shaders if we have damage textures
        if (this->HasDamageTex)
        {
            shaders = this->Damage->GetCleanShaders();
        }

        //get model
        modStatic* model = this->GetGeomBase()->GetHighestLOD();

        if (model != nullptr)
        {
            if (lvlInstance::ComputeShadowProjectionMatrix(shadowMatrix, this->GetRoomId(), timeWeather->KeyPitch, timeWeather->KeyHeading, vehicleMatrix, this))
            {
                gfxRenderState::SetWorldMatrix(shadowMatrix);
                float intensity = ComputeShadowIntensity(timeWeather->KeyColor);
                model->DrawShadowed(shaders, intensity);

                //draw breakables
                this->BreakableMgr->DrawShadowed(shadowMatrix, shaders, intensity);

                //draw plights
                if (aiMap::GetInstance()->showHeadlights)
                    //plighton
                    DrawPartShadowed(3, this->GetGeomId("plighton"), shadowMatrix, shaders, intensity);
                else
                    //plightoff
                    DrawPartShadowed(3, this->GetGeomId("plightoff"), shadowMatrix, shaders, intensity);

                //draw fenders
                for (int i = 0; i < 8; i++)
                {
                    string_buf<16> fndr("fndr%d", i);
                    int fndrGeomId = this->GetGeomId(fndr);
                    auto fndrGeom = this->GetGeom(3, fndrGeomId);
                    if (fndrGeom != nullptr)
                    {
                        DrawPartShadowed(3, fndrGeomId, this->GetFenderShadowMatrix(i, shadowMatrix), shaders, intensity);
                    }
                }

                //draw wheels
                for (int i = 0; i < 8; i++)
                {
                    string_buf<16> whl("whl%d", i);
                    int whlGeomId = this->GetGeomId(whl);
                    auto whlGeom = this->GetGeom(3, whlGeomId);
                    if (whlGeom != nullptr)
                    {
                        DrawPartShadowed(3, whlGeomId, this->GetWheelShadowMatrix(i, shadowMatrix), shaders, intensity);
                    }
                }

                // Hook to allow for custom car shadow drawing
                MM2Lua::OnDrawShadow(this, shadowMatrix, intensity, 1);
            }
        }

        //revert model faces back
        gfxRenderState::SetCullMode(prevCullMode);
        gfxRenderState::SetLighting(prevLighting);
    }

    AGE_API void aiVehicleInstance::DrawShadowMap()
    {
        hook::Thunk<0x552F30>::Call<void>(this);
    }

    AGE_API void aiVehicleInstance::DrawGlow()
    {
        if (this->GetGeomIndex() == 0)
            return;

        //setup renderer
        Matrix34 vehicleMatrix = this->Spline->GetMatrix();
        gfxRenderState::SetWorldMatrix(vehicleMatrix);

        //get shaders
        auto shaders = this->GetShader(this->Variant);

        //get objects
        modStatic* hlight = this->GetGeomEntry(this->GetGeomId("hlight"));
        modStatic* tlight = this->GetGeomEntry(this->GetGeomId("tlight"));
        modStatic* slight0 = this->GetGeomEntry(this->GetGeomId("slight0"));
        modStatic* slight1 = this->GetGeomEntry(this->GetGeomId("slight1"));
        modStatic* blight = this->GetGeomEntry(this->GetGeomId("blight"));
        modStatic* tslight0 = this->GetGeomEntry(this->GetGeomId("tslight0"));
        modStatic* tslight1 = this->GetGeomEntry(this->GetGeomId("tslight1"));

        //get lights stuff
        float accel = this->Spline->GetRailSet()->GetAccelFactor();
        float speed = this->Spline->GetSpeed();

        //draw blight
        if (blight != nullptr)
        {
            if (accel < 0.f || speed == 0.f)
                blight->Draw(shaders);
        }

        //draw tlight
        if (tlight != nullptr)
        {
            //draw brake copy
            if (accel < 0.f || speed == 0.f)
                tlight->Draw(shaders);
            //draw headlight copy
            if (aiMap::GetInstance()->showHeadlights)
                tlight->Draw(shaders);
        }

        //draw signals
        if (this->SignalState & 1)
        {
            if (this->GetSignalClock())
            {
                if (slight0 != nullptr)
                    slight0->Draw(shaders);
                if (tslight0 != nullptr)
                    tslight0->Draw(shaders);
            }
        }
        else {
            if (tslight0 != nullptr)
            {
                //draw brake copy
                if (accel < 0.f || speed == 0.f)
                    tslight0->Draw(shaders);
                //draw headlight copy
                if (aiMap::GetInstance()->showHeadlights)
                    tslight0->Draw(shaders);
            }
        }

        if (this->SignalState & 2)
        {
            if (this->GetSignalClock())
            {
                if (slight1 != nullptr)
                    slight1->Draw(shaders);
                if (tslight1 != nullptr)
                    tslight1->Draw(shaders);
            }
        }
        else
        {
            if (tslight1 != nullptr)
            {
                //draw brake copy
                if (accel < 0.f || speed == 0.f)
                    tslight1->Draw(shaders);
                //draw headlight copy
                if (aiMap::GetInstance()->showHeadlights)
                    tslight1->Draw(shaders);
            }
        }

        //draw headlights
        if (aiVehicleInstance::AmbientHeadlightStyle < 3)
        {
            if (aiVehicleInstance::AmbientHeadlightStyle == 0 || aiVehicleInstance::AmbientHeadlightStyle == 2)
            {
                //MM2 headlights
                if (aiMap::GetInstance()->showHeadlights)
                    this->DrawHeadlights();
            }
            if (aiVehicleInstance::AmbientHeadlightStyle == 1 || aiVehicleInstance::AmbientHeadlightStyle == 2)
            {
                //MM1 headlights
                gfxRenderState::SetWorldMatrix(vehicleMatrix);

                if (hlight != nullptr && aiMap::GetInstance()->showHeadlights)
                    hlight->Draw(shaders);
            }
        }

        // Hook to allow for custom car lights drawing
        MM2Lua::OnDrawGlow(this, 1);
    }

    AGE_API void aiVehicleInstance::DrawReflected(float intensity)
    {
        //get shaders
        auto shaders = this->GetShader(this->Variant);

        //get clean shaders if we have damage textures
        if (this->HasDamageTex)
        {
            shaders = this->Damage->GetCleanShaders();
        }

        //get cull mode
        auto prevCullMode = gfxRenderState::GetCullMode();
        if (DoubleSidedCulling)
            gfxRenderState::SetCullMode(D3DCULL_NONE);

        //setup renderer
        Matrix34 vehicleMatrix = this->Spline->GetMatrix();
        gfxRenderState::SetWorldMatrix(vehicleMatrix);

        //draw the body
        modStatic* bodyGeom = this->GetGeom(3, 0);
        if (bodyGeom != nullptr)
            bodyGeom->DrawReflected(shaders, this->GetRoomId(), vehicleMatrix, intensity);

        //draw breakables
        this->BreakableMgr->DrawReflected(vehicleMatrix, shaders, 3, this->GetRoomId());

        //draw plights
        if (aiMap::GetInstance()->showHeadlights)
            //plighton
            DrawPartReflected(3, this->GetGeomId("plighton"), vehicleMatrix, shaders, intensity, vehCarModel::PartReflections);
        else
            //plightoff
            DrawPartReflected(3, this->GetGeomId("plightoff"), vehicleMatrix, shaders, intensity, vehCarModel::PartReflections);

        //FNDR0-7
        for (int i = 0; i < 8; i++)
        {
            string_buf<16> fndr("fndr%d", i);
            int fndrId = this->GetGeomId(fndr);
            auto fndrGeom = this->GetGeom(3, fndrId);
            if (fndrGeom != nullptr)
            {
                DrawPartReflected(3, fndrId, this->GetFenderMatrix(i), shaders, intensity, vehCarModel::PartReflections);
            }
        }

        //draw (S)WHL0-7
        for (int i = 0; i < 8; i++)
        {
            string_buf<16> swhl("swhl%d", i);
            string_buf<16> whl("whl%d", i);
            int swhlId = this->GetGeomId(swhl);
            int whlId = this->GetGeomId(whl);
            auto swhlGeom = this->GetGeom(3, swhlId);
            if (this->Spline->GetSpeed() >= BlurSpeed && swhlGeom != nullptr && vehCarModel::EnableSpinningWheels)
            {
                DrawPartReflected(3, swhlId, this->GetWheelMatrix(i), shaders, intensity, vehCarModel::WheelReflections);
            }
            else
            {
                DrawPartReflected(3, whlId, this->GetWheelMatrix(i), shaders, intensity, vehCarModel::WheelReflections);
            }
        }

        // Hook to allow for custom car reflection drawing
        MM2Lua::OnDrawReflected(this, intensity, 1);

        // Set back previous cull mode
        if (DoubleSidedCulling)
            gfxRenderState::SetCullMode(prevCullMode);
    }

    AGE_API void aiVehicleInstance::DrawReflectedParts(int lod)
    {
        if (lod < 0 || lod > 3)
            return;
        if (this->GetGeomIndex() == 0)
            return;

        //get shaders
        auto shaders = this->GetShader(this->Variant);

        //get clean shaders if we have damage textures
        if (this->HasDamageTex)
        {
            shaders = this->Damage->GetCleanShaders();
        }

        //get cull mode
        auto prevCullMode = gfxRenderState::GetCullMode();
        if (DoubleSidedCulling)
            gfxRenderState::SetCullMode(D3DCULL_NONE);

        //setup renderer
        Matrix34 vehicleMatrix = this->Spline->GetMatrix();
        gfxRenderState::SetWorldMatrix(vehicleMatrix);

        //draw the body
        modStatic* bodyGeom = this->GetGeom(lod, 0);
        if (bodyGeom != nullptr)
            bodyGeom->DrawGlass(shaders);

        // Set back previous cull mode
        if (DoubleSidedCulling)
            gfxRenderState::SetCullMode(prevCullMode);
    }

    AGE_API unsigned int aiVehicleInstance::SizeOf()                     { return sizeof(aiVehicleInstance); };
    AGE_API phBound* aiVehicleInstance::GetBound(int a1)                 { return hook::Thunk<0x552F40>::Call<phBound*>(this, a1); };
        
    //members
    aiVehicleData* aiVehicleInstance::GetData()                          { return hook::Thunk<0x553F80>::Call<aiVehicleData*>(this); }
    AGE_API void aiVehicleInstance::DrawPart(modStatic* model, const Matrix34& matrix, modShader* shaders, int unused)
                                                                         { hook::Thunk<0x552870>::Call<void>(this, model, &matrix, shaders, unused); }
    AGE_API void aiVehicleInstance::InitBreakable(const char* basename, const char* breakableName, int geomId)
                                                                         { hook::Thunk<0x552010>::Call<void>(this, basename, breakableName, geomId); }
    AGE_API void aiVehicleInstance::SetColor()                           { hook::Thunk<0x552110>::Call<void>(this); }

    //lua
    void aiVehicleInstance::BindLua(LuaState L) {
        LuaBinding(L).beginExtendClass<aiVehicleInstance, lvlInstance>("aiVehicleInstance")
            //properties
            .addPropertyReadOnly("Breakables", &GetGenBreakableMgr)
            .addPropertyReadOnly("SignalClock", &GetSignalClock)
            .addPropertyReadOnly("Spline", &GetSpline)
            .addProperty("Variant", &GetVariant, &SetVariant)

            //variables
            .addVariableRef("IsEmergency", &aiVehicleInstance::IsEmergency)
            .addVariableRef("SignalState", &aiVehicleInstance::SignalState)
            .addVariableRef("CustomGlowState", &aiVehicleInstance::CustomGlowState)
            .addVariableRef("DoubleSidedCulling", &aiVehicleInstance::DoubleSidedCulling)

            //functions
            .addFunction("GetData", &GetData)

			//lua functions
            .addFunction("InitCustomLights", &InitCustomLights)
            .addFunction("InitCustomLight", &InitCustomLight)
            .addFunction("GetCustomLight", &GetCustomLight)
            .addFunction("GetCustomLightPosition", &GetCustomLightPosition)
            .addFunction("GetSurfaceColor", &getSurfaceColorLua)
			.addFunction("GetFenderOffset", &GetFenderOffset)
			.addFunction("SetFenderOffset", &SetFenderOffset)
            .endClass();
    }

    /*
        aiObstacle
    */
    BOOL aiObstacle::InAccident(void)                                    { return hook::Thunk<0x53F5D0>::Call<BOOL>(this); }
    float aiObstacle::BreakThreshold(void)                               { return hook::Thunk<0x53F5E0>::Call<float>(this); }
    BOOL aiObstacle::Drivable(void)                                      { return hook::Thunk<0x53F5F0>::Call<BOOL>(this); }

    //lua
    void aiObstacle::BindLua(LuaState L) {
        LuaBinding(L).beginClass<aiObstacle>("aiObstacle")
            .addPropertyReadOnly("BreakThreshold", &BreakThreshold)
            .addPropertyReadOnly("Speed", &Speed)
            .addPropertyReadOnly("InAccident", &luaInAccident)
            .addPropertyReadOnly("Drivable", &luaDrivable)
            .addFunction("IsBlockingTarget", &IsBlockingTarget)
            .addFunction("GetPosition", &luaPosition)
            .endClass();
    }

    /*
        aiVehicle
    */
    void aiVehicle::PreAvoid(const Vector3& a1, const Vector3& a2, float a3, Vector3& a4, Vector3& a5)
        FORWARD_THUNK;

    int aiVehicle::GetId() const
    {
        return this->Id;
    }

    float aiVehicle::IsBlockingTarget(const Vector3& a1, const Vector3& a2, float a3, float a4)
    {  return hook::Thunk<0x556850>::Call<float>(this, &a1, &a2, a3, a4); }

    void aiVehicle::Update(void) { return hook::Thunk<0x556230>::Call<void>(this); };
    void aiVehicle::Reset(void) { return hook::Thunk<0x556210>::Call<void>(this); };
    void aiVehicle::ReplayDebug(void) { return hook::Thunk<0x556D00>::Call<void>(this); }

    //lua
    void aiVehicle::BindLua(LuaState L) {
        LuaBinding(L).beginExtendClass<aiVehicle, aiObstacle>("aiVehicle")
            .addFunction("GetMatrix", &GetMatrix)
            .addFunction("DrawId", &DrawId)
            .addPropertyReadOnly("ID", &GetId)
            .addPropertyReadOnly("Type", &Type)
            .addPropertyReadOnly("FrontBumperDistance", &FrontBumperDistance)
            .addPropertyReadOnly("BackBumperDistance", &BackBumperDistance)
            .addPropertyReadOnly("BackBumperDistance", &BackBumperDistance)
            .addPropertyReadOnly("LSideDistance", &LSideDistance)
            .addPropertyReadOnly("RSideDistance", &RSideDistance)
            .addPropertyReadOnly("CurrentLane", &CurrentLane)
            .addPropertyReadOnly("CurrentRoadId", &CurrentRoadId)
            .endClass();
    }
}