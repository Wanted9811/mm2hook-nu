#include "vehform.h"
#include <modules\vehicle.h>
#include <modules\input\keyboard.h>

namespace MM2
{
	AGE_API mmVehicleForm::mmVehicleForm()
    {
        //call original
        hook::Thunk<0x5339E0>::Call<void>(this);

        this->WheelCount = 0;
        this->WheelModels = new modStatic*[MAX_WHEELS_COUNT];
		this->WheelPositions = new Vector3[MAX_WHEELS_COUNT];

        this->MiscModelNames = new char* [MAX_MODELS_COUNT];
        this->MiscModels = new modStatic*[MAX_MODELS_COUNT];
        this->MiscModelMatrices = new Matrix34[MAX_MODELS_COUNT];
		this->MiscModelPositions = new Vector3[MAX_MODELS_COUNT];
    }

	AGE_API mmVehicleForm::~mmVehicleForm()
    {
        if (this->WheelModels != nullptr)
        {
            delete[] this->WheelModels;
            this->WheelModels = nullptr;
		}

        if (this->WheelPositions != nullptr)
        {
            delete[] this->WheelPositions;
            this->WheelPositions = nullptr;
		}

        if (this->MiscModelNames != nullptr)
        {
            for (int i = 0; i < MiscModelCount; i++)
            {
                if (this->MiscModelNames[i] != nullptr)
                {
                    delete[] this->MiscModelNames[i];
                    this->MiscModelNames[i] = nullptr;
                }
            }
            delete[] this->MiscModelNames;
            this->MiscModelNames = nullptr;
        }

        if (this->MiscModels != nullptr)
        {
            delete[] this->MiscModels;
            this->MiscModels = nullptr;
        }

        if (this->MiscModelMatrices != nullptr)
        {
            delete[] this->MiscModelMatrices;
            this->MiscModelMatrices = nullptr;
        }

        if (this->MiscModelPositions != nullptr)
        {
            delete[] this->MiscModelPositions;
            this->MiscModelPositions = nullptr;
        }

        if (this->Siren != nullptr)
        {
            delete this->Siren;
            this->Siren = nullptr;
        }

        if (this->DamageShaders != nullptr)
        {
            delete[] this->DamageShaders;
            this->DamageShaders = nullptr;
		}

        if (ltLight::GlowTexture.get() != nullptr)
            ltLight::GlowTexture.set(nullptr);

		//call original
        hook::Thunk<0x533AA0>::Call<void>(this);
    }

    int mmVehicleForm::GetVariant()
    {
        int variant = this->Variant;
        int* pVariant = this->pVariant;
        if (pVariant != &variant)
            variant = *pVariant;
		return variant;
	}

    Matrix34 mmVehicleForm::GetMatrix()
    {
        return *asLinearCS::GetCurrentMatrix();
	}

    modShader* mmVehicleForm::GetShader(int variant)
    {
        return this->pShaders[variant];
	}

    modStatic* mmVehicleForm::GetModel(int index)
    {
        if (index < 0 || index >= this->MiscModelCount)
            return nullptr;
        return this->MiscModels[index];
    }

    Matrix34 mmVehicleForm::GetModelMatrix(int index)
    {
        if (index < 0 || index >= this->MiscModelCount)
            return Matrix34::I;
        return this->MiscModelMatrices[index];
    }

    Vector3 mmVehicleForm::GetModelPosition(int index)
    {
        if (index < 0 || index >= this->MiscModelCount)
            return Vector3::ORIGIN;
        return this->MiscModelPositions[index];
    }

    bool mmVehicleForm::IsDamageVisible() const
    {
        return ShowDamage && (this->HasDamageTextures || (vehCarModel::Enable3DDamage && this->BodyDamageModel != nullptr));
	}

    int mmVehicleForm::GetModelId(const char* modelName) const
    {
        int modelId = -1;
        for (int i = 0; i < this->MiscModelCount; i++)
        {
            if (!_strcmpi(this->MiscModelNames[i], modelName))
            {
                modelId = i;
                break;
            }
        }
        return modelId;
	}

    int mmVehicleForm::GetModelCount(const char* modelGroup) const
    {
        int modelCount = 0;
        for (int i = 0; i < this->MiscModelCount; i++)
        {
            string_buf<64> modelName("%s%d", modelGroup, modelCount);
            if (!_strcmpi(this->MiscModelNames[i], modelName))
            {
                modelCount++;
            }
        }
        return modelCount;
    }

