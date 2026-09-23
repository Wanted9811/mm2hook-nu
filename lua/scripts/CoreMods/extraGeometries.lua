local M = {}

M.info = {
  name = "Core Mods : Extra Geometries Submodule",
  author = "Wanted9811",
  context = {"game"}
}

local function AddGeometry(instance, basename, pkgGeomName, geomName)
  if pkgGeomName == geomName then
    instance:AddGeometry(basename, pkgGeomName)
  end
end

----------------------- vehCarModel --------------------------

local function AddPlayerGeoms(instance, basename, pkgGeomName)
  AddGeometry(instance, basename, pkgGeomName, "SHADOW")
  AddGeometry(instance, basename, pkgGeomName, "HLIGHT")
  AddGeometry(instance, basename, pkgGeomName, "TLIGHT")
  AddGeometry(instance, basename, pkgGeomName, "RLIGHT")
  AddGeometry(instance, basename, pkgGeomName, "SLIGHT0")
  AddGeometry(instance, basename, pkgGeomName, "SLIGHT1")
  AddGeometry(instance, basename, pkgGeomName, "BLIGHT")
  AddGeometry(instance, basename, pkgGeomName, "BODYDAMAGE")
  AddGeometry(instance, basename, pkgGeomName, "SIREN0")
  AddGeometry(instance, basename, pkgGeomName, "SIREN1")
  AddGeometry(instance, basename, pkgGeomName, "DECAL")
  AddGeometry(instance, basename, pkgGeomName, "DRIVER")
  AddGeometry(instance, basename, pkgGeomName, "SHOCK0")
  AddGeometry(instance, basename, pkgGeomName, "SHOCK1")
  AddGeometry(instance, basename, pkgGeomName, "SHOCK2")
  AddGeometry(instance, basename, pkgGeomName, "SHOCK3")
  AddGeometry(instance, basename, pkgGeomName, "ARM0")
  AddGeometry(instance, basename, pkgGeomName, "ARM1")
  AddGeometry(instance, basename, pkgGeomName, "ARM2")
  AddGeometry(instance, basename, pkgGeomName, "ARM3")
  AddGeometry(instance, basename, pkgGeomName, "SHAFT2")
  AddGeometry(instance, basename, pkgGeomName, "SHAFT3")
  AddGeometry(instance, basename, pkgGeomName, "AXLE0")
  AddGeometry(instance, basename, pkgGeomName, "AXLE1")
  AddGeometry(instance, basename, pkgGeomName, "ENGINE")
  AddGeometry(instance, basename, pkgGeomName, "WHL0")
  AddGeometry(instance, basename, pkgGeomName, "WHL1")
  AddGeometry(instance, basename, pkgGeomName, "WHL2")
  AddGeometry(instance, basename, pkgGeomName, "WHL3")
  AddGeometry(instance, basename, pkgGeomName, "BREAK0")
  AddGeometry(instance, basename, pkgGeomName, "BREAK1")
  AddGeometry(instance, basename, pkgGeomName, "BREAK2")
  AddGeometry(instance, basename, pkgGeomName, "BREAK3")
  AddGeometry(instance, basename, pkgGeomName, "BREAK01")
  AddGeometry(instance, basename, pkgGeomName, "BREAK12")
  AddGeometry(instance, basename, pkgGeomName, "BREAK23")
  AddGeometry(instance, basename, pkgGeomName, "BREAK03")
  AddGeometry(instance, basename, pkgGeomName, "HUB0")
  AddGeometry(instance, basename, pkgGeomName, "HUB1")
  AddGeometry(instance, basename, pkgGeomName, "HUB2")
  AddGeometry(instance, basename, pkgGeomName, "HUB3")
  AddGeometry(instance, basename, pkgGeomName, "TRAILER_HITCH")
  AddGeometry(instance, basename, pkgGeomName, "SRN0")
  AddGeometry(instance, basename, pkgGeomName, "SRN1")
  AddGeometry(instance, basename, pkgGeomName, "SRN2")
  AddGeometry(instance, basename, pkgGeomName, "SRN3")
  AddGeometry(instance, basename, pkgGeomName, "HEADLIGHT0")
  AddGeometry(instance, basename, pkgGeomName, "HEADLIGHT1")
  AddGeometry(instance, basename, pkgGeomName, "FNDR0")
  AddGeometry(instance, basename, pkgGeomName, "FNDR1")
  AddGeometry(instance, basename, pkgGeomName, "WHL4")
  AddGeometry(instance, basename, pkgGeomName, "WHL5")

  for i = 1, 30, 1 do
    local variant = string.format("VARIANT%d", i - 1)
    AddGeometry(instance, basename, pkgGeomName, variant)
  end

  -- NEW MM2HOOK GEOMS
  AddGeometry(instance, basename, pkgGeomName, "PLIGHTON")
  AddGeometry(instance, basename, pkgGeomName, "PLIGHTOFF")
  AddGeometry(instance, basename, pkgGeomName, "WHL6")
  AddGeometry(instance, basename, pkgGeomName, "WHL7")
  AddGeometry(instance, basename, pkgGeomName, "SWHL0")
  AddGeometry(instance, basename, pkgGeomName, "SWHL1")
  AddGeometry(instance, basename, pkgGeomName, "SWHL2")
  AddGeometry(instance, basename, pkgGeomName, "SWHL3")
  AddGeometry(instance, basename, pkgGeomName, "SWHL4")
  AddGeometry(instance, basename, pkgGeomName, "SWHL5")
  AddGeometry(instance, basename, pkgGeomName, "SWHL6")
  AddGeometry(instance, basename, pkgGeomName, "SWHL7")
  AddGeometry(instance, basename, pkgGeomName, "TSLIGHT0")
  AddGeometry(instance, basename, pkgGeomName, "TSLIGHT1")
  AddGeometry(instance, basename, pkgGeomName, "FNDR2")
  AddGeometry(instance, basename, pkgGeomName, "FNDR3")
  AddGeometry(instance, basename, pkgGeomName, "FNDR4")
  AddGeometry(instance, basename, pkgGeomName, "FNDR5")
  AddGeometry(instance, basename, pkgGeomName, "FNDR6")
  AddGeometry(instance, basename, pkgGeomName, "FNDR7")
  AddGeometry(instance, basename, pkgGeomName, "HUB4")
  AddGeometry(instance, basename, pkgGeomName, "HUB5")
  AddGeometry(instance, basename, pkgGeomName, "HUB6")
  AddGeometry(instance, basename, pkgGeomName, "HUB7")
  AddGeometry(instance, basename, pkgGeomName, "SHUB0")
  AddGeometry(instance, basename, pkgGeomName, "SHUB1")
  AddGeometry(instance, basename, pkgGeomName, "SHUB2")
  AddGeometry(instance, basename, pkgGeomName, "SHUB3")
  AddGeometry(instance, basename, pkgGeomName, "SHUB4")
  AddGeometry(instance, basename, pkgGeomName, "SHUB5")
  AddGeometry(instance, basename, pkgGeomName, "SHUB6")
  AddGeometry(instance, basename, pkgGeomName, "SHUB7")
