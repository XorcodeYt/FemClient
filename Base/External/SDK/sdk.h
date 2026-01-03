#pragma once
#include <Windows.h>
#include <iostream>

// Math
#include <vector.h>
#include <rotation.h>
#include <Quaternion.h>
#include <fmath.h>
#include <vector2.h>
#include <color.h>

// driver
#include "../../Cheat/Core/Driver/driver.h"
#include "../Log/ts.h"

#include "../../Cheat/Core/Cached/cache.h"


class _CDriver
{
public:
    bool CDriver();
    bool IsDeviceAlive();
};

inline _CDriver* CDriver;

namespace Offsets
{
    inline bool useXbx = false; //idk if we ll keep that its shitty as hell

    static const uintptr_t SteamGWorld = 0x8DC7290;
    static const uintptr_t SteamGNames = 0x8CEB418;
    static const uintptr_t SteamGObjects = 0x8CEF5A0 - 0x8;

    static const uintptr_t XbxGWorld = 0x887F570;
    static const uintptr_t XbxGNames = 0x87A36A8;
    static const uintptr_t XbxGObjects = 0x87A7810 - 0x8;

    static const uintptr_t ComponentToWorld = 0x140;
    static const uintptr_t BoneArray = 0x5C8;
    static const uintptr_t BoneArrayCache = 0x5D8;

    struct UWorld
    {
        static const uintptr_t PersistentLevel = 0x60;
        static const uintptr_t OwningGameInstance = 0x250;
        static const uintptr_t GameState = 0x40;
        static const uintptr_t Level = 0x1a0;
    };

    struct ULevel
    {
        static const uintptr_t Actors = 0xa0;
    };

    struct AActor
    {
        static const uintptr_t RootComponent = 0x160;
        static const uintptr_t Children = 0x150;
        static const uintptr_t CustomTimeDilation = 0x78;
        static const uintptr_t ReplicatedMovement = 0x90;
        static const uintptr_t ActorID = 0x24;
    };

    struct FRepMovement {
        static const uintptr_t LinearVelocity = 0x00;
    };

    struct USceneComponent
    {
        static const uintptr_t WorldLocation = 0x11C;
        static const uintptr_t WorldRotation = 0x104;
        static const uintptr_t Scale3D = 0x110;
        static const uintptr_t AttachParent = 0xd0;
    };

    struct ACharacter
    {
        static const uintptr_t CharacterMovement = 0x420;
        static const uintptr_t Mesh = 0x418;
    };

    struct UGameInstance
    {
        static const uintptr_t LocalPlayers = 0x38;
    };

    struct UPlayer
    {
        static const uintptr_t PlayerController = 0x30;
    };

    struct APlayerController
    {
        static const uintptr_t AcknowledgedPawn = 0x410;
        static const uintptr_t PlayerCameraManager = 0x430;
        static const uintptr_t ControlRotation = 0x3d0;
        static const uintptr_t NetConnection = 0x558;
        static const uintptr_t Character = 0x3b8;
    };

    struct OnlineAthenaPlayerController
    {
        static const uintptr_t IdleDisconnectEnabled = 0x1a71;
    };

    struct APawn
    {
        static const uintptr_t PlayerState = 0x3C0;
        static const uintptr_t ControlInputVector = 0x3f8;
    };

    struct APlayerState
    {
        static const uintptr_t PlayerName = 0x3A8;
        static const uintptr_t PlayerId = 0x3c8;
    };

    struct AAthenaCharacter
    {
        static const uintptr_t AthenaCharacterMovementComponent = 0x708;
        static const uintptr_t WieldedItemComponent = 0x870;
        static const uintptr_t HealthComponent = 0x8A0;
        static const uintptr_t ActionStateCreatorDefinition = 0x7c0;
        static const uintptr_t ShipTrackerComponent = 0x900;
    };

    struct UHealthComponent
    {
        static const uintptr_t MaxHealth = 0xD0;
        static const uintptr_t CurrentHealthInfo = 0xD4;
    };

    struct UShipTrackerComponent
    {
        static const uintptr_t ShipArray = 0xE8;
    };

    struct FCurrentHealthInfo
    {
        static const uintptr_t Health = 0x0;
    };

    struct AAthenaPlayerCharacter
    {
        static const uintptr_t CameraFOVWhenSprinting = 0xF50;
    };

    struct UWieldedItemComponent
    {
        static const uintptr_t CurrentlyWieldedItem = 0x2E0;
    };

    struct AProjectileWeapon
    {
        static const uintptr_t WeaponParameters = 0x848;
    };

    struct WeaponParameters
    {
        static const uintptr_t InAimFOV = 0x198;
        static const uintptr_t EquipDuration = 0xC;
        static const uintptr_t IntoAimingDuration = 0x10;
        static const uintptr_t RecoilDuration = 0x14;
        static const uintptr_t ReloadDuration = 0x18;
        static const uintptr_t InaccuracySeed = 0x54;
        static const uintptr_t ProjectileDistributionMaxAngle = 0x58;
        static const uintptr_t SecondsUntilZoomStarts = 0x178;
        static const uintptr_t AmmoParams = 0x80;
        static const uintptr_t HipFireProjectileShotParams = 0x1C;
        static const uintptr_t AimDownSightsProjectileShotParams = 0x38;
        static const uintptr_t NumberOfProjectiles = 0x4c;
    };

    struct WeaponProjectileParams
    {
        static const uintptr_t Color = 0x24;
        static const uintptr_t TrailWidth = 0x34;
    };

    struct FProjectileShotParams
    {
        static constexpr uintptr_t InaccuracySeedFProjectileShotParams = 0x00;
        static constexpr uintptr_t ProjectileDistributionMaxAngleFProjectileShotParams = 0x04;
        static constexpr uintptr_t NumberOfProjectiles = 0x08;

    };

    struct AthenaGameState
    {
        static const uintptr_t ProjectileCooldownService = 0x808;
        static const uintptr_t IslandService = 0x5e8;
        static constexpr uintptr_t CrewService = 0x5d0;
        static constexpr uintptr_t ShipService = 0x590;
    };

    struct IslandService
    {
        static const uintptr_t IslandArray = 0x458;
        static const uintptr_t IslandDataAsset = 0x488;
    };

    struct UIslandDataAsset {
        static const uintptr_t IslandDataEntries = 0x48;
    };;

    struct UIslandDataAssetEntry {
        static const uintptr_t IslandName = 0x28;
    };;;

    struct Island {
        static const uintptr_t IslandName = 0x0;
        static const uintptr_t IslandBoundsCentre = 0x28;
    };;

    struct ProjectileCooldownServiceSettings
    {
        static const uintptr_t ProjectileCooldownTime = 0x38;
    };

    struct ProjectileCooldownService
    {
        static const uintptr_t ProjectileCooldownServiceSettings = 0x3c8;
    };

    struct APlayerCameraManager
    {
        static const uintptr_t CameraCache = 0x410;
        static const uintptr_t DefaultFOV = 0x3b8;