    void mmVehicleForm::InitCustomLights(int lightTypeCount)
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
        if (lightTypeCount > 0)
        {
            this->CustomLights = new ltLight*[lightTypeCount];
        }
    }

    void mmVehicleForm::InitCustomLight(int lightType, const char* lightGroup)
    {
        int lightCount = this->GetModelCount(lightGroup);
        if (lightCount > 0)
        {
            this->CustomLights[lightType] = new ltLight[lightCount];

            for (int i = 0; i < lightCount; i++)
            {
                this->CustomLights[lightType][i].Type = 1;
                this->CustomLights[lightType][i].SpotExponent = 3.0f;
                this->CustomLights[lightType][i].EnableElectric = true;
            }
        }
    }

    void mmVehicleForm::DrawReflected(modStatic* model, modShader* shaders, const Matrix34& matrix, bool reflected)
    {
        auto sphMapTex = mmVehicleForm::SphMapTex.get();
        if (sphMapTex != nullptr && !useSoftware && reflected)
        {
            modShader::BeginEnvMap(sphMapTex, matrix);
            model->DrawEnvMapped(shaders, sphMapTex, 1.0f);
            modShader::EndEnvMap();
        }
    }

    void mmVehicleForm::DrawHeadlights(bool rotate)
    {
		int lightType = Headlight;
        if (this->CustomLights == nullptr || this->CustomLights[lightType] == nullptr || vehCarModel::HeadlightType == 1 || vehCarModel::HeadlightType >= 3)
            return;

        Matrix34 carMatrix = this->GetMatrix();
        int lightCount = this->GetModelCount("headlight");
        float rotationAmount = vehCarModel::HeadlightFlashingSpeed;

        ltLight::GlowScale.set(0.1);
        ltLight::GlowIntensity.set(1.0f);
        ltLight::DrawGlowBegin();
        for (int i = 0; i < lightCount; i++)
        {
			string_buf<32> lightName("headlight%d", i);
            auto lightModel = this->GetModel(this->GetModelId(lightName));
            if (lightModel == nullptr)
				continue;

            auto light = &this->CustomLights[lightType][i];
			light->Color = static_cast<Vector3>(this->GetShader(this->GetVariant())[lightModel->GetShaderIndex(0)].GetMaterial()->Diffuse);

            if (rotate)
            {
                light->Direction.RotateY(datTimeManager::Seconds * rotationAmount);
                rotationAmount *= -1.f;
            }
            else
            {
                light->Direction = Vector3(-carMatrix.m20, -carMatrix.m21, -carMatrix.m22);
            }

            bool isLightBroken = !(light->EnableElectric);
            if (isLightBroken)
                continue;

            auto lightPos = this->GetModelPosition(this->GetModelId(lightName));
            light->Position = carMatrix.Transform(lightPos);
            light->DrawGlow(static_cast<Vector3>(gfxRenderState::GetCameraMatrix().GetRow(3)));
        }
        ltLight::DrawGlowEnd();
		gfxRenderState::SetWorldMatrix(carMatrix);
	}

    void mmVehicleForm::DrawTaillights()
    {
		int lightType = Taillight;
        if (this->CustomLights == nullptr || this->CustomLights[lightType] == nullptr)
            return;

        Matrix34 carMatrix = this->GetMatrix();
        int lightCount = this->GetModelCount("taillight");

        ltLight::GlowScale.set(0.1);
        ltLight::GlowIntensity.set(1.0f);
        ltLight::DrawGlowBegin();
        for (int i = 0; i < lightCount; i++)
        {
            string_buf<32> lightName("taillight%d", i);
            auto lightModel = this->GetModel(this->GetModelId(lightName));
            if (lightModel == nullptr)
                continue;

            auto light = &this->CustomLights[lightType][i];
            light->Color = static_cast<Vector3>(this->GetShader(this->GetVariant())[lightModel->GetShaderIndex(0)].GetMaterial()->Diffuse);
            light->Direction = Vector3(carMatrix.m20, carMatrix.m21, carMatrix.m22);

            bool islightBroken = !(light->EnableElectric);
            if (islightBroken)
                continue;

            auto lightPos = this->GetModelPosition(this->GetModelId(lightName));
            light->Position = carMatrix.Transform(lightPos);
            light->DrawGlow(static_cast<Vector3>(gfxRenderState::GetCameraMatrix().GetRow(3)));
        }
        ltLight::DrawGlowEnd();
        gfxRenderState::SetWorldMatrix(carMatrix);
    }

    void mmVehicleForm::DrawReverseLights()
    {
        int lightType = ReverseLight;
        if (this->CustomLights == nullptr || this->CustomLights[lightType] == nullptr)
            return;

        Matrix34 carMatrix = this->GetMatrix();
        int lightCount = this->GetModelCount("reverselight");

        ltLight::GlowScale.set(0.1);
        ltLight::GlowIntensity.set(1.0f);
        ltLight::DrawGlowBegin();
        for (int i = 0; i < lightCount; i++)
        {
            string_buf<32> lightName("reverselight%d", i);
            auto lightModel = this->GetModel(this->GetModelId(lightName));
            if (lightModel == nullptr)
                continue;

            auto light = &this->CustomLights[lightType][i];
            light->Color = static_cast<Vector3>(this->GetShader(this->GetVariant())[lightModel->GetShaderIndex(0)].GetMaterial()->Diffuse);
            light->Direction = Vector3(carMatrix.m20, carMatrix.m21, carMatrix.m22);

            bool islightBroken = !(light->EnableElectric);
            if (islightBroken)
                continue;

            auto lightPos = this->GetModelPosition(this->GetModelId(lightName));
            light->Position = carMatrix.Transform(lightPos);
            light->DrawGlow(static_cast<Vector3>(gfxRenderState::GetCameraMatrix().GetRow(3)));
        }
        ltLight::DrawGlowEnd();
        gfxRenderState::SetWorldMatrix(carMatrix);
    }

    void mmVehicleForm::DrawBrakeLights()
    {
        int lightType = BrakeLight;
        if (this->CustomLights == nullptr || this->CustomLights[lightType] == nullptr)
            return;

        Matrix34 carMatrix = this->GetMatrix();
        int lightCount = this->GetModelCount("brakelight");

        ltLight::GlowScale.set(0.1);
        ltLight::GlowIntensity.set(1.0f);
        ltLight::DrawGlowBegin();
        for (int i = 0; i < lightCount; i++)
        {
            string_buf<32> lightName("brakelight%d", i);
            auto lightModel = this->GetModel(this->GetModelId(lightName));
            if (lightModel == nullptr)
                continue;

            auto light = &this->CustomLights[lightType][i];
            light->Color = static_cast<Vector3>(this->GetShader(this->GetVariant())[lightModel->GetShaderIndex(0)].GetMaterial()->Diffuse);
            light->Direction = Vector3(carMatrix.m20, carMatrix.m21, carMatrix.m22);

            bool islightBroken = !(light->EnableElectric);
            if (islightBroken)
                continue;

            auto lightPos = this->GetModelPosition(this->GetModelId(lightName));
            light->Position = carMatrix.Transform(lightPos);
            light->DrawGlow(static_cast<Vector3>(gfxRenderState::GetCameraMatrix().GetRow(3)));
        }
        ltLight::DrawGlowEnd();
        gfxRenderState::SetWorldMatrix(carMatrix);
    }

    void mmVehicleForm::DrawSirenlights()
    {
        auto siren = this->Siren;
        if (siren == nullptr || !siren->IsActive() || vehCarModel::SirenType == 1 || vehCarModel::SirenType >= 3)
            return;

        siren->Update();
        ltLight::GlowScale.set(0.125);
        ltLight::GlowIntensity.set(1.0f);
        for (int i = 0; i < siren->GetLightCount(); i++)
        {
            string_buf<16> srn("srn%d", i);
            int sirenLightId = this->GetModelId(srn);
            auto sirenModel = this->GetModel(sirenLightId);
            if (sirenModel == nullptr)
                continue;

            siren->GetLight(i)->Color = static_cast<Vector3>(this->GetShader(this->GetVariant())[sirenModel->GetShaderIndex(0)].GetMaterial()->Diffuse);
        }
        siren->Draw(this->GetMatrix());
    }

    AGE_API void mmVehicleForm::SetShape(LPCSTR basename, LPCSTR lodName, LPCSTR shadowModelName, Vector3* unknown)
    {
        auto PKG = new modPackage();
        if (PKG->Open("geometry", basename))
        {
            this->SetName(basename);
            gfxTexture::sm_Allow32.set(true);

            mmVehicleForm::ShowDamage = false;
            mmVehicleForm::BrakeLightsState = false;
            mmVehicleForm::ReverseLightsState = false;
            mmVehicleForm::SirenLightsState = false;

            vehCarModel::ShowHeadlights = false;
            vehCarModel::HazardLightsState = false;
            vehCarModel::LeftSignalLightState = false;
            vehCarModel::RightSignalLightState = false;

            Matrix34 outMatrix = Matrix34::I;

            char prevModelName[64];
            strcpy_s(prevModelName, "");

            while (_strcmpi(PKG->GetCurrentFileName(), "shaders"))
            {
                char modelName[64];
                strcpy_s(modelName, PKG->GetCurrentFileName());

                char* suffix = strrchr(modelName, '_');
                if (suffix != NULL)
                {
                    *suffix = '\0';
                    
                    bool modelInitialized = false;
                    bool modelHasSameName = !_strcmpi(modelName, prevModelName);
                    if (!modelHasSameName)
                    {
                        strcpy_s(prevModelName, modelName);

                        if (!_strcmpi(modelName, "body"))
                        {
                            this->BodyModel = modGetStatic(PKG->GetCurrentFileName());
                            modelInitialized = true;
                        }

                        if (!_strcmpi(modelName, "shadow"))
                        {
                            this->ShadowModel = modGetStatic(PKG->GetCurrentFileName());
                            modelInitialized = true;
                        }

                        if (!_strcmpi(modelName, "bodydamage"))
                        {
                            this->BodyDamageModel = modGetStatic(PKG->GetCurrentFileName());
                            modelInitialized = true;
                        }

                        string_buf<16> wheelName("whl%d", this->WheelCount);
                        if (!_strcmpi(modelName, wheelName))
                        {
                            this->WheelModels[this->WheelCount] = modGetStatic(PKG->GetCurrentFileName());
                            modelInitialized = true;

                            GetPivot(outMatrix, basename, modelName);
                            this->WheelPositions[this->WheelCount] = outMatrix.GetRow(3);
                            this->WheelCount++;
                        }

                        if (!modelInitialized)
                        {
                            this->MiscModelNames[this->MiscModelCount] = new char[strlen(modelName) + 1];
                            strcpy(this->MiscModelNames[this->MiscModelCount], modelName);
                            this->MiscModels[this->MiscModelCount] = modGetStatic(PKG->GetCurrentFileName());

                            GetPivot(outMatrix, basename, modelName);
                            this->MiscModelMatrices[this->MiscModelCount] = outMatrix;
                            this->MiscModelPositions[this->MiscModelCount] = outMatrix.GetRow(3);
                            this->MiscModelCount++;
                        }
                    }
                    else
                    {
                        PKG->Skip();
                    }
                }
                else
                {
                    PKG->Skip();
                }

                if (this->MiscModelCount >= MAX_MODELS_COUNT)
                {
                    Errorf("mmVehicleForm::SetShape(%s, %s) failed. Too many models in package.", basename, PKG->GetCurrentFileName());
                    break;
                }
            }

            this->InitCustomLights(10);
            this->InitCustomLight(Headlight, "headlight");
            this->InitCustomLight(Taillight, "taillight");
            this->InitCustomLight(ReverseLight, "reverselight");
            this->InitCustomLight(BrakeLight, "brakelight");

            int sirenLightCount = this->GetModelCount("srn");
            if (sirenLightCount > 0)
            {
                this->Siren = new vehSiren();
                this->Siren->Init(sirenLightCount);
                for (int i = 0; i < sirenLightCount; i++)
                {
                    string_buf<16> srn("srn%d", i);
                    int sirenLightId = this->GetModelId(srn);
                    Vector3 sirenPosition = this->GetModelPosition(sirenLightId);
                    this->Siren->AddLight(sirenPosition, Vector3(1.0f, 1.0f, 1.0f));
                    this->Siren->GetLight(i)->EnableLensFlare = false;
                }
            }

            int variantCount = 0;
            auto stream = PKG->OpenFile("shaders");
            this->pShaders = modShader::LoadShaderSet(stream, &variantCount, &this->ShadersCount, false);
            PKG->CloseFile();

            this->DamageShaders = new modShader*[variantCount];
            for (int i = 0; i < variantCount; i++)
            {
                this->DamageShaders[i] = new modShader[this->ShadersCount];
                for (int j = 0; j < this->ShadersCount; j++)
                {
                    auto shader = this->pShaders[i][j];
                    if (shader.GetTextureName() == NULL)
                        continue;

                    char* textureName = shader.GetTextureName();
                    char* suffix = strrchr(textureName, '_');
                    if (suffix != NULL && !_strcmpi(suffix, "_dmg"))
                        *suffix = '\0';

                    auto material = shader.GetMaterial();
                    material->Diffuse.W = 1.0f;
                    material->Ambient.W = 1.0f;
                    material->Specular.W = 1.0f;
                    material->Emissive.W = 0.0f;
                }
            }

            PKG->Close();
            delete PKG;
        }
        else
        {
            Errorf("mmVehicleForm::SetShape(%s,%s) failed.", basename, lodName);
            delete PKG;
        }
    }

    /*
        asNode virtuals
    */

    AGE_API void mmVehicleForm::Cull()
    {
		//setup renderer
        gfxRenderState::SetTouchedMask(true);
        gfxRenderState::SetLighting(true);
        gfxRenderState::SetZEnabled(D3DZB_TRUE);
        gfxRenderState::SetAlphaEnabled(true);
		gfxRenderState::SetWorldMatrix(this->GetMatrix());

		//get variant
		int variant = this->GetVariant();

        //get shaders
        auto shaders = this->pShaders[variant];
        auto damageShaders = this->DamageShaders[variant];

        //preload shaders
        for (int i = 0; i < this->ShadersCount; i++)
        {
            shaders[i].PreLoad();

            damageShaders[i].SetTexture(shaders[i].GetTexture());
            damageShaders[i].SetMaterial(shaders[i].GetMaterial());
        }

        //set damage textures
        this->HasDamageTextures = false;
        for (int i = 0; i < this->BodyModel->GetPacketCount(); i++)
        {
            int shaderIndex = this->BodyModel->GetShaderIndex(i);

            char* textureName = damageShaders[shaderIndex].GetTextureName();
            if (textureName == NULL)
                continue;

            char damageTextureName[128];
            strcpy_s(damageTextureName, textureName);
            strcat_s(damageTextureName, "_dmg");
            gfxTexture* damageTexture = gfxGetTexture(damageTextureName);
            if (damageTexture != nullptr)
            {
                damageShaders[shaderIndex].SetTexture(damageTexture);

                if (!vehCarModel::DamageReflections)
                {
                    gfxMaterial* damageMaterial = new gfxMaterial();
                    damageMaterial->Copy(*shaders[shaderIndex].GetMaterial());
                    damageMaterial->Shininess = 0.0f;
                    damageShaders[shaderIndex].SetMaterial(damageMaterial);
                }

                this->HasDamageTextures = true;
            }

            //if body damage model exists then make sure it shares the same shaders as the original body
            if (this->BodyDamageModel != nullptr)
            {
                int copiedShaderIndex = this->BodyDamageModel->GetShaderIndex(i);

                if (damageShaders[shaderIndex].GetTexture() != damageShaders[copiedShaderIndex].GetTexture())
                    damageShaders[copiedShaderIndex].SetTexture(damageShaders[shaderIndex].GetTexture());

                if (damageShaders[shaderIndex].GetMaterial() != damageShaders[copiedShaderIndex].GetMaterial())
                    damageShaders[copiedShaderIndex].SetMaterial(damageShaders[shaderIndex].GetMaterial());
            }
        }

        //apply damage shaders (DIK_D)
        if (ioKeyboard::GetKeyUp(ShowDamageToggleKey))
            ShowDamage = !ShowDamage;
        if (ShowDamage)
            shaders = damageShaders;

        //make shadow model one sided culling
		auto cullMode = gfxRenderState::GetCullMode();
		gfxRenderState::SetCullMode(D3DCULL_CW);

        //draw shadow
        auto shadowModel = this->ShadowModel;
        if (shadowModel != nullptr)
			shadowModel->Draw(shaders);

		//restore the double sided culling mode
		gfxRenderState::SetCullMode(cullMode);

        //enable alpha cutoff
        byte alphaRef = gfxRenderState::GetAlphaRef();
        byte alphaFunc = gfxRenderState::GetAlphaFunc();

        //skip alpha cutoff for the Panoz GTR-1 Secret Shadow paintjob
        bool secretShadow = !_strcmpi(this->GetName(), "vppanozgt") && variant == 4;
        if (!secretShadow)
        {
            gfxRenderState::SetAlphaRef(100);
            gfxRenderState::SetAlphaFunc(D3DCMP_GREATER);
        }

		//draw body without glass
        auto bodyModel = (ShowDamage && vehCarModel::Enable3DDamage && this->BodyDamageModel != nullptr) ? this->BodyDamageModel : this->BodyModel;
        if (bodyModel != nullptr)
            secretShadow ? bodyModel->DrawNoAlpha(shaders) : bodyModel->DrawNoGlass(shaders);

        //draw variants
        string_buf<16> variantName("variant%d", variant);
        auto variantModel = this->GetModel(this->GetModelId(variantName));
        if (variantModel != nullptr && !this->IsDamageVisible())
        {
            variantModel->Draw(shaders);
            DrawReflected(variantModel, shaders, this->GetMatrix(), vehCarModel::PartReflections);
        }

        //draw engine
        auto engineModel = this->GetModel(this->GetModelId("engine"));
        if (engineModel != nullptr)
        {
            engineModel->Draw(shaders);
            DrawReflected(engineModel, shaders, this->GetMatrix(), vehCarModel::PartReflections);
        }

        //draw breakables
        static const int breakablesCount = 10;
        char* breakableName[breakablesCount] = { "break0", "break1", "break2", "break3", "break01", "break12", "break23", "break03", "lightbar0", "lightbar1" };
        for (int i = 0; i < breakablesCount; i++)
        {
            int modelId = this->GetModelId(breakableName[i]);
            auto model = this->GetModel(modelId);
            if (model == nullptr || this->IsDamageVisible())
                continue;

            Matrix34 modelMatrix = Matrix34::I;
            modelMatrix.SetRow(3, this->GetModelPosition(modelId));
            modelMatrix.Dot(this->GetMatrix());
            gfxRenderState::SetWorldMatrix(modelMatrix);
            model->Draw(shaders);
            DrawReflected(model, shaders, modelMatrix, vehBreakableMgr::EnableReflections);
        }

        //draw shafts
        for (int i = 0; i < 2; i++)
        {
            string_buf<16> buffer("shaft%d", i + 2);
            int modelId = this->GetModelId(buffer);
            auto model = this->GetModel(modelId);
            if (model == nullptr)
                continue;

            Matrix34 modelMatrix = this->GetModelMatrix(modelId);
            modelMatrix.Dot(this->GetMatrix());
            gfxRenderState::SetWorldMatrix(modelMatrix);
            model->Draw(shaders);
            DrawReflected(model, shaders, modelMatrix, vehCarModel::PartReflections);
        }

        //draw axles
        for (int i = 0; i < 2; i++)
        {
            string_buf<16> buffer("axle%d", i);
            int modelId = this->GetModelId(buffer);
            auto model = this->GetModel(modelId);
            if (model == nullptr)
                continue;

            Matrix34 modelMatrix = this->GetModelMatrix(modelId);
            modelMatrix.Dot(this->GetMatrix());
            gfxRenderState::SetWorldMatrix(modelMatrix);
            model->Draw(shaders);
            DrawReflected(model, shaders, modelMatrix, vehCarModel::PartReflections);
        }

        //draw shocks
        for (int i = 0; i < 4; i++)
        {
            string_buf<16> buffer("shock%d", i);
            int modelId = this->GetModelId(buffer);
            auto model = this->GetModel(modelId);
            if (model == nullptr)
                continue;

            Matrix34 matrix = this->GetModelMatrix(modelId);
            matrix.Dot(this->GetMatrix());
            gfxRenderState::SetWorldMatrix(matrix);
            model->Draw(shaders);
            DrawReflected(model, shaders, matrix, vehCarModel::PartReflections);
        }

        //draw arms
        for (int i = 0; i < 4; i++)
        {
            string_buf<16> buffer("arm%d", i);
            int modelId = this->GetModelId(buffer);
            auto model = this->GetModel(modelId);
            if (model == nullptr)
                continue;

            Matrix34 matrix = this->GetModelMatrix(modelId);
            matrix.Dot(this->GetMatrix());
            gfxRenderState::SetWorldMatrix(matrix);
            model->Draw(shaders);
            DrawReflected(model, shaders, matrix, vehCarModel::PartReflections);
        }

		//draw wheels, hubs and fenders
        for (int i = 0; i < this->WheelCount; i++)
        {
            auto wheelModel = this->WheelModels[i];
            if (wheelModel == nullptr)
                continue;

            float wheelAngle = -(fminf(fmaxf(FrontWheelsAngle, -0.5f), 0.5f));
            Matrix34 wheelMatrix = Matrix34::I;
            Vector3 wheelPosition = this->WheelPositions[i];
            wheelMatrix.SetRow(3, wheelPosition);
            if (i <= 1 || i >= 6)
                wheelMatrix.RotateY(wheelAngle);
            wheelMatrix.Dot(this->GetMatrix());

            string_buf<16> hub("hub%d", i);
            int hubId = this->GetModelId(hub);
            auto hubModel = this->GetModel(hubId);
            if (hubModel != nullptr)
            {
                Matrix34 hubMatrix = Matrix34::I;
                hubMatrix.Dot(wheelMatrix);
                gfxRenderState::SetWorldMatrix(hubMatrix);
                hubModel->Draw(shaders);
                DrawReflected(hubModel, shaders, hubMatrix, vehCarModel::WheelReflections);
            }

            string_buf<16> fender("fndr%d", i);
            int fenderId = this->GetModelId(fender);
            auto fenderModel = this->GetModel(fenderId);
            if (fenderModel != nullptr)
            {
                Matrix34 fenderMatrix = Matrix34::I;
                fenderMatrix.SetRow(3, this->GetModelPosition(fenderId) - wheelPosition);
                fenderMatrix.Dot(wheelMatrix);
                gfxRenderState::SetWorldMatrix(fenderMatrix);
                fenderModel->Draw(shaders);
                DrawReflected(fenderModel, shaders, fenderMatrix, vehCarModel::PartReflections);
            }

            gfxRenderState::SetWorldMatrix(wheelMatrix);
            wheelModel->Draw(shaders);
            DrawReflected(wheelModel, shaders, wheelMatrix, vehCarModel::WheelReflections);
        }

		//reset world matrix
        gfxRenderState::SetWorldMatrix(this->GetMatrix());

        //turn on & off headlights (DIK_L)
        if (ioKeyboard::GetKeyUp(HeadlightsToggleKey))
            vehCarModel::ShowHeadlights = !vehCarModel::ShowHeadlights;

        //draw plighton
        auto plighton = this->GetModel(this->GetModelId("plighton"));
        if (plighton != nullptr && vehCarModel::ShowHeadlights)
        {
            plighton->Draw(shaders);
            DrawReflected(plighton, shaders, this->GetMatrix(), vehCarModel::PartReflections);
        }

        //draw plightoff
        auto plightoff = this->GetModel(this->GetModelId("plightoff"));
        if (plightoff != nullptr && !vehCarModel::ShowHeadlights)
        {
            plightoff->Draw(shaders);
            DrawReflected(plightoff, shaders, this->GetMatrix(), vehCarModel::PartReflections);
        }

        //disable alpha cutoff
        gfxRenderState::SetAlphaRef(alphaRef);
        gfxRenderState::SetAlphaFunc(D3DCMPFUNC(alphaFunc));

        //draw decal
        auto decal = this->GetModel(this->GetModelId("decal"));
        if (decal != nullptr)
            decal->Draw(shaders);

		//draw body glass
        if (bodyModel != nullptr)
            secretShadow ? bodyModel->DrawAlpha(shaders) : bodyModel->DrawGlass(shaders);

		//draw lights when damage is not shown
        if (!this->IsDamageVisible())
            this->DrawGlow();

        //draw body reflection
        if (bodyModel != nullptr)
            DrawReflected(bodyModel, shaders, this->GetMatrix());

		//reset renderer
        gfxRenderState::SetAlphaEnabled(false);
        gfxRenderState::SetZEnabled(D3DZB_FALSE);
        gfxRenderState::SetTouchedMask(false);
        gfxRenderState::SetLighting(false);
    }

    AGE_API void mmVehicleForm::Update()
    {
        hook::Thunk<0x534040>::Call<void>(this);
    }

    /*
        Custom additions
    */

    void mmVehicleForm::DrawGlow()
    {
        //setup renderer
        auto cullMode = gfxRenderState::GetCullMode();
        gfxRenderState::SetCullMode(D3DCULL_CW);
        gfxRenderState::SetZWriteEnabled(false);
        gfxRenderState::SetTouchedMask(false);
        gfxRenderState::SetLighting(false);
        gfxRenderState::SetBlendSet(7);
        gfxRenderState::SetWorldMatrix(this->GetMatrix());

        //get shaders
        auto shaders = this->GetShader(this->GetVariant());

        //get light models
        modStatic* hlight = this->GetModel(this->GetModelId("hlight"));
        modStatic* tlight = this->GetModel(this->GetModelId("tlight"));
        modStatic* rlight = this->GetModel(this->GetModelId("rlight"));
        modStatic* slight0 = this->GetModel(this->GetModelId("slight0"));
        modStatic* slight1 = this->GetModel(this->GetModelId("slight1"));
        modStatic* blight = this->GetModel(this->GetModelId("blight"));
        modStatic* siren0 = this->GetModel(this->GetModelId("siren0"));
        modStatic* siren1 = this->GetModel(this->GetModelId("siren1"));
        modStatic* tslight0 = this->GetModel(this->GetModelId("tslight0"));
        modStatic* tslight1 = this->GetModel(this->GetModelId("tslight1"));

        //get signal clock
        bool signalClock = fmodf(datTimeManager::ElapsedTime, 1.0f) > 0.5f;

        //toggle hazard lights (DIK_SLASH)
        if (ioKeyboard::GetKeyUp(HazardLightsToggleKey))
        {
            vehCarModel::HazardLightsState = !vehCarModel::HazardLightsState;
            vehCarModel::LeftSignalLightState = false;
            vehCarModel::RightSignalLightState = false;
        }

        //toggle left signal (DIK_COMMA)
        if (ioKeyboard::GetKeyUp(LeftTurnSignalToggleKey))
        {
            vehCarModel::LeftSignalLightState = !vehCarModel::LeftSignalLightState;
            vehCarModel::HazardLightsState = false;
            vehCarModel::RightSignalLightState = false;
        }

        //toggle right signal (DIK_PERIOD)
        if (ioKeyboard::GetKeyUp(RightTurnSignalToggleKey))
        {
            vehCarModel::RightSignalLightState = !vehCarModel::RightSignalLightState;
            vehCarModel::HazardLightsState = false;
            vehCarModel::LeftSignalLightState = false;
        }

        //toggle brake lights (DIK_B)
        if (ioKeyboard::GetKeyUp(BrakeLightsToggleKey))
			BrakeLightsState = !BrakeLightsState;

        //toggle reverse lights (DIK_R)
        if (ioKeyboard::GetKeyUp(ReverseLightsToggleKey))
            ReverseLightsState = !ReverseLightsState;

        //toggle siren lights (DIK_K)
        if (ioKeyboard::GetKeyUp(SirenLightsToggleKey))
            SirenLightsState = !SirenLightsState;

        //draw left signal
        if (vehCarModel::HazardLightsState || vehCarModel::LeftSignalLightState)
        {
            if (signalClock)
            {
                if (slight0 != nullptr)
                    slight0->Draw(shaders);
                if (tslight0 != nullptr)
                    tslight0->Draw(shaders);
            }
        }
        else
        {
            if (tslight0 != nullptr)
            {
                if (vehCarModel::ShowHeadlights)
                    tslight0->Draw(shaders);
                if (BrakeLightsState)
                    tslight0->Draw(shaders);
            }
        }

        //draw right signal
        if (vehCarModel::HazardLightsState || vehCarModel::RightSignalLightState)
        {
            if (signalClock)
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
                if (vehCarModel::ShowHeadlights)
                    tslight1->Draw(shaders);
                if (BrakeLightsState)
                    tslight1->Draw(shaders);
            }
        }

        //draw headlights
        if (vehCarModel::ShowHeadlights)
        {
            this->DrawTaillights();

            if (hlight != nullptr && vehCarModel::HeadlightType > 0 && vehCarModel::HeadlightType < 3)
                hlight->Draw(shaders);
            if (tlight != nullptr)
                tlight->Draw(shaders);
        }

        //draw brake lights
        if (BrakeLightsState)
        {
            this->DrawTaillights();
            this->DrawBrakeLights();

            if (blight != nullptr)
                blight->Draw(shaders);
            if (tlight != nullptr)
                tlight->Draw(shaders);
        }

        //draw revers lights
        if (ReverseLightsState)
        {
            this->DrawReverseLights();

            if (rlight != nullptr)
                rlight->Draw(shaders);
        }

        //draw siren lights
        auto siren = this->Siren;
        if (siren != nullptr && siren->GetHasLights() && SirenLightsState)
        {
            siren->SetActive(SirenLightsState);

            this->DrawSirenlights();
            this->DrawHeadlights(vehCarModel::EnableHeadlightFlashing);

            if (vehCarModel::SirenType > 0 && vehCarModel::SirenType < 3)
            {
                float sirenCycle = vehCarModel::SirenCycle;
                int sirenStage = fmodf(datTimeManager::ElapsedTime, 2 * sirenCycle) >= sirenCycle ? 1 : 0;
                if (siren0 != nullptr && sirenStage == 0)
                    siren0->Draw(shaders);
                if (siren1 != nullptr && sirenStage == 1)
                    siren1->Draw(shaders);
            }
        }
        else if (vehCarModel::ShowHeadlights)
        {
			this->DrawHeadlights(false);
        }

		//reset renderer
        gfxRenderState::SetCullMode(cullMode);
        gfxRenderState::SetZWriteEnabled(true);
        gfxRenderState::SetTouchedMask(true);
        gfxRenderState::SetLighting(true);
        gfxRenderState::SetBlendSet(0);
    }

    void mmVehicleForm::BindLua(LuaState L) {
        LuaBinding(L).beginExtendClass<mmVehicleForm, asNode>("mmVehicleForm")
            .endClass();
    }
}