end

--------------------- aiVehicleInstance -----------------------

local function AddAmbientGeoms(instance, basename, pkgGeomName)
  AddGeometry(instance, basename, pkgGeomName, "SHADOW")
  AddGeometry(instance, basename, pkgGeomName, "HLIGHT")
  AddGeometry(instance, basename, pkgGeomName, "TLIGHT")
  AddGeometry(instance, basename, pkgGeomName, "SLIGHT0")
  AddGeometry(instance, basename, pkgGeomName, "SLIGHT1")
  AddGeometry(instance, basename, pkgGeomName, "WHL0")
  AddGeometry(instance, basename, pkgGeomName, "WHL1")
  AddGeometry(instance, basename, pkgGeomName, "WHL2")
  AddGeometry(instance, basename, pkgGeomName, "WHL3")
  AddGeometry(instance, basename, pkgGeomName, "BREAK0")
  AddGeometry(instance, basename, pkgGeomName, "BREAK1")
  AddGeometry(instance, basename, pkgGeomName, "BREAK2")
  AddGeometry(instance, basename, pkgGeomName, "BREAK3")
  AddGeometry(instance, basename, pkgGeomName, "HEADLIGHT0")
  AddGeometry(instance, basename, pkgGeomName, "HEADLIGHT1")
  AddGeometry(instance, basename, pkgGeomName, "WHL4")
  AddGeometry(instance, basename, pkgGeomName, "WHL5")

  -- NEW MM2HOOK GEOMS
  AddGeometry(instance, basename, pkgGeomName, "BLIGHT")
  AddGeometry(instance, basename, pkgGeomName, "BREAK01")
  AddGeometry(instance, basename, pkgGeomName, "BREAK12")
  AddGeometry(instance, basename, pkgGeomName, "BREAK23")
  AddGeometry(instance, basename, pkgGeomName, "BREAK03")
  AddGeometry(instance, basename, pkgGeomName, "PLIGHTON")
  AddGeometry(instance, basename, pkgGeomName, "PLIGHTOFF")
  AddGeometry(instance, basename, pkgGeomName, "WHL6")
  AddGeometry(instance, basename, pkgGeomName, "WHL7")
  AddGeometry(instance, basename, pkgGeomName, "SWHL0")
  AddGeometry(instance, basename, pkgGeomName, "SWHL1")
  AddGeometry(instance, basename, pkgGeomName, "SWHL2")
  AddGeometry(instance, basename, pkgGeomName, "SWHL3")
  AddGeometry(instance, basename, pkgGeomName, "SWHL4")
  AddGeometry(instance, basename, pkgGeomName, "SWHL5")
  AddGeometry(instance, basename, pkgGeomName, "SWHL6")
  AddGeometry(instance, basename, pkgGeomName, "SWHL7")
  AddGeometry(instance, basename, pkgGeomName, "TSLIGHT0")
  AddGeometry(instance, basename, pkgGeomName, "TSLIGHT1")
  AddGeometry(instance, basename, pkgGeomName, "FNDR0")
  AddGeometry(instance, basename, pkgGeomName, "FNDR1")
  AddGeometry(instance, basename, pkgGeomName, "FNDR2")
  AddGeometry(instance, basename, pkgGeomName, "FNDR3")
  AddGeometry(instance, basename, pkgGeomName, "FNDR4")
  AddGeometry(instance, basename, pkgGeomName, "FNDR5")
  AddGeometry(instance, basename, pkgGeomName, "FNDR6")
  AddGeometry(instance, basename, pkgGeomName, "FNDR7")