        static const uintptr_t ViewPitchMin = 0x1c14;
        static const uintptr_t ViewPitchMax = 0x1c18;
        static const uintptr_t ViewYawMin = 0x1c1c;
        static const uintptr_t ViewYawMax = 0x1c20;
    };


    struct HumanoidActionStateCreatorDefinition
    {
        static const uintptr_t LeaveGhostShipParams = 0x920;
        static const uintptr_t DeadParams = 0x870;
    };

    struct DeadActionStateParams
    {
        static const uintptr_t FadeColour = 0x10;
        static const uintptr_t DeathCameraBlackFadeColour = 0x34;
    };

    struct LeaveGhostShipActionStateParams
    {
        static const uintptr_t FadeColour = 0x10;
    };

    struct UCharacterMovementComponent {
        static const uintptr_t NetMoveDelta = 0x260;
        static const uintptr_t MovementMode = 0x188;
        static const uintptr_t Velocity = 0xcc;
    };



    struct UAthenaCharacterMovementComponent {
        static const uintptr_t SwimParams = 0x590;
    };;

    struct FAthenaCharacterSwimParams {
        static const uintptr_t EnterSwimmingDepth = 0x00;
        static const uintptr_t ExitSwimmingDepth = 0x04;
    };

    struct ALightingController
    {
        static constexpr uintptr_t FixedTimeOfDay = 0x6f8;
        static constexpr uintptr_t IsFixedTimeOfDay = 0x700;
        static constexpr uintptr_t Fog = 0x778;
        static constexpr uintptr_t UnderwaterFog = 0x780;
        static constexpr uintptr_t SkyLight = 0x7a0;
        static constexpr uintptr_t RainParams = 0x548;
        static constexpr uintptr_t SkyDome = 0x768;
        static constexpr uintptr_t LightingSettings = 0x6d8;

    };

    struct UExponentialHeightFogComponent {
        static constexpr uintptr_t FogDensity = 0x2d0;
        static constexpr uintptr_t FogHeightFalloff = 0x314;
        static constexpr uintptr_t FogMaxOpacity = 0x318;
        static constexpr uintptr_t StartDistance = 0x31c;
        static constexpr uintptr_t FarDistance = 0x320;
    };;

    struct ULightingControllerSettings
    {

        static constexpr uintptr_t FogUnderwaterMaxOpacityStatic = 0x308;
        static constexpr uintptr_t FogUnderwaterScatterExpStatic = 0x30C;
        static constexpr uintptr_t FogUnderwaterStartDistanceStatic = 0x310;
        static constexpr uintptr_t FogUnderwaterBrightnessNearStatic = 0x314;
        static constexpr uintptr_t FogUnderwaterBrightnessFarStatic = 0x318;
        static constexpr uintptr_t FogDirectionalInscatteringStartStatic = 0x31C;
        static constexpr uintptr_t FogUnderwaterDirectionalInscatteringStartStatic = 0x320;
        static constexpr uintptr_t UnderwaterDirectionalLightMinBrightnessStatic = 0x324;

        static constexpr uintptr_t CloudRimlightScaleCurve = 0x128;
        static constexpr uintptr_t CloudSkylightScaleCurve = 0x130;
        static constexpr uintptr_t CloudSunlightScaleCurve = 0x138;
        static constexpr uintptr_t CloudGlobalPressureCurve = 0x140;
        static constexpr uintptr_t VfxCloudBrightnessCurve = 0x150;
        static constexpr uintptr_t CloudBottomBrightnessCurve = 0x160;
        static constexpr uintptr_t CloudSunlightShadowingCurve = 0x168;
        static constexpr uintptr_t CloudShadowBrightnessCurve = 0x188;
        static constexpr uintptr_t StormCloudShadowBrightnessCurve = 0x190;
        static constexpr uintptr_t StormPostBloomIntensityCurve = 0x198;
        static constexpr uintptr_t StormPostBloomThresholdCurve = 0x1a0;

        static constexpr uintptr_t CloudRimlightColourCurve = 0x240;
        static constexpr uintptr_t CloudSkylightColourCurve = 0x248;
        static constexpr uintptr_t CloudSunlightColourCurve = 0x250;
        static constexpr uintptr_t StormRainColourCurve = 0x290;
        static constexpr uintptr_t StormSkyLightColourCurve = 0x298;
        static constexpr uintptr_t StormPostGammaCurve = 0x2a0;
        static constexpr uintptr_t StormFogColourUnderwaterCurve = 0x2a8;
        static constexpr uintptr_t StormFogColourAwayUnderwaterCurve = 0x2b0;
        static constexpr uintptr_t StormWaterColourCurve = 0x2b8;
        static constexpr uintptr_t StormWaterColourShallowCurve = 0x2c0;
        static constexpr uintptr_t StormWaterBackLitColourCurve = 0x2c8;
        static constexpr uintptr_t StormWaterFoamColourCurve = 0x2d0;
        static constexpr uintptr_t StormWaterFoamHighlightColourCurve = 0x2d8;
        static constexpr uintptr_t StormWaterAmbientColourCurve = 0x2e0;
        static constexpr uintptr_t StormPostReflectionProbeTintCurve = 0x2e8;
    };

    struct ACrewService
    {
        static constexpr uintptr_t Crews = 0x478;
    };

    struct FCrews
    {
        static constexpr uintptr_t CrewId = 0x00;
        static constexpr uintptr_t Players = 0x20;
        static constexpr uintptr_t CrewSessionTemplate = 0x30;
    };

    struct UChildActorComponent
    {
        static constexpr uintptr_t ChildActor = 0x2d8;

    };

    struct AShip
    {
        static constexpr uintptr_t ShipMovementProxyComponent = 0x638;
        static constexpr uintptr_t OnboardCharacterTrackerComponent = 0x7e8;
    };

    struct UOnboardCharacterTrackerComponent
    {
        static constexpr uintptr_t OnboardCharacters = 0x170;
    };

    struct AShipMovementProxy
    {
        static constexpr uintptr_t ShipMovement = 0x3b0;
    };
    struct ADamageZone
    {
        static constexpr uintptr_t SceneRootComponent = 0x450;
        static constexpr uintptr_t DamageLevel = 0x754;
    };
    struct AHullDamage
    {
        static constexpr uintptr_t DamageZones = 0x440;
        static constexpr uintptr_t ActiveHullDamageZones = 0x450;
    };
}

namespace Enums
{
    enum EMovementMode
    {
        MOVE_None = 0,  // Aucun mouvement
        MOVE_Walking = 1,  // Marche/Course
        MOVE_NavWalking = 2,  // Navigation walking
        MOVE_Falling = 3,  // Chute/En l'air
        MOVE_Swimming = 4,  // Nage
        MOVE_Flying = 5,  // Vol
        MOVE_Custom = 6,  // Mode personnalis�
        MOVE_MAX = 7   // Nombre total de modes
    };
}

struct FQuat
{
    float x;
    float y;
    float z;
    float w;
};



struct FTransform
{
    FQuat   Rotation;    // 16 bytes
    Vector3 Translation; // 12 bytes
    float   pad0;        // 4 bytes (alignment)
    Vector3 Scale3D;     // 12 bytes
    float   pad1;        // 4 bytes (alignment)

    D3DMATRIX ToMatrixWithScale()
    {
        D3DMATRIX m;

        const float x2 = Rotation.x + Rotation.x;
        const float y2 = Rotation.y + Rotation.y;
        const float z2 = Rotation.z + Rotation.z;

        const float xx2 = Rotation.x * x2;
        const float yy2 = Rotation.y * y2;
        const float zz2 = Rotation.z * z2;

        const float xy2 = Rotation.x * y2;
        const float xz2 = Rotation.x * z2;
        const float yz2 = Rotation.y * z2;

        const float wx2 = Rotation.w * x2;
        const float wy2 = Rotation.w * y2;
        const float wz2 = Rotation.w * z2;

        m._11 = (1.0f - (yy2 + zz2)) * Scale3D.x;
        m._12 = (xy2 + wz2) * Scale3D.x;
        m._13 = (xz2 - wy2) * Scale3D.x;
        m._14 = 0.0f;

        m._21 = (xy2 - wz2) * Scale3D.y;
        m._22 = (1.0f - (xx2 + zz2)) * Scale3D.y;
        m._23 = (yz2 + wx2) * Scale3D.y;
        m._24 = 0.0f;

        m._31 = (xz2 + wy2) * Scale3D.z;
        m._32 = (yz2 - wx2) * Scale3D.z;
        m._33 = (1.0f - (xx2 + yy2)) * Scale3D.z;
        m._34 = 0.0f;

        m._41 = Translation.x;
        m._42 = Translation.y;
        m._43 = Translation.z;
        m._44 = 1.0f;

        return m;
    }
};




inline D3DMATRIX MatrixMultiplication(D3DMATRIX pM1, D3DMATRIX pM2)
{
    D3DMATRIX pOut;
    pOut._11 = pM1._11 * pM2._11 + pM1._12 * pM2._21 + pM1._13 * pM2._31 + pM1._14 * pM2._41;
    pOut._12 = pM1._11 * pM2._12 + pM1._12 * pM2._22 + pM1._13 * pM2._32 + pM1._14 * pM2._42;
    pOut._13 = pM1._11 * pM2._13 + pM1._12 * pM2._23 + pM1._13 * pM2._33 + pM1._14 * pM2._43;
    pOut._14 = pM1._11 * pM2._14 + pM1._12 * pM2._24 + pM1._13 * pM2._34 + pM1._14 * pM2._44;
    pOut._21 = pM1._21 * pM2._11 + pM1._22 * pM2._21 + pM1._23 * pM2._31 + pM1._24 * pM2._41;
    pOut._22 = pM1._21 * pM2._12 + pM1._22 * pM2._22 + pM1._23 * pM2._32 + pM1._24 * pM2._42;
    pOut._23 = pM1._21 * pM2._13 + pM1._22 * pM2._23 + pM1._23 * pM2._33 + pM1._24 * pM2._43;
    pOut._24 = pM1._21 * pM2._14 + pM1._22 * pM2._24 + pM1._23 * pM2._34 + pM1._24 * pM2._44;
    pOut._31 = pM1._31 * pM2._11 + pM1._32 * pM2._21 + pM1._33 * pM2._31 + pM1._34 * pM2._41;
    pOut._32 = pM1._31 * pM2._12 + pM1._32 * pM2._22 + pM1._33 * pM2._32 + pM1._34 * pM2._42;
    pOut._33 = pM1._31 * pM2._13 + pM1._32 * pM2._23 + pM1._33 * pM2._33 + pM1._34 * pM2._43;
    pOut._34 = pM1._31 * pM2._14 + pM1._32 * pM2._24 + pM1._33 * pM2._34 + pM1._34 * pM2._44;
    pOut._41 = pM1._41 * pM2._11 + pM1._42 * pM2._21 + pM1._43 * pM2._31 + pM1._44 * pM2._41;
    pOut._42 = pM1._41 * pM2._12 + pM1._42 * pM2._22 + pM1._43 * pM2._32 + pM1._44 * pM2._42;
    pOut._43 = pM1._41 * pM2._13 + pM1._42 * pM2._23 + pM1._43 * pM2._33 + pM1._44 * pM2._43;
    pOut._44 = pM1._41 * pM2._14 + pM1._42 * pM2._24 + pM1._43 * pM2._34 + pM1._44 * pM2._44;

    return pOut;
}

template<class T>
class TArray
{
public:
    uint64_t Base;

    int Length() const { return read<int>(Base + 0x8); }
    int Max()    const { return read<int>(Base + 0xC); }
    uint64_t Data() const { return read<uint64_t>(Base); }

    T GetById(int i) const
    {
        return read<T>(Data() + i * sizeof(T));
    }
};

#define MAX_STRING_LENGTH 64

struct FString
{
    uint64_t Base;

    bool IsValid() const
    {
        int count = read<int>(Base + 0x8);
        uint64_t data = read<uint64_t>(Base);
        return data && count > 0 && count < MAX_STRING_LENGTH;
    }

    std::wstring ToWString() const
    {
        if (!IsValid())
            return L"";

        int count = read<int>(Base + 0x8);
        uint64_t data = read<uint64_t>(Base);

        std::wstring result;
        result.resize(count);

        driver::read_physical_memory(
            (PVOID)data,
            result.data(),
            count * sizeof(wchar_t)
        );

        return result;
    }

    std::string ToString() const
    {
        auto ws = ToWString();
        if (ws.empty()) return {};

        int size = WideCharToMultiByte(
            CP_UTF8, 0,
            ws.data(), (int)ws.size(),
            nullptr, 0, nullptr, nullptr
        );

        std::string s(size, 0);
        WideCharToMultiByte(
            CP_UTF8, 0,
            ws.data(), (int)ws.size(),
            s.data(), size, nullptr, nullptr
        );

        return s;
    }
};





// ScriptStruct Engine.MinimalViewInfo
// Size: 0x5a0 (Inherited: 0x00)


namespace OutSDK
{
    class UPatternScan
    {
    public:
        uintptr_t FindPattern(HANDLE hProcess, uintptr_t base, uintptr_t size, BYTE* sign, char* mask);
        bool DataCompare(BYTE* data, BYTE* sign, char* mask);
    };
}

namespace SDK
{
    struct FRepMovement {
        Vector3 LinearVelocity; // 0x00(0x0c)
        Vector3 AngularVelocity; // 0x0c(0x0c)
        Vector3 Location; // 0x18(0x0c)
        Vector3 Rotation; // 0x24(0x0c)
        char bSimulatedPhysicSleep : 1; // 0x30(0x01)
        char bRepPhysics : 1; // 0x30(0x01)
        char UnknownData_30_2 : 6; // 0x30(0x01)
        char LocationQuantizationLevel; // 0x31(0x01)
        char VelocityQuantizationLevel; // 0x32(0x01)
        char RotationQuantizationLevel; // 0x33(0x01)
        char UnknownData_34[0x4]; // 0x34(0x04)
    };

    // ScriptStruct Engine.NetTimeStampCalculator
// Size: 0x70 (Inherited: 0x00)
    struct FNetTimeStampCalculator {
        char UnknownData_0[0x6a]; // 0x00(0x6a)
        uint16_t TimesWrapped; // 0x6a(0x02)
        uint16_t PackedTimeStamp; // 0x6c(0x02)
        char UnknownData_6E[0x2]; // 0x6e(0x02)
    };


    // ScriptStruct Athena.ReplicatedShipMovement
// Size: 0xa8 (Inherited: 0x00)
    struct FReplicatedShipMovement {
        FRepMovement Movement; // 0x00(0x38)
        FNetTimeStampCalculator MovementTimestamp; // 0x38(0x70)
    };




    struct FMinimalViewInfo {
        Vector3 Location; // 0x00(0x0c)
        Vector3 Rotation; // 0x0c(0x0c)
        char UnknownData_18[0x10]; // 0x18(0x10)
        float FOV; // 0x28(0x04)
        float OrthoWidth; // 0x2c(0x04)
        float OrthoNearClipPlane; // 0x30(0x04)
        float OrthoFarClipPlane; // 0x34(0x04)
        float AspectRatio; // 0x38(0x04)
        char bConstrainAspectRatio : 1; // 0x3c(0x01)
        char bUseFieldOfViewForLOD : 1; // 0x3c(0x01)
        char UnknownData_3C_2 : 6; // 0x3c(0x01)
        char UnknownData_3D[0x3]; // 0x3d(0x03)
        char ProjectionMode; // 0x40(0x01)
        char UnknownData_41[0x3]; // 0x41(0x03)
        float PostProcessBlendWeight; // 0x44(0x04)
        char UnknownData_48[0x8]; // 0x48(0x08)
    };


    struct FCameraCacheEntry
    {
        float Timestamp; // 0x00(0x04)
        char pad_4[0xc]; // 0x04(0x0c)
        FMinimalViewInfo POV; // 0x10(0x10)
    };

    struct FRichCurveKey {
        char InterpMode; // 0x00(0x01)
        char TangentMode; // 0x01(0x01)
        char TangentWeightMode; // 0x02(0x01)
        char UnknownData_3[0x1]; // 0x03(0x01)
        float Time; // 0x04(0x04)
        float Value; // 0x08(0x04)
        float ArriveTangent; // 0x0c(0x04)
        float ArriveTangentWeight; // 0x10(0x04)
        float LeaveTangent; // 0x14(0x04)
        float LeaveTangentWeight; // 0x18(0x04)
    };

    struct FRichCurve {
        char PreInfinityExtrap; // 0x58(0x01) 
        char PostInfinityExtrap; // 0x59(0x01)
        char UnknownData_5A[0x6]; // 0x5a(0x06)
        TArray<FRichCurveKey> Keys; // 0x60(0x10)
        float DefaultValue; // 0x70(0x04)
        char UnknownData_74[0x4]; // 0x74(0x04)
    };

    struct UCurveFloat {
        FRichCurve FloatCurve; // 0x30(0x78)
        bool bIsEventCurve; // 0xa8(0x01)
        char UnknownData_A9[0x7]; // 0xa9(0x07)

        void GetFloatValue(); // Function Engine.CurveFloat.GetFloatValue // Final|Native|Public|BlueprintCallable|BlueprintPure|Const // @ game+0x35e46d0
    };

    class UObject
    {
    public:
        virtual ~UObject() = default; // Virtual destructor if the class has vtable

    private:
        char __pad0x10[0x28]; // UObject base padding
    };

    struct FUObjectItem
    {
        class UObject* Object;
        int Flags;
        int ClusterIndex;
        int SerialNumber;
        int pad;
    };

    struct TUObjectArray
    {
        FUObjectItem* Objects;
        int MaxElements;
        int NumElements;

        class UObject* GetByIndex(int index) { return Objects[index].Object; }
    };

    struct TWeakObjectPtr
    {
        int32_t ObjectIndex;
        int32_t ObjectSerialNumber;
    };

    class UWorld : public UObject
    {
    public:

        UGameInstance* OwningGameInstance()
        {
            auto base = reinterpret_cast<uintptr_t>(Cache::GWorld);
            auto addr = read<uintptr_t>(base + Offsets::UWorld::OwningGameInstance);
            return reinterpret_cast<UGameInstance*>(addr);
        }

        AGameState* GameState()
        {
            auto base = reinterpret_cast<uintptr_t>(Cache::GWorld);
            auto addr = read<uintptr_t>(base + Offsets::UWorld::GameState);
            return reinterpret_cast<AGameState*>(addr);
        }

        ULevel* PersistentLevel()
        {
            auto base = reinterpret_cast<uintptr_t>(Cache::GWorld);
            auto addr = read<uintptr_t>(base + Offsets::UWorld::PersistentLevel);
            return reinterpret_cast<ULevel*>(addr);
        }

        //ULevel* Levels() const
        //{
        //    uintptr_t base = reinterpret_cast<uintptr_t>(this);
        //    uintptr_t arrayAddr = read<uintptr_t>(base + Offsets::UWorld::Level);
        //    return reinterpret_cast<ULevel*>(arrayAddr);
        //}

        TArray<ULevel*> Levels()
        {
            TArray<ULevel*> arr;
            arr.Base = reinterpret_cast<uintptr_t>(this) + Offsets::UWorld::Level;
            return arr;
        }


    private:
        char padding[0x8A0 - sizeof(UObject)];  // 0x8A0 - 0x28 = 0x878

    };


    class AActor : public UObject
    {
    public:
        AActor* GetById(int i)
        {
            return reinterpret_cast<AActor*>(read<uintptr_t>(reinterpret_cast<uintptr_t>(this) + i * sizeof(uintptr_t)));
        }

        USceneComponent* RootComponent()
        {
            auto base = reinterpret_cast<uintptr_t>(this);
            auto addr = read<uintptr_t>(base + Offsets::AActor::RootComponent);
            return reinterpret_cast<USceneComponent*>(addr);
        }

        uint32_t Index()
        {
            auto base = reinterpret_cast<uintptr_t>(this);
            auto addr = read<uint32_t>(base + Offsets::AActor::ActorID);
            return addr;
        }

        float CustomTimeDilation()
        {
            auto base = reinterpret_cast<uintptr_t>(this);
            auto addr = read<float>(base + Offsets::AActor::CustomTimeDilation);
            return addr;
        }

        FRepMovement* RepMovement()
        {
            static FRepMovement cache; // owned storage
            auto base = reinterpret_cast<uintptr_t>(this);
            cache = read<FRepMovement>(base + Offsets::AActor::ReplicatedMovement);
            return &cache;
        }

    private:
        char __padAActor[0x378];
    };


    class ULevel : public UObject
    {
    public:

        TArray<AActor*> GetActors() const
        {
            TArray<AActor*> arr;
            arr.Base = reinterpret_cast<uintptr_t>(this) + 0xA0;
            return arr;
        }


    private:
        // Just padding, NO m_Actors member!
        char __pad[0x300 - 0x28];  // Full padding
    };

    class UAthenaGameViewportClient
    {
    private: 
        uintptr_t GetWorldOffset()
        {
            return Offsets::useXbx ? Offsets::XbxGWorld : Offsets::SteamGWorld;
        }
        uintptr_t GetNameOffset()
        {
            return Offsets::useXbx ? Offsets::XbxGNames : Offsets::SteamGNames;
        }
        uintptr_t GetObjectsOffset()
        {
            return Offsets::useXbx ? Offsets::XbxGObjects : Offsets::SteamGObjects;
        }

    public:
        UWorld* GetGWorldLocation()
        {
            auto addr = read<uintptr_t>(BaseId + GetWorldOffset());
            return reinterpret_cast<UWorld*>(addr);
        }

        FNameEntry* GetGNameLocation()
        {
            auto addr = read<uintptr_t>(BaseId + GetNameOffset());
            return reinterpret_cast<FNameEntry*>(addr);
        }

        TUObjectArray* GetGObjectsLocation()
        {
            auto addr = read<uintptr_t>(BaseId + GetObjectsOffset());
            return reinterpret_cast<TUObjectArray*>(addr);
        }
    };

    inline UAthenaGameViewportClient* AthenaGameViewportClient;


    inline UWorld* World;




    class AGameState
    {
    public:

    };

    class UGameInstance
    {
    public:
        UPlayer* LocalPlayer()
        {
            auto base = reinterpret_cast<uintptr_t>(Cache::OwningGameInstance);
            auto arr = read<uintptr_t>(base + Offsets::UGameInstance::LocalPlayers);
            auto addr = read<uintptr_t>(arr);
            return reinterpret_cast<UPlayer*>(addr);
        }
    };

    inline UGameInstance* OwningGameInstance;



    class UPlayer
    {
    public:
        APlayerController* PlayerController()
        {
            auto base = reinterpret_cast<uintptr_t>(Cache::LocalPlayers);
            auto addr = read<uintptr_t>(base + Offsets::UPlayer::PlayerController);
            return reinterpret_cast<APlayerController*>(addr);
        }
    };



    

    class APawn : public AActor
    {
    public:
        APlayerState* PlayerState()
        {
            auto base = reinterpret_cast<uintptr_t>(this);
            auto addr = read<uintptr_t>(base + Offsets::APawn::PlayerState);
            return reinterpret_cast<APlayerState*>(addr);
        }

        Vector3 ControlInputVector()
        {
            auto base = reinterpret_cast<uintptr_t>(this);
            auto addr = read<Vector3>(base + Offsets::APawn::ControlInputVector);
            return (addr);
        }

        Vector3 SetControlInputVector(Vector3 New)
        {
            auto base = reinterpret_cast<uintptr_t>(this);
            auto addr = write<Vector3>(base + Offsets::APawn::ControlInputVector, New);
            return (addr);
        }


        //Vector3 ControlInputVector()
        //{
        //    return read<Vector3>(reinterpret_cast<uintptr_t>(Cache::AcknoledgedPawn) + Offsets::APawn::ControlInputVector);
        //}

        //Vector3 SetControlInputVector(Vector3 New)
        //{
        //    return write<Vector3>(reinterpret_cast<uintptr_t>(Cache::AcknoledgedPawn) + Offsets::APawn::ControlInputVector, New);
        //}
    };


    class UCharacterMovementComponent
    {
    public:
        uint8_t MovementMode()
        {
            auto base = reinterpret_cast<uintptr_t>(this);
            auto value = read<uint8_t>(base + Offsets::UCharacterMovementComponent::MovementMode);
            return value;
        }

        Vector3 Velocity()
        {
            auto base = reinterpret_cast<uintptr_t>(this);
            auto value = read<Vector3>(base + Offsets::UCharacterMovementComponent::Velocity);
            return value;
        }
    };

    namespace PlayerBones {
        alignas(64) constexpr BYTE requiredBones[] = {
            4, 5, 6, 7, 8, 9, 51, 52, 53, 54,
            80, 81, 82, 83, 106, 107, 108, 111, 112, 113
        };
        constexpr int numRequiredBones = 20;

        alignas(64) constexpr BYTE bodyHead[] = { 4, 5, 6, 51, 7, 6, 80, 7, 8, 9 };
        alignas(64) constexpr BYTE neckHandR[] = { 80, 81, 82, 83 };
        alignas(64) constexpr BYTE neckHandL[] = { 51, 52, 53, 54 };
        alignas(64) constexpr BYTE bodyFootR[] = { 4, 111, 112, 113 };
        alignas(64) constexpr BYTE bodyFootL[] = { 4, 106, 107, 108 };

        constexpr std::pair<const BYTE*, int> skeleton[] = {
            { bodyHead, 10 },
            { neckHandR, 4 },
            { neckHandL, 4 },
            { bodyFootR, 4 },
            { bodyFootL, 4 }
        };
    }

    class USkeletalMeshComponent
    {
    public:
        Vector3 GetSocketLocation(uint64_t UMeshComponent, int32_t BoneIndex);

    };



    inline USkeletalMeshComponent* SkeletalMeshComponent;
    class ACharacter : public APawn
    {
    public:
        UCharacterMovementComponent* CharacterMovement()
        {
            auto base = reinterpret_cast<uintptr_t>(this);
            auto addr = read<uintptr_t>(base + Offsets::ACharacter::CharacterMovement);
            return reinterpret_cast<UCharacterMovementComponent*>(addr);
        }

        USkeletalMeshComponent* Mesh()
        {
            auto base = reinterpret_cast<uintptr_t>(this);
            auto addr = read<uintptr_t>(base + Offsets::ACharacter::Mesh);
            return reinterpret_cast<USkeletalMeshComponent*>(addr);
        }
    };


    class AController : public AActor
    {
    public:
        FRotator ControlRotation()
        {
            auto base = reinterpret_cast<uintptr_t>(Cache::PlayerController);
            auto addr = read<FRotator>(base + Offsets::APlayerController::ControlRotation);
            return addr;
        }

        ACharacter* Character()
        {
            auto base = reinterpret_cast<uintptr_t>(Cache::PlayerController);
            auto addr = read<uintptr_t>(base + Offsets::APlayerController::Character);
            return reinterpret_cast<ACharacter*>(addr);
        }
    };

    class APlayerController : public AController
    {
    public:
        APawn* AcknowledgedPawn()
        {
            auto base = reinterpret_cast<uintptr_t>(Cache::PlayerController);
            auto addr = read<uintptr_t>(base + Offsets::APlayerController::AcknowledgedPawn);
            return reinterpret_cast<APawn*>(addr);
        }

        APlayerCameraManager* PlayerCameraManager()
        {
            auto base = reinterpret_cast<uintptr_t>(Cache::PlayerController);
            auto addr = read<uintptr_t>(base + Offsets::APlayerController::PlayerCameraManager);
            return reinterpret_cast<APlayerCameraManager*>(addr);
        }
    };

    inline APlayerController* PlayerController;

    class USceneComponent : public AActor
    {
    public:
        Vector3 WorldLocation()
        {
            auto base = reinterpret_cast<uintptr_t>(this);
            auto addr = read<Vector3>(base + Offsets::USceneComponent::WorldLocation);
            return addr;
        }

        Vector3 WorldRotation()
        {
            auto base = reinterpret_cast<uintptr_t>(this);
            auto addr = read<Vector3>(base + Offsets::USceneComponent::WorldRotation);
            return addr;
        }

        Vector3 Scale3D()
        {
            auto base = reinterpret_cast<uintptr_t>(this);
            auto addr = read<Vector3>(base + Offsets::USceneComponent::Scale3D);
            return addr;
        }

        AActor* AttachParent()
        {
            auto base = reinterpret_cast<uintptr_t>(this);
            auto addr = read<uintptr_t>(base + Offsets::USceneComponent::AttachParent);
            return reinterpret_cast<AActor*>(addr);
        }
    };

    class APlayerState
    {
    public:
        FString PlayerName()
        {
            FString addr;
            addr.Base = reinterpret_cast<uintptr_t>(this) + Offsets::APlayerState::PlayerName;
            return addr;
        }

        int32_t PlayerId()
        {
            auto base = reinterpret_cast<uintptr_t>(this);
            auto addr = read<int32_t>(base + Offsets::APlayerState::PlayerId);
            return addr;
        }
    };

    class APlayerCameraManager
    {
    public:
        FCameraCacheEntry* CameraCache()
        {
            static FCameraCacheEntry cache; // owned storage
            auto base = reinterpret_cast<uintptr_t>(Cache::CameraManager);
            cache = read<FCameraCacheEntry>(base + Offsets::APlayerCameraManager::CameraCache);
            return &cache;
        }

        float GetDefaultFOV()
        {
            return read<float>(reinterpret_cast<uintptr_t>(Cache::CameraManager) + Offsets::APlayerCameraManager::DefaultFOV + 0x4);
        }
        float SetFOV(float New)
        {
            return write<float>(reinterpret_cast<uintptr_t>(Cache::CameraManager) + Offsets::APlayerCameraManager::DefaultFOV + 0x4, New);
        }

        bool WriteCameraRotation(FRotator rotation) {
            uintptr_t cameraManager = reinterpret_cast<uintptr_t>(Cache::CameraManager);

            write<float>(cameraManager + Offsets::APlayerCameraManager::ViewPitchMin, rotation.Pitch);
            write<float>(cameraManager + Offsets::APlayerCameraManager::ViewPitchMax, rotation.Pitch);
            write<float>(cameraManager + Offsets::APlayerCameraManager::ViewYawMin, rotation.Yaw);
            write<float>(cameraManager + Offsets::APlayerCameraManager::ViewYawMax, rotation.Yaw);

            return true;
        }

        bool RestoreCameraRotation() {
            uintptr_t cameraManager = reinterpret_cast<uintptr_t>(Cache::CameraManager);

            write<float>(cameraManager + Offsets::APlayerCameraManager::ViewPitchMin, -90.f);
            write<float>(cameraManager + Offsets::APlayerCameraManager::ViewPitchMax, 89.9999f);
            write<float>(cameraManager + Offsets::APlayerCameraManager::ViewYawMin, 0.f);
            write<float>(cameraManager + Offsets::APlayerCameraManager::ViewYawMax, 359.999f);

            return true;
        }
    };

    inline APlayerCameraManager* PlayerCameraManager;


    class AShipMovementProxy : public AActor
    {
    public:
        FReplicatedShipMovement ShipMovement() const
        {
            auto base = reinterpret_cast<uintptr_t>(this);
            return read<FReplicatedShipMovement>(base + Offsets::AShipMovementProxy::ShipMovement);
        }
    };


    class UChildActorComponent : public USceneComponent
    {
    public:
        AActor* ChildActor()
        {
            auto base = reinterpret_cast<uintptr_t>(this);
            auto addr = read<uintptr_t>(base + Offsets::UChildActorComponent::ChildActor);
            return reinterpret_cast<AActor*>(addr);
        }
    };


    struct FShipInternalWaterParams {
        struct UCurveFloat* SloshinessCurve; // 0x00(0x08)
        float MaxWaterAmount; // 0x08(0x04)
        float MaxWaterHeight; // 0x0c(0x04)
        float CorrectiveSpeed; // 0x10(0x04)
        float MaxClientWaterError; // 0x14(0x04)
        float WaterStartHeight; // 0x18(0x04)
        float VisibleWaterLevelSpringAccel; // 0x1c(0x04)
        float MinShowAmount; // 0x20(0x04)
        float MaxTipAdjustmentDepth; // 0x24(0x04)
        float MaxTipAdjustmentRoll; // 0x28(0x04)
        float MinTipAdjustmentAmount; // 0x2c(0x04)
        UCurveFloat* FillPercentageVSMaxRollAngleCurve; // 0x30(0x08)
    };



    // ScriptStruct Athena.WeaponProjectileParams
// Size: 0xe0 (Inherited: 0x00)
    struct FWeaponProjectileParams {
        float Damage; // 0x00(0x04)
        float DamageMultiplierAtMaximumRange; // 0x04(0x04)
        float LifeTime; // 0x08(0x04)
        float TrailFadeOutTime; // 0x0c(0x04)
        float Velocity; // 0x10(0x04)
        float TimeBeforeApplyingGravity; // 0x14(0x04)
        float GravityFalloffTimeScalar; // 0x18(0x04)
        float DownForceVelocityFractionPerSecond; // 0x1c(0x04)
        float VelocityDampeningPerSecond; // 0x20(0x04)
        FLinearColor Color; // 0x24(0x10)
        float TrailWidth; // 0x34(0x04)
        float EmissiveScaleDay; // 0x38(0x04)
        float EmissiveScaleNight; // 0x3c(0x04)
        float TrailStartRadius; // 0x40(0x04)
        float TrailDistanceMultiplier; // 0x44(0x04)
        struct UClass* ProjectileId; // 0x48(0x08)
        char HealthChangeReason; // 0x50(0x01)
        char UnknownData_51[0x3]; // 0x51(0x03)
    };

    // Size: 0x1c (Inherited: 0x00)
    struct FProjectileShotParams {
        int32_t InaccuracySeed; // 0x00(0x04)
        float ProjectileDistributionMaxAngle; // 0x04(0x04)
        int32_t NumberOfProjectiles; // 0x08(0x04)
        float ProjectileMaximumRange; // 0x0c(0x04)
        float ProjectileHitScanMaximumRange; // 0x10(0x04)
        float ProjectileDamage; // 0x14(0x04)
        float ProjectileDamageMultiplierAtMaximumRange; // 0x18(0x04)
    };

    // ScriptStruct Athena.ProjectileWeaponParameters
// Size: 0x250 (Inherited: 0x00)
    struct FProjectileWeaponParameters {
        int32_t AmmoClipSize; // 0x00(0x04)
        int32_t AmmoCostPerShot; // 0x04(0x04)
        float ChargingDuration; // 0x08(0x04)
        float EquipDuration; // 0x0c(0x04)
        float IntoAimingDuration; // 0x10(0x04)
        float RecoilDuration; // 0x14(0x04)
        float ReloadDuration; // 0x18(0x04)
        FProjectileShotParams HipFireProjectileShotParams; // 0x1c(0x1c)
        FProjectileShotParams AimDownSightsProjectileShotParams; // 0x38(0x1c)
        int32_t InaccuracySeed; // 0x54(0x04)
        float ProjectileDistributionMaxAngle; // 0x58(0x04)
        int32_t NumberOfProjectiles; // 0x5c(0x04)
        float ProjectileMaximumRange; // 0x60(0x04)
        float ProjectileHitScanMaximumRange; // 0x64(0x04)
        float ProjectileDamage; // 0x68(0x04)
        float ProjectileDamageMultiplierAtMaximumRange; // 0x6c(0x04)
        struct UClass* DamagerType; // 0x70(0x08)
        struct UClass* ProjectileId; // 0x78(0x08)
        FWeaponProjectileParams AmmoParams; // 0x80(0xe0)
        float InheritWielderVelocityMultiplier; // 0x160(0x04)
        bool UsesHoming; // 0x164(0x01)
        char UnknownData_165[0x3]; // 0x165(0x03)
        float HomingDegreesPerSecond; // 0x168(0x04)
        float HomingConeAngle; // 0x16c(0x04)
        bool UsesScope; // 0x170(0x01)
        char UnknownData_171[0x3]; // 0x171(0x03)
        float ZoomedRecoilDurationIncrease; // 0x174(0x04)
        float SecondsUntilZoomStarts; // 0x178(0x04)
        float SecondsUntilPostStarts; // 0x17c(0x04)
        float WeaponFiredAINoiseRange; // 0x180(0x04)
        float MaximumRequestPositionDelta; // 0x184(0x04)
        float MaximumRequestAngleDelta; // 0x188(0x04)
        float TimeoutTolerance; // 0x18c(0x04)
        float AimingMoveSpeedScalar; // 0x190(0x04)
        char AimSensitivitySettingCategory; // 0x194(0x01)
        char UnknownData_195[0x3]; // 0x195(0x03)
        float InAimFOV; // 0x198(0x04)
        float BlendSpeed; // 0x19c(0x04)
    };

    // ScriptStruct Engine.Vector_NetQuantize10
// Size: 0x0c (Inherited: 0x0c)
    struct FVector_NetQuantize10 : Vector3 {
    };

    // ScriptStruct Athena.CurrentHealthInfo
    // Size: 0x18 (Inherited: 0x00)
    struct FCurrentHealthInfo {
        float Health; // 0x00(0x04)
        char LastChangedReason; // 0x04(0x01)
        char UnknownData_5[0x3]; // 0x05(0x03)
        FVector_NetQuantize10 LastInstigatorLocation; // 0x08(0x0c)
        uint32_t HealthChangeCount; // 0x14(0x04)
    };

    class AInteractableBase : public AActor
    {
    public:

    };

    class AProjectileService : public AActor
    {
    public:
        FProjectileWeaponParameters WeaponParameters()
        {
            auto base = reinterpret_cast<uintptr_t>(this);
            return read<FProjectileWeaponParameters>(
                base + Offsets::AProjectileWeapon::WeaponParameters
            );
        }
    };

    struct LinearColor
    {
        float R;
        float G;
        float B;
        float A;
    };

    class UWieldedItemComponent : public USceneComponent
    {
    public:
        AActor* CurrentlyWieldedItem()
        {
            auto base = reinterpret_cast<uintptr_t>(this);
            auto addr = read<uintptr_t>(base + Offsets::UWieldedItemComponent::CurrentlyWieldedItem);
            return reinterpret_cast<AActor*>(addr);
        }
    };


    class UHealthComponent : AActor
    {
    public:
        float MaxHealth()
        {
            return read<float>(reinterpret_cast<uintptr_t>(this) + Offsets::UHealthComponent::MaxHealth);
        }

        FCurrentHealthInfo CurrentHealthInfo()
        {
            auto base = reinterpret_cast<uintptr_t>(this);
            return read<FCurrentHealthInfo>(base + Offsets::UHealthComponent::CurrentHealthInfo);
        }
    };

    class FShip
    {
    public:
        TWeakObjectPtr Ship;
    };

    class UShipTrackerComponent : AActor
    {
    public:
        TArray<FShip> ShipsArray() {
            TArray<FShip> arr;
            arr.Base = reinterpret_cast<uintptr_t>(this) + Offsets::UShipTrackerComponent::ShipArray;
            return arr;
        }
    };

    class AAthenaCharacter : public ACharacter
    {
    public:
        UWieldedItemComponent* WieldedItemComponent()
        {
            auto base = reinterpret_cast<uintptr_t>(this);
            auto addr = read<uintptr_t>(base + Offsets::AAthenaCharacter::WieldedItemComponent);
            return reinterpret_cast<UWieldedItemComponent*>(addr);
        }

        UHealthComponent* HealthComponent()
        {
            auto base = reinterpret_cast<uintptr_t>(this);
            auto addr = read<uintptr_t>(base + Offsets::AAthenaCharacter::HealthComponent);
            return reinterpret_cast<UHealthComponent*>(addr);
        }

        UShipTrackerComponent* ShipTrackerComponent()
        {
            auto base = reinterpret_cast<uintptr_t>(this);
            auto addr = read<uintptr_t>(base + Offsets::AAthenaCharacter::ShipTrackerComponent);
            return reinterpret_cast<UShipTrackerComponent*>(addr);
        }

    private:
        char _padding[0xc50];
    };


    class AAthenaPlayerCharacter : public AAthenaCharacter
    {
    public:

    private:
        char _padding[0x27e0];

    };

    class UDrunkennessComponent
    {
    public:

    };

    class UDrowningComponent
    {
    public:

    };

    class UAthenaCharacterMovementComponent : public UCharacterMovementComponent
    {
    public:
    };


    class AShipInternalWater : public AActor
    {
    public:
        FShipInternalWaterParams* InternalWaterParams()
        {
            static FShipInternalWaterParams cache;
            auto base = reinterpret_cast<uintptr_t>(this);
            cache = read<FShipInternalWaterParams>(base + 0x3b8);
            return &cache;
        }

        float WaterAmount()
        {
            return read<float>(reinterpret_cast<uintptr_t>(this) + 0x3f4);
        }
    };


    class ADamageZone : public AInteractableBase
    {
    public:
        USceneComponent* SceneRootComponent()
        {
            auto base = reinterpret_cast<uintptr_t>(this);
            auto addr = read<uintptr_t>(base + Offsets::ADamageZone::SceneRootComponent);
            return reinterpret_cast<USceneComponent*>(addr);
        }

        int32_t DamageLevel()
        {
            return read<int32_t>(reinterpret_cast<uintptr_t>(this) + Offsets::ADamageZone::DamageLevel);
        }
    };

    class AHullDamage : public AActor
    {
    public:
        AShipInternalWater* InternalWater()
        {
            auto base = reinterpret_cast<uintptr_t>(this);
            auto addr = read<uintptr_t>(base + 0x438);
            return reinterpret_cast<AShipInternalWater*>(addr);
        }

        TArray<ADamageZone*> DamageZones()
        {
            TArray<ADamageZone*> arr;
            arr.Base = reinterpret_cast<uintptr_t>(this) + Offsets::AHullDamage::DamageZones;
            return arr;
        }

        TArray<ADamageZone*> ActiveHullDamageZones()
        {
            TArray<ADamageZone*> arr;
            arr.Base = reinterpret_cast<uintptr_t>(this) + Offsets::AHullDamage::ActiveHullDamageZones;
            return arr;
        }
    };

    class UOnboardCharacterTrackerComponent
    {
    public:
        TArray<AActor*> OnboardCharacters()
        {
            TArray<AActor*> addr;
            addr.Base = reinterpret_cast<uintptr_t>(this) + Offsets::UOnboardCharacterTrackerComponent::OnboardCharacters;
            return addr;
        }
    };

    class AShip : public AActor
    {
    public:
        UChildActorComponent* ShipMovementProxyComponent()
        {
            auto base = reinterpret_cast<uintptr_t>(this);
            auto addr = read<uintptr_t>(base + Offsets::AShip::ShipMovementProxyComponent);
            return reinterpret_cast<UChildActorComponent*>(addr);
        }


        AHullDamage* HullDamage()
        {
            auto base = reinterpret_cast<uintptr_t>(this);
            auto addr = read<uintptr_t>(base + 0xfb0);
            return reinterpret_cast<AHullDamage*>(addr);
        }

        UOnboardCharacterTrackerComponent* OnboardCharacterTrackerComponent()
        {
            auto base = reinterpret_cast<uintptr_t>(this);
            auto addr = read<uintptr_t>(base + Offsets::AShip::OnboardCharacterTrackerComponent);
            return reinterpret_cast<UOnboardCharacterTrackerComponent*>(addr);
        }

    private:
        char _ppadding[0x1960];
    };


    class AStorm : public AActor
    {
    public:

    };


    // Global Classes
    class _UClass
    {
    public:
        bool IsPointerValid(uintptr_t Address);
        bool IsVector3Valid(Vector3 Vector);
        bool IsFRotatorValid(FRotator Rotator);
        bool IsFloatValid(float flt);

        void PrintVec3(float x, float y, float z)
        {
            printf("X: %.2f | Y: %.2f | Z: %.2f\n", x, y, z);
        }

        std::string EventNameFromBluePrint(const std::string& name)
        {
            if (name.find("BP_SkellyFort_RitualSkullCloud_C") != std::string::npos)
                return "Fort Of The Dammed";

            if (name.find("BP_LegendSkellyFort_SkullCloud_C") != std::string::npos)
                return "Fort Of Fortune";

            if (name.find("BP_GhostShips_Signal_Flameheart_NetProxy_C") != std::string::npos ||
                name.find("BP_GhostShip_TornadoCloud_C") != std::string::npos)
                return "Ghost Fleet";

            if (name.find("BP_SkellyFort_SkullCloud_C") != std::string::npos)
                return "Skeleton Fort";

            if (name.find("BP_SkellyShip_ShipCloud_C") != std::string::npos)
                return "Skeleton Fleet";

            if (name.find("BP_AshenLord_SkullCloud_C") != std::string::npos)
                return "Ashen Winds";

            if (name.find("BP_ReaperTributeShipNetProxy_C") != std::string::npos ||
                name.find("BP_ReapersTributeShipTemplate_C") != std::string::npos)
                return "Burning Blade";

            return "";
        }


        std::string ItemBlueprintToName(std::string weaponName)
        {
            if (weaponName.starts_with("BP_wpn_flintlock_pistol"))
                return "Flintlock";
            else if (weaponName.starts_with("BP_wpn_blunderbuss"))
                return "Blunderbuss";
            else if (weaponName.starts_with("BP_wpn_sniper_rifle"))
                return "Eye Of Reach";
            else if (weaponName.starts_with("BP_wpn_cutlass"))
                return "Cutlass";
            else if (weaponName.starts_with("BP_wpn_dbl_barrel_pistol"))
                return "Double Barrel Pistol";
            else if (weaponName.starts_with("BP_wpn_throwing_knife"))
                return "Throwing Knife";
            else if (weaponName.starts_with("BP_wpn_harpoon_gun"))
                return "Harpoon Gun";
            else if (weaponName.starts_with("BP_wpn_blowpipe"))
                return "Blowpipe";
            else if (weaponName.starts_with("BP_gmp_compass"))
                return "Compass";
            else if (weaponName.starts_with("BP_tls_shovel"))
                return "Shovel";
            else if (weaponName.starts_with("BP_tls_bucket"))
                return "Bucket";
            else if (weaponName.starts_with("BP_tls_lantern"))
                return "Lantern";
            else if (weaponName.starts_with("BP_tls_speaking_trumpet"))
                return "Trumpet";
            else if (weaponName.starts_with("BP_tls_tankard"))
                return "Grog!";
            else if (weaponName.starts_with("BP_gmp_pocketwatch"))
                return "Watch";
            else if (weaponName.starts_with("BP_FishingRod"))
                return "Fishing Rod";
            else if (weaponName.starts_with("BP_Spyglass"))
                return "Spy Glass";
            else if (weaponName.starts_with("BP_msc_drum"))
                return "Drum";
            else if (weaponName.starts_with("BP_msc_banjo"))
                return "Banjo";
            else if (weaponName.starts_with("BP_msc_hurdygurdy"))
                return "Hurdy Gurdy";
            else if (weaponName.starts_with("BP_msc_concertina"))
                return "Concertina";
            else if (weaponName.starts_with("BP_fod"))
                return "Food";
            else if (weaponName.starts_with("BP_gmp_repair"))
                return "Plank";
            else
                return "";
        }


    };

    inline _UClass* UClass;

    class FNameEntry
    {
    public:
        std::string GetNameByIndex(uint32_t index);
    private:
        int ChunkSize = 0x4000;
        int Offset = 0xC;
    };

    inline FNameEntry* FName;
}



typedef struct _EntityShips
{
    SDK::AActor* actor;
    std::string name;
} EntityShips;

inline std::vector<EntityShips> Ships;



typedef struct _EntityPlayers
{
    SDK::AActor* actor;
    std::string name;
} EntityPlayers;

inline std::vector<EntityPlayers> Players;


typedef struct _EntityWorldEvents
{
    SDK::AActor* actor;
    std::string name;
} gWorldEvents;

inline std::vector<gWorldEvents> WorldEvents;


typedef struct _EntityStorm
{
    SDK::AActor* actor; 
    std::string name;
} EntityStorm;

inline std::vector<EntityStorm> Storm;


typedef struct _EntitySail  
{
    SDK::AActor* actor;
    std::string name;
} EntitySail;

inline std::vector<_EntitySail> Sails;