end

-------------------- vehTrailerInstance -----------------------

local function AddTrailerGeoms(instance, basename, pkgGeomName)
  AddGeometry(instance, basename, pkgGeomName, "SHADOW")
  AddGeometry(instance, basename, pkgGeomName, "TLIGHT")
  AddGeometry(instance, basename, pkgGeomName, "TWHL0")
  AddGeometry(instance, basename, pkgGeomName, "TWHL1")
  AddGeometry(instance, basename, pkgGeomName, "TWHL2")
  AddGeometry(instance, basename, pkgGeomName, "TWHL3")
  AddGeometry(instance, basename, pkgGeomName, "TRAILER_HITCH")

  -- NEW MM2HOOK GEOMS
  AddGeometry(instance, basename, pkgGeomName, "HLIGHT")
  AddGeometry(instance, basename, pkgGeomName, "RLIGHT")
  AddGeometry(instance, basename, pkgGeomName, "SLIGHT0")
  AddGeometry(instance, basename, pkgGeomName, "SLIGHT1")
  AddGeometry(instance, basename, pkgGeomName, "BLIGHT")
  AddGeometry(instance, basename, pkgGeomName, "SIREN0")
  AddGeometry(instance, basename, pkgGeomName, "SIREN1")
  AddGeometry(instance, basename, pkgGeomName, "TWHL4")
  AddGeometry(instance, basename, pkgGeomName, "TWHL5")
  AddGeometry(instance, basename, pkgGeomName, "TWHL6")
  AddGeometry(instance, basename, pkgGeomName, "TWHL7")
  AddGeometry(instance, basename, pkgGeomName, "TSWHL0")
  AddGeometry(instance, basename, pkgGeomName, "TSWHL1")
  AddGeometry(instance, basename, pkgGeomName, "TSWHL2")
  AddGeometry(instance, basename, pkgGeomName, "TSWHL3")
  AddGeometry(instance, basename, pkgGeomName, "TSWHL4")
  AddGeometry(instance, basename, pkgGeomName, "TSWHL5")
  AddGeometry(instance, basename, pkgGeomName, "TSWHL6")
  AddGeometry(instance, basename, pkgGeomName, "TSWHL7")
  AddGeometry(instance, basename, pkgGeomName, "TSLIGHT0")
  AddGeometry(instance, basename, pkgGeomName, "TSLIGHT1")
end

local function onAddGeometry(instance, basename, pkgGeomName)
  if instance.___type == "class<vehCarModel>" then
    AddPlayerGeoms(instance, basename, pkgGeomName)
  elseif instance.___type == "class<aiVehicleInstance>" then
    AddAmbientGeoms(instance, basename, pkgGeomName)
  elseif instance.___type == "class<vehTrailerInstance>" then
    AddTrailerGeoms(instance, basename, pkgGeomName)
  end
end

M.onAddGeometry = onAddGeometry

